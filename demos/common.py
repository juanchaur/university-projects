"""Helpers for the demos: stage a project in build/, patch the copy, compile it,
drive it on a virtual display and take screenshots. The original source is never changed."""
import os, re, shutil, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD, SHOTS = os.path.join(ROOT, "build"), os.path.join(ROOT, "docs", "screenshots")
PY2 = os.environ.get("PYTHON2", "python2.7")
CXX = ["g++", "-O2", "-std=gnu++11", "-fpermissive", "-w"] + sum((["-include", h] for h in ("cstring", "cstdlib", "cmath", "cstdio", "ctime", "limits", "cassert")), [])
GLUT = ["-lglut", "-lGLU", "-lGL"]

def stage(project, *parts):
    """Copy a project's folders (src, data...) flat into build/<project>."""
    d = os.path.join(BUILD, project.replace("/", "_"))
    shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    for part in parts:
        shutil.copytree(os.path.join(ROOT, project, part), d, dirs_exist_ok=True)
    return d

def patch(d, name, *subs):
    f = os.path.join(d, name); s = open(f, encoding="utf-8").read()
    for a, b in subs:
        s, n = re.subn(a, b, s)
        assert n, f"patch did not match in {name}: {a}"
    open(f, "w", encoding="utf-8").write(s)

def sh(cmd, cwd, **kw):
    r = subprocess.run(cmd, cwd=cwd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **kw)
    out = r.stdout.decode("utf-8", "replace") if isinstance(r.stdout, bytes) else r.stdout
    if r.returncode and not kw.get("shell"): raise RuntimeError(f"{cmd[0]} failed:\n{out[-3000:]}")
    return out

def compile_cpp(d, *flags, libs=GLUT):
    src = [f for f in sorted(os.listdir(d)) if f.endswith(".cpp")]
    sh(CXX + list(flags) + src + ["-o", "app"] + list(libs), d)

class App:
    """A GLUT program running on the current X display."""
    def __init__(self, d, wait=2.0):
        self.d = d; self.log = open(os.path.join(d, "run.log"), "w")
        self.p = subprocess.Popen(["./app"], cwd=d, stdout=self.log, stderr=self.log, stdin=subprocess.DEVNULL)
        time.sleep(wait)
        if self.p.poll() is not None: raise RuntimeError("app exited: " + open(os.path.join(d, "run.log")).read()[-2000:])
        self.w = subprocess.check_output(["xdotool", "search", "--onlyvisible", "--name", ".+"]).split()[-1].decode()
        subprocess.call(["xdotool", "windowfocus", "--sync", self.w])
    def key(self, *keys, n=1, delay=0.03):
        for _ in range(n):
            for k in keys: subprocess.call(["xdotool", "key", k]); time.sleep(delay)
    def click(self, x, y, button=1):
        subprocess.call(["xdotool", "mousemove", "--window", self.w, str(x), str(y)]); time.sleep(.1)
        subprocess.call(["xdotool", "click", str(button)]); time.sleep(.25)
    def drag(self, x0, y0, x1, y1, button=1):
        x = ["xdotool"]; subprocess.call(x + ["mousemove", "--window", self.w, str(x0), str(y0)]); time.sleep(.1)
        subprocess.call(x + ["mousedown", str(button)]); time.sleep(.1)
        for i in range(1, 11): subprocess.call(x + ["mousemove", "--window", self.w, str(x0 + (x1 - x0) * i // 10), str(y0 + (y1 - y0) * i // 10)]); time.sleep(.03)
        subprocess.call(x + ["mouseup", str(button)]); time.sleep(.3)
    def shot(self, name):
        out = os.path.join(self.d, name + ".png"); time.sleep(.4)
        subprocess.check_call(["import", "-window", self.w, out]); return out
    def close(self): self.p.kill(); self.p.wait(); self.log.close()

def save(name, images, tile=None, geometry="+6+6", bg="#101014", labels=None):
    """Join images side by side into docs/screenshots/<name>.png."""
    os.makedirs(SHOTS, exist_ok=True); out = os.path.join(SHOTS, name + ".png")
    if len(images) == 1 and not labels: subprocess.check_call(["convert", images[0], "-strip", out])
    else:
        a = ["montage"]
        for i, im in enumerate(images): a += ["-label", labels[i] if labels else "", im]
        subprocess.check_call(a + ["-tile", tile or f"{len(images)}x", "-geometry", geometry, "-background", bg, "-fill", "#dddddd", "-pointsize", "16", "-strip", out])
    print("  saved", os.path.relpath(out, ROOT)); return out

def terminal(name, text, title="", width=100, max_lines=46, save_to=None):
    """Render program output as a terminal screenshot."""
    from PIL import Image, ImageDraw, ImageFont
    base = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono"
    f, fb = ImageFont.truetype(base + ".ttf", 15), ImageFont.truetype(base + "-Bold.ttf", 14)
    text = re.sub(r"\x1b\[[0-9;?]*[A-Za-z]", "", text).expandtabs(4)
    lines = [l[i:i + width] for l in text.split("\n") for i in range(0, max(len(l), 1), width)]
    if len(lines) > max_lines: lines = lines[:max_lines - 1] + ["..."]
    cols = max([len(l) for l in lines] + [len(title) + 12, 40]); W, H = int(cols * 9.03) + 36, len(lines) * 19 + 56
    im = Image.new("RGB", (W, H), "#16181d"); d = ImageDraw.Draw(im); d.rectangle((0, 0, W, 30), fill="#262a33")
    for i, c in enumerate(("#ff5f57", "#febc2e", "#28c840")): d.ellipse((12 + i * 18, 10, 22 + i * 18, 20), fill=c)
    d.text((76, 7), title, font=fb, fill="#aab2c0")
    for i, l in enumerate(lines): d.text((18, 42 + i * 19), l, font=f, fill="#7ee787" if l.startswith(("$ ", "?- ", ">> ")) else "#e6e6e6")
    out = save_to or os.path.join(SHOTS, name + ".png"); os.makedirs(os.path.dirname(out), exist_ok=True); im.save(out, optimize=False)
    if not save_to: print("  saved", os.path.relpath(out, ROOT))
    return out

def py2(d, script, stdin, timeout=900):
    os.environ["PYTHONIOENCODING"] = "utf-8"; os.environ.setdefault("TERM", "xterm")
    return sh([PY2, "-u", script], d, input=stdin.encode(), timeout=timeout)

def octave(d, code):
    open(os.path.join(d, "demo_run.m"), "w").write("1;\npkg load signal\nset(0,'defaultfigurevisible','off');\n" + code)
    return sh(["octave", "--no-gui", "--quiet", "demo_run.m"], d, timeout=900)
