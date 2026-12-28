#!/usr/bin/env python3
"""Build and run the old coursework, and save screenshots in docs/screenshots.

    python3 demos/run_demos.py            # everything
    python3 demos/run_demos.py terrain    # one demo; see DEMOS at the bottom

See demos/README.md for what has to be installed."""
import glob, shutil, sys, traceback
from common import *
CG1, CG2 = "courses/computer-graphics-1/", "courses/computer-graphics-2/"
AI1, AI2 = "courses/artificial-intelligence-1/", "courses/artificial-intelligence-2/"
CL, CO, AM = "courses/computational-linguistics/", "courses/compilers-2/", "courses/audio-and-music/"

# ---------------------------------------------------------------- OpenGL
def first():
    s = []
    for main in ("main.cpp", "pacman-by-daniel.cpp"):
        d = stage(CG1 + "00-first-opengl", "src")
        # Daniel's code came in the body of an email, which broke long lines
        if main != "main.cpp": patch(d, main, (r"Pacman\n", "Pacman"), (r"//([^\n]*)\n\+range", r"//\1 +range"), (r"//\n\*{20,}", "//"))
        for f in ("main.cpp", "pacman-by-daniel.cpp"):
            if f != main: os.remove(d + "/" + f)
        compile_cpp(d); a = App(d); s.append(a.shot("a")); a.close()
    save("cg1-00-first-opengl", s, labels=["Tomas and Juan", "Daniel"])

def lines():
    d = stage(CG1 + "01-line-rasterization", "src"); compile_cpp(d); a = App(d)
    a.key("2"); a.click(60, 80); a.click(440, 300); s = [a.shot("line")]
    a.key("3"); a.click(250, 250); a.click(360, 320); s.append(a.shot("circle")); a.close()
    save("cg1-01-line-rasterization", s, labels=["Bresenham line", "Bresenham circle"])

def transforms():
    s = []
    d = stage(CG1 + "02-2d-transforms-v1", "src"); compile_cpp(d); a = App(d)
    a.key("p"); a.key("shift+Up", n=25)
    for dx, dy, grow in ((60, 45, 5), (-65, 40, 12), (50, -45, 20), (-60, -50, 0)):
        a.key("1"); a.key("d" if dx > 0 else "a", n=abs(dx)); a.key("w" if dy > 0 else "s", n=abs(dy)); a.key("alt+Up", n=grow); a.key("alt+Right")
    s.append(a.shot("v1")); a.close()
    d = stage(CG1 + "03-2d-transforms-v2", "src"); compile_cpp(d); a = App(d); a.key("w")
    for i in range(4): a.key("a", "t"); a.key("Right", n=35 + 22 * i); a.key("j"); a.key("Up", n=8 + 6 * i); a.key("r"); a.key("Right", n=1 + i)
    s.append(a.shot("v2")); a.close()
    save("cg1-02-2d-transforms", s, labels=["Version 1", "Version 2"])

def cameras():
    d = stage(CG1 + "04-cameras", "src"); compile_cpp(d); a = App(d); s = [a.shot("a")]
    a.key("Right", n=12); a.key("w", n=5); s.append(a.shot("b")); a.close()
    save("cg1-04-cameras", s, labels=["Start", "Camera moved, cube pushed back"])

def bspline():
    d = stage(CG1 + "06-bspline-rollercoaster", "src"); compile_cpp(d); a = App(d)
    for x, y in ((80, 400), (120, 120), (230, 90), (300, 330), (420, 380), (440, 150), (330, 60)): a.click(x, y)
    s = [a.shot("2d")]; a.key("F1"); a.key("2"); time.sleep(1); s.append(a.shot("3d")); a.key("Up", n=8); s.append(a.shot("ride")); a.close()
    save("cg1-06-bspline-rollercoaster", s, labels=["Drawing the curve", "3D view, cube moving along it", "Riding the curve"])

