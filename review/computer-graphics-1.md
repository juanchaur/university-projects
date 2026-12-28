# Computer Graphics 1: Infografia I (2010)

[Course](../courses/computer-graphics-1) | [Lines and circles](modern/raster.hpp) | [B-spline](modern/bspline.hpp)

## 1. The menu entry that lies

Project 1 lets you pick a line algorithm from the menu or the keyboard. This is the menu's "Bresenham":

```cpp
case alg2:
{
    DDA=false;
    DDA = true;          // copy and paste
    Bresenham = false;
```

It always drew with DDA. The `2` key is correct, and the two lines look nearly the same on screen, which is why it survived.

**Now:** three booleans that must never disagree are one `enum class Tool { Dda, Bresenham, Circle }`.

## 2. Drawing a line changes the line

`CalculePointsUsingBresenham` swaps the line's own `start` and `end` for steep lines, and does not swap them back:

```
line (0,0)-(2,9)   after one call it is (0,0)-(9,2)
```

Call it twice and you get two different lines. The program never did, so it never showed.

**Now:** the function takes the two points by value, handles all directions with one loop, and cannot modify anything.

## 3. DDA gives positions, not pixels

For (0,0) to (5,2) it returns seven points: the start again, then `(0.5, 0.5) (1.5, 0.9) ...`, ending at `(5.5, 2.5)`, past the end. Rounding is left to OpenGL. A line of length zero divides by zero.

The circle is right, but repeats points where the octants meet: 296 points for a radius of 50, of which 284 are different.

## 4. One step past the end of the curve

![B-spline demo](../docs/screenshots/cg1-06-bspline-rollercoaster.png)

At `t = 1`, `getNormalizedInterpolatedPoint` reads one control point past the end of the vector. That value is multiplied by zero, so the picture is right by luck. The drawing loop also avoids it by luck: adding `0.001f` a thousand times gives `0.9999908`.

**Now:** `t = 1` belongs to the last segment, and a curve with fewer than four points is an error.

## 5. Time measured in frames

```cpp
tPunto_Mobil += 0.003*velPunto_Mobil*0.01;    // once per drawn frame
```

The cube moves faster on a faster computer. The terrain project, a year later, already used elapsed time.

## 6. Shaders that only NVIDIA liked

![Shaders](../docs/screenshots/cg1-07-shaders.png)

`checker` uses C casts such as `(int)(x)`, and `Phong.ps` writes to an input. NVIDIA's compiler of the time was permissive, and stricter ones reject both. The demo fixes a copy of those two shaders.

`Phong.vs` also declares a second `pixel_position` inside `main`, which hides the real one. The fragment shader never received the position it lights with.

## A modern version of the whole course

- Send triangles once in a vertex buffer, instead of `glBegin`/`glEnd` every frame.
- Use a tested maths library (GLM) instead of a new `Matrix44` in each project.
- Keep one shared `framework`, not a slightly different copy per project.
