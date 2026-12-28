# Computational Geometry: roads on terrain (2011)

[Project](../courses/computational-geometry/03-roads-on-terrain) | [Rewrite](modern/road.hpp)

![Demo](../docs/screenshots/computational-geometry-03-roads.png)

You click points on a mountain, a spline becomes a flat road, and the road is cut against the terrain and glued on top.

## 1. The bug the old computer was hiding

To know if a point is inside a triangle, we split the triangle in three and compared areas:

```cpp
float area = 0;
area = getAreaTriangle(pts[0], pts[1], pts[2]);
area -= getAreaTriangle(point, pts[0], pts[1]);
area -= getAreaTriangle(point, pts[2], pts[1]);
area -= getAreaTriangle(point, pts[0], pts[2]);
if (area > -SMALL_AMOUNT && area < SMALL_AMOUNT)   // 1e-5
    return true;
```

The areas are built from products of coordinates in the hundreds. A 32-bit float has about 7 digits, so the rounding error is often larger than `0.00001`, and points that are inside get rejected.

Built today, this function recognises **28.3%** of 20,000 points that are inside by construction. More than half of the road disappears, and clicks on the mountain are missed.

It worked in 2011 most likely because 32-bit programs then used the x87 floating-point unit, which kept 80 bits in its registers. Compiling the same source with `-mfpmath=387` takes the result from 28.3% to **100%**.

**Now:** ask on which side of each edge the point lies. There is no subtraction of areas and no tolerance.

```cpp
double side(const Vertex& a, const Vertex& b, const Vertex& p) {
    return (b.x - a.x) * (p.z - a.z) - (b.z - a.z) * (p.x - a.x);
}
```

## 2. Two mistakes that cancel out

`Mesh::interpolateCoords` finds the texture position of a point:

```cpp
Vector3 v0 = points[triangle.v[2]] - points[triangle.v[0]];
Vector3 v1 = points[triangle.v[1]] - points[triangle.v[0]];
Vector3 v2 = pPrima - points[triangle.v[1]];              // should be v[0]
```

The last line measures from the wrong corner. Every `v` coordinate comes out between -1 and 0 instead of 0 and 1. Nobody noticed because the texture repeats, so -0.3 and 0.7 show the same pixel.

**Now:** the clipper carries the texture position along with each point, so there is nothing to recompute.

## 3. Every road triangle looks at the whole mountain

`getColisionTrianglesAproximation` walks over all 8,875 terrain triangles for each of the 132 road triangles, and copies three points each time.

**Now:** a grid over the terrain returns only the nearby triangles. With the simpler clipping, the whole step goes from about 45 ms to about 2.3 ms.

## 4. Smaller things

- **The last line is read twice.** `while (!feof(f))` runs once more after the end of the file. `mesh.txt` has 8,874 triangles and the program loads 8,875.
- **Clicking the sky adds a point.** If no triangle is hit, `nearestPoint` stays at -1 and the point lands in the middle of the map.
- **The road runs a little too long.** The last step of the spline goes past `t = 1` and adds an extra piece.
- **The library can close the program.** Errors wait for keyboard input and then call `exit(0)`, which also reports success.
- **Memory is never returned.** Pressing `g` twice leaves the first road mesh behind.

## What I would keep

Projecting everything onto the ground plane first is the right idea: it turns a 3D problem into a 2D one. The rewrite does the same.