def shaders():
    d = stage(CG1 + "07-shaders"); shutil.copytree(os.path.join(ROOT, CG1 + "07-shaders/src"), d + "/shaders"); shutil.copy(os.path.join(ROOT, "demos/shader_viewer.cpp"), d)
    # These only compiled on the loose NVIDIA compiler of the time
    patch(d, "shaders/checker.vs", (r"pixel_color = gl_Color;", "pixel_color = gl_Color.rgb;"))
    patch(d, "shaders/checker.ps", (r"\(\(int\)\(pixel_position\.(\w) / size\) % 2 \?", r"(mod(float(int(pixel_position.\1 / size)), 2.0) != 0.0 ?"), (r"\(\(int\)\(pixel_position\.(\w) / size\) % 2\)", r"mod(float(int(pixel_position.\1 / size)), 2.0) != 0.0"))
    patch(d, "shaders/Phong.vs", (r"vec3 pixel_position = \(model", "pixel_position = (model"))
    patch(d, "shaders/Phong.ps", (r"varying vec3 normal;", "varying vec3 normal_in;\nvec3 normal;"), (r"normal = normalize\(normal\);", "normal = normalize(normal_in);"))
    patch(d, "shaders/Phong.vs", (r"\bnormal\b(?!_)", "normal_in"))
    compile_cpp(d, libs=["-lGLEW"] + GLUT); a = App(d); s = a.shot("all"); a.close(); print(open(d + "/run.log").read(), end="")
    save("cg1-07-shaders", [s])

GL2 = ["-include", "GL/glew.h", "-include", "GL/glut.h"]; GL2LIB = ["-lSDL", "-lGLEW"] + GLUT
def height_fix(d):   # strict compilers: declare the version, and do not write to a varying
    for f in os.listdir(d + "/shaders"): patch(d, "shaders/" + f, (r"\A", "#version 120\n"))
    patch(d, "shaders/mountain.ps", (r"varying float height;", "varying float height_in;\nfloat height;"), (r"height = height \+", "height = height_in +"))
    patch(d, "shaders/mountain.vs", (r"\bheight\b", "height_in"))

def terrain():
    d = stage("courses/image-synthesis/02-fractal-terrain", "src", "data/scenes"); shutil.copytree(os.path.join(ROOT, "courses/image-synthesis/02-fractal-terrain/data/textures"), d + "/textures")
    patch(d, "framework.cpp", (r"\n\*+\n", "\n")); height_fix(d)
    patch(d, "main.cpp", (r"srand\(time\(NULL\)\)", "srand(7)"), (r"scene_1\.txt", "scene_2.txt")); compile_cpp(d, *GL2, libs=GL2LIB); a = App(d, 5)
    s = []; a.key("shift+d"); a.key("minus", n=5, delay=.2)
    for up in (2, 1, 1): a.key("plus", n=up, delay=.2); s.append(a.shot(f"wire{len(s)}"))
    a.key("plus", n=4, delay=.2); a.key("shift+d"); time.sleep(1); s.append(a.shot("textured")); a.close()
    save("image-synthesis-02-fractal-terrain", s, labels=["3 levels", "4 levels", "5 levels", "Shaded and textured"])

def roads():
    P = "courses/computational-geometry/03-roads-on-terrain"
    d = stage(P, "src", "data/scenes"); shutil.copytree(os.path.join(ROOT, P, "data/textures"), d + "/textures"); height_fix(d)
    patch(d, "decals.cpp", (r"\A", "#include <algorithm>\nusing std::max; using std::min;\n"))
    # The original only works with the extra precision of the old x87 unit: see review/computational-geometry.md
    compile_cpp(d, *GL2, "-mfpmath=387", libs=GL2LIB); a = App(d, 5); s = [a.shot("terrain")]
    for x, y in ((95, 330), (150, 230), (270, 215), (330, 275), (380, 395), (250, 440)): a.click(x, y, 3); time.sleep(.5)
    s.append(a.shot("curve")); a.key("g"); time.sleep(3); s.append(a.shot("both")); a.key("v", "p"); s.append(a.shot("road")); a.close()
    save("computational-geometry-03-roads", s, labels=["Terrain", "Spline drawn by clicking", "Road projected on the terrain", "Final road"])

# ---------------------------------------------------------------- Images
def raytracer():
    d = stage("courses/image-synthesis/01-ray-tracer", "src"); compile_cpp(d, libs=["-lm"]); t = time.time(); sh(["./app"], d, timeout=900)
    out = glob.glob(d + "/*.tga"); print(f"  rendered in {time.time() - t:.1f}s:", [os.path.basename(o) for o in out])
    save("image-synthesis-01-ray-tracer", out[:1])

MAGICK = ["-I/usr/include/ImageMagick-6", "-I/usr/include/x86_64-linux-gnu/ImageMagick-6", "-DMAGICKCORE_HDRI_ENABLE=0", "-DMAGICKCORE_QUANTUM_DEPTH=16"]
def magick(project):
    d = stage(project, "src", "include"); compile_cpp(d, "-I.", *MAGICK, libs=["-lMagick++-6.Q16", "-lMagickCore-6.Q16", "-lm"]); return d

