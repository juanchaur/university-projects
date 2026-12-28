# Code review, 15 years later

What would a reviewer say today about code we wrote in 2010 and 2011? These notes go through the three graphics courses, with the real old code next to a modern rewrite, and measurements of both.

| Review | Best find |
|---|---|
| [Computational Geometry](computational-geometry.md) | The road only works because of a floating-point unit that PCs have since stopped using |
| [Computer Graphics 1](computer-graphics-1.md) | The "Bresenham" menu entry has always drawn with DDA |
| [Computer Graphics 2](computer-graphics-2.md) | A brightness sum that keeps only the last pixel |

## Scoreboard

Same input for both versions, measured on one machine with [`bench/run.sh`](bench/run.sh). Times change a little between runs.

| | Then | Now |
|---|---|---|
| Road on terrain, built for today's CPUs | 44.6% of the road appears, 41 ms | all of it, 2.2 ms |
| Road on terrain, built for the old x87 unit | all of it, 49 ms | all of it, 2.3 ms |
| Seam carving, 713x326, 180 seams | about 800 ms | about 40 ms |
| Seam carving, 1024x768, 250 seams | 4.3 to 5 s | 0.35 to 0.75 s |

The old road and the rewrite cover the same area when the old one has its extra precision, so the 2011 algorithm was right. The arithmetic was the fragile part.

## What was already good

- The algorithms are correct, and they were written by hand: clipping, splines, B-splines, seams, quilting.
- Code was split into classes by topic (`Mesh`, `Camera`, `Shader`, `Spline`), and the ray tracer's plane test was reused in the road project.
- Comments explain the maths, not just the code.
- Almost all of it still compiles and runs.

## Habits that changed

| In 2010 | Today |
|---|---|
| `new` everywhere, and calling `~Imagen()` by hand | values and `std::vector`; almost no `delete` |
| Comparing floats with a fixed `1e-5` | a sign test that needs no tolerance |
| On error, print, wait for a key and `exit(0)` | exceptions, or returning an error |
| Commented-out blocks and `_v5.5b` in email subjects | version control |
| "It looks right on screen" | small tests that check a property |
| A frame is the unit of time | elapsed time, so speed does not depend on the computer |

## Run it

```bash
cmake -S review/modern -B build/modern && cmake --build build/modern && ctest --test-dir build/modern
bash review/bench/run.sh
```
