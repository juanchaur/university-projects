# University projects

**[Play the demos](https://juanchaur.github.io/university-projects/)**

Some of my university coursework from 2010 to 2012, recovered from old emails and running again. This is only what I could find, not all of it.

Many projects were done with classmates.

| | |
|---|---|
| ![computational-geometry-03-roads](docs/screenshots/computational-geometry-03-roads.png) | ![image-synthesis-02-fractal-terrain](docs/screenshots/image-synthesis-02-fractal-terrain.png) |
| ![image-synthesis-01-ray-tracer](docs/screenshots/image-synthesis-01-ray-tracer.png) | ![cg1-06-bspline-rollercoaster](docs/screenshots/cg1-06-bspline-rollercoaster.png) |
| ![cg2-01-seam-carving](docs/screenshots/cg2-01-seam-carving.png) | ![cg2-03-image-quilting](docs/screenshots/cg2-03-image-quilting.png) |
| ![cg1-07-shaders](docs/screenshots/cg1-07-shaders.png) | ![ai1-03-find-the-treasure](docs/screenshots/ai1-03-find-the-treasure.png) |

[All screenshots](docs/screenshots)

## Courses

| Course | Language | Projects |
|---|---|---|
| [Computer Graphics 1](courses/computer-graphics-1) | C++, OpenGL | 8 |
| [Computer Graphics 2](courses/computer-graphics-2) | C++, Magick++, VTK | 3 |
| [Image Synthesis](courses/image-synthesis) | C++, OpenGL | 2 |
| [Computational Geometry](courses/computational-geometry) | C++, OpenGL | 1 |
| [Audio and Music](courses/audio-and-music) | Octave / MATLAB | 6 |
| [Artificial Intelligence 1](courses/artificial-intelligence-1) | PDDL, Python 2 | 3 |
| [Artificial Intelligence 2](courses/artificial-intelligence-2) | Octave / MATLAB | 2 |
| [Compilers 2](courses/compilers-2) | Prolog | 4 |
| [Computational Linguistics](courses/computational-linguistics) | Python 2 | 4 |
| [Dialogue planner](dialogue-planner) | PDDL | 1 |

## Play

[Twelve of these projects as browser demos](https://juanchaur.github.io/university-projects/) ([code](play)): build a road and drive on it, ride the roller coaster, move the mirror balls.

## Then and now

[The code review](review) looks at the graphics and geometry courses 15 years later, with a modern rewrite, tests and timings.

## Layout

```
courses/<course>/<number-project>/
    src/  include/      the code
    data/  results/     inputs, and outputs from the time
    docs/               assignments and reports
    third_party/        code written by others
dialogue-planner/       an experiment outside the courses
demos/                  builds and runs the old code, and takes the screenshots
play/                   browser versions you can play
review/                 the code review and the modern versions
docs/screenshots/       what the demos produce
```

Gaps in the numbers are projects that were not in the emails.

The old code is as it was handed in. Only the text encoding of 15 files changed, to UTF-8, and duplicate copies were left out. When something needs a fix to run today, [`demos`](demos) fixes a temporary copy.