def seam():
    d = magick(CG2 + "01-seam-carving"); src = os.path.join(ROOT, CG2, "01-seam-carving/data/test7.jpg")
    w, h = map(int, sh(["identify", "-format", "%w %h", src], d).split()); new = int(w * .75)
    sh(["./app", src, "out.png", str(new), str(h)], d, timeout=900)
    sh(["convert", src, "-resize", f"{new}x{h}!", "squash.png"], d)
    save("cg2-01-seam-carving", [src, d + "/out.png", d + "/squash.png"], labels=[f"Original {w}x{h}", f"Seam carving {new}x{h}", "Plain resize"])

def quilt():
    P = CG2 + "03-image-quilting"
    d = magick(P); s, l = [], []
    for t, b in (("olives.gif", 40), ("rice.gif", 40)):
        src = os.path.join(ROOT, P, "data/textures", t); o = t.split(".")[0] + "_out.png"
        w = sh(["identify", "-format", "%wx%h", src + "[0]"], d); sh(["convert", src + "[0]", "PNG24:" + t + ".png"], d)
        r = subprocess.run(["./app", t + ".png", o, str(b), "360", "360"], cwd=d, timeout=1500, capture_output=True)
        assert os.path.exists(d + "/" + o), r
        s += [d + "/" + t + ".png", d + "/" + o]; l += [f"Sample {w}", "Synthesized 360x360"]
    save("cg2-03-image-quilting", s, labels=l)

def mesh():
    d = stage(CG2 + "02-mesh-decimation", "src", "include"); os.remove(d + "/Politext.cpp"); shutil.copytree(os.path.join(ROOT, CG2, "02-mesh-decimation/data"), BUILD + "/vtkdata", dirs_exist_ok=True)
    patch(d, "cara.cpp", (r"cara_sfcie->Update\(\);", ""), (r"->SetInput\(", "->SetInputData("), (r"SetSize\(300,300\)", "SetSize(500,500)"),
          (r"num_features_edge\(verts, puntosAdyacentes\[50\], 50\);", r'printf("%ld points: %d simple, %d boundary, %d complex\\n", N, (int)puntosSimples.size(), (int)puntosBoundary.size(), (int)puntosComplex.size()); fflush(stdout);'))
    inc = sorted(glob.glob("/usr/include/vtk-9*"))[0]
    libs = [glob.glob(f"/usr/lib/x86_64-linux-gnu/libvtk{m}-9*.so")[0] for m in "CommonCore CommonDataModel CommonExecutionModel FiltersCore IOLegacy RenderingCore RenderingOpenGL2 InteractionStyle RenderingFreeType RenderingUI".split()]
    open(d + "/init.cpp", "w").write("#include <vtkAutoInit.h>\nVTK_MODULE_INIT(vtkRenderingOpenGL2);VTK_MODULE_INIT(vtkInteractionStyle);\n")
    sh([c if c != "-std=gnu++11" else "-std=gnu++17" for c in CXX] + ["-I" + inc, "-I.", "cara.cpp", "init.cpp", "-o", "app"] + libs, d)
    a = App(d, 4); s = [a.shot("front")]; a.drag(250, 250, 390, 250); s.append(a.shot("side")); a.key("w"); a.drag(250, 250, 160, 270); s.append(a.shot("wire")); a.close()
    print("  " + open(d + "/run.log").read().strip()[:200]); save("cg2-02-mesh", s, labels=["Loaded surface", "Rotated", "Wireframe"])

# ---------------------------------------------------------------- Octave
def neurons():
    d = stage(AI2 + "01-linear-neuron", "src"); octave(d, "rand('seed',1);randn('seed',1);\nfigure('visible','off');\nw=xarxa(0.0001,100)\nxlim([0 60]);\nprint('-dpng','-S700,450','a.png');")
    d2 = stage(AI2 + "02-perceptron", "src"); s = []
    for m, n in (("A", "and"), ("C", "xor")):
        octave(d2, f"rand('seed',3);randn('seed',3);\ny=xarxa(0.01,100,'{m}',0.05,0.2);\nprint('-dpng','-S600,800','{n}.png');"); s.append(f"{d2}/{n}.png")
    save("ai2-neural-networks", [d + "/a.png"] + s, labels=["Linear neuron: learning curve", "Perceptron on AND: solved", "Perceptron on XOR: cannot be separated"], bg="#101014")

