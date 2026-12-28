# Demos

Builds and runs the old projects on Linux, and saves a screenshot of each in [`docs/screenshots`](../docs/screenshots).

```bash
python3 demos/run_demos.py            # everything
python3 demos/run_demos.py roads      # one
```

Each demo works on a copy in `build/`. The fixes that old code needs are written in [`run_demos.py`](run_demos.py), next to the demo that uses them.

## You need

- `g++`, `cmake`, FreeGLUT, GLEW, SDL 1.2, Magick++ 6, VTK 9
- `octave`, `swi-prolog`, ImageMagick
- A display. Without one: `Xvfb :77 -screen 0 1280x1024x24 &`, a window manager such as `openbox`, and `export DISPLAY=:77`
- `xdotool`, which presses the keys
- Python 2.7 for the linguistics and treasure demos: `export PYTHON2=/path/to/python2.7`