def audio():
    d = stage(AM + "04-stft-peaks", "src", "data"); sh("ls", d, shell=True)
    open(d + "/pause.m", "w").write("function pause(varargin)\nerror('stop-after-first-frame');\nend\n")
    octave(d, "x=audioread('nota.wav');\ntry\n ex1_1(x(20000:40000),hanning(700),1024,256);\ncatch\nend\nprint('-dpng','-S800,600','a.png');")
    d2 = stage(AM + "07-harmonic-residual-model", "src", "data")
    octave(d2, """[x,fs]=audioread('parker_piezo_a.wav'); x=x(:,1); x=x(1:min(end,fs*3));
[y,yh,yr]=hprmodel(x,fs,hamming(1023),1024,-85,47,160,1054,5,0.2);
figure('visible','off'); n={'Original','Harmonic part','Residual (noise) part'}; s={x,yh,yr};
for i=1:3
 subplot(3,1,i); [S,f,t]=specgram(s{i},1024,fs,hanning(1024),768); S=20*log10(abs(S)+1e-6); imagesc(t,f(1:200),S(1:200,:),[-70 30]); axis xy; title(n{i}); ylabel('Hz');
end
colormap(jet); print('-dpng','-S800,800','b.png');""")
    save("audio-spectral-models", [d + "/a.png", d2 + "/b.png"], labels=["Lab 4: spectral peaks of one frame", "Lab 7: guitar split into harmonics and noise"])

# ---------------------------------------------------------------- Text programs
def puzzle():
    d = stage(AI1 + "01-fifteen-puzzle", "src", "data"); out = ""
    sh("g++ -O2 -w *.cxx -o solver", d, shell=True)
    for i in (1, 2, 3):
        o = sh(["./solver", f"instance-{i}.txt"], d, input=b"1\n", timeout=300); out += f"$ ./solver instance-{i}.txt\n" + o[o.index("Puzzle:"):].replace("\n\n", "\n").strip() + "\n\n"
    terminal("ai1-01-fifteen-puzzle", out.strip(), "IDA* solver")

def treasure():
    d = stage(AI1 + "03-find-the-treasure", "src", "data"); shutil.copytree(os.path.join(ROOT, AI1, "03-find-the-treasure/third_party/ffha"), d + "/seq-sat-ffha")
    f = d + "/seq-sat-ffha"; print("  building the planner"); o = sh("make CFLAGS='-O2 -fcommon -w -ansi' 2>&1 | tail -5", f, shell=True); assert os.path.exists(f + "/ffha"), o
    # -ansi matters: ff.h defines INFINITY as -1, and newer defaults replace it with the real one
    out = py2(d, "Main.py", "1\nInstance1_Player.pddl\nInstance1_Guardian.pddl\n" + "\n" * 200, 300); open(d + "/run.log", "w").write(out); return d, out

def pos_tagging():
    d = stage(CL + "01-pos-tagging", "src", "data"); os.symlink(os.path.join(ROOT, CL, "data/corpus.txt"), d + "/corpus.txt")
    o = py2(d, "practica1.py", "1\ncorpus.txt\n3\ntest_1.txt\n5\ntest_1_procesado.txt\ngold_standard_1.txt\n4\ntest_1.txt\n5\ntest_1_BaselineTagged.txt\ngold_standard_1.txt\n7\n")
    r = re.findall(r"Total paraules: (\d+)\s+Paraules ben categorizadas: (\d+)\s+Porcentatge d'encert: ([\d.]+)%", o); assert len(r) == 2, o
    tag = open(d + "/test_1_procesado.txt", encoding="latin1").read().split("\n")[:14]
    return "$ python2 practica1.py      (trained on corpus.txt, tested on test_1.txt)\n\n" + "\n".join("  " + x.replace("\t", "  ->  ") for x in tag) + "\n  ...\n\n" + "\n".join(f"{n}: {b} of {t} words right = {float(p):.1f}%" for n, (t, b, p) in zip(("Most frequent tag", "3-tag baseline   "), r))

def viterbi():
    d = stage(CL + "03-smoothing-evaluation", "src", "data")
    o = py2(d, "main.py", "1\n1\nel gobierno aprueba la nueva ley\n6\n"); open(d + "/run.log", "w").write(o); return o

def earley():
    d = stage(CL + "04-earley-parser", "src", "data")
    o = py2(d, "main.py", "1\ngramatica.txt\nlexico.txt\n2\n3\nLas temperaturas bajaran en Barcelona\n4\n6\n8\n"); open(d + "/run.log", "w").write(o); return o

def language():
    terminal("nlp-01-pos-tagging", pos_tagging(), "Part-of-speech tagging")
    o = viterbi(); i = o.find("Introduce la frase"); terminal("nlp-03-viterbi", "$ python2 main.py\n" + o[i:i + 760], "Viterbi tagger")
    o = earley(); i = o.find("---------------GRAMATICA"); o = re.sub(r"-+WELCOME TO OUR PROGRAM-+.*?8\.\t Salir del programa\s*", "", o[i:], flags=re.S); terminal("nlp-04-earley-parser", "$ python2 main.py\n" + o, "Earley parser", max_lines=80)

def swipl(d, f, goal): return sh(["swipl", "-q", "-g", f"catch(({goal}),E,(print_message(error,E))),halt", f], d, timeout=60).strip()
def prolog():
    a, c = stage(CO + "01-lists-and-puzzles", "src"), stage(CO + "04-statement-codegen", "src"); f = lambda d, p: os.path.basename(glob.glob(d + "/" + p)[0])
    q = lambda s: re.sub(r"Warning:.*\n?", "", s).strip()
    t = "?- solution(Street).        % who lives where?\n" + q(swipl(a, f(a, "*Ej2.pl"), "solution(S), forall(member(H,S),(write('   '),print(H),nl))"))
    t += "\n\n?- sudoku([1,_,_,_, _,_,3,_, _,4,_,_, _,_,_,2]).\n" + q(swipl(a, f(a, "*Ej3.pl"), "once(sudoku([1,_,_,_,_,_,3,_,_,4,_,_,_,_,_,2]))"))
    t += "\n\n?- encodestatement( while(x > 0, (y := y*x ; x := x-1)), ... ).      % compile to assembly\n"
    t += q(swipl(c, f(c, "*.pl"), "D=dic(x,10,_,dic(y,11,_,_)), encodestatement(while(test(>,name(x),const(0)),(assign(name(y),expr(*,name(y),name(x)));assign(name(x),expr(-,name(x),const(1))))),D,C), numbervars(C,0,_), P=(p(P0,(A;B)):-true), assertz((show((X;Y)):-!,show(X),show(Y))), assertz((show(label(L)):-!,format('~p:~n',[L]))), assertz((show(instr(O,Ar)):-format('    ~w ~p~n',[O,Ar]))), show(C)"))
    terminal("compilers-prolog", t, "Prolog: puzzles and a small compiler")

def dialogue():
    d = stage("final-project/dialogue-planner", "v0.2"); plan = open(d + "/resultado-lama2011.txt.1").read(); o = py2(d, "binary-search.py", "16\n")
    dom = open(d + "/domainPython.pddl").read(); i = dom.find("(:action")
    terminal("final-project-dialogue-planner", f"$ python2 binary-search.py\n{o.strip()} 16\n\n-> domainPython.pddl ({dom.count('(:action')} question actions generated)\n\n" + dom[i:i + 420].rstrip() + "\n    ...\n\nPlan found by the LAMA planner in 2012 (questions to ask, in order):\n" + plan, "Dialogue planner")

def treasure_shot():
    d, out = treasure(); boards = [b for b in re.split(r"\x1b\[H\x1b\[J(?:\x1b\[3J)?|\x1b\[H\x1b\[2J(?:\x1b\[3J)?", out)[1:] if "#" in b]
    pick = [boards[0], boards[len(boards) // 3], boards[2 * len(boards) // 3], boards[-1]]
    s = [terminal("", b.strip("\n"), t, save_to=f"{d}/{i}.png") for i, (b, t) in enumerate(zip(pick, ("Start", "Later", "Later", "End")))]
    print(f"  {len(boards)} boards; ends with:", " ".join(out.split())[-90:]); save("ai1-03-find-the-treasure", s)

DEMOS = dict(first=first, puzzle=puzzle, lines=lines, transforms=transforms, cameras=cameras, bspline=bspline, shaders=shaders, terrain=terrain, roads=roads, raytracer=raytracer, seam=seam, quilt=quilt, mesh=mesh,
             neurons=neurons, audio=audio, treasure=treasure_shot, language=language, prolog=prolog, dialogue=dialogue)
if __name__ == "__main__":
    bad = []
    for n in sys.argv[1:] or DEMOS:
        print(n)
        try: DEMOS[n]()
        except Exception as e: bad.append(n); traceback.print_exc()
    print("Failed: " + ", ".join(bad) if bad else "All demos ran."); sys.exit(bool(bad))
