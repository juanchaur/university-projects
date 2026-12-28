# Computer Graphics 2: Infografia II (2010)

[Course](../courses/computer-graphics-2) | [Seam carving rewrite](modern/seam_carving.hpp)

## Seam carving

![Then and now](seam-carving-then-now.png)

The image gets narrower by removing the paths that matter least. The horse gets thinner in both versions, because neither knows what a horse is.

### 1. It only looks at red

```cpp
Imagen & tmp = temporal.gradiente();     // temporal is the red channel
```

Edges that exist only in green or blue are invisible to it. **Now:** energy comes from brightness, using all three channels.

### 2. A tie goes the wrong way

```cpp
if (lpos < pos && lpos < rpos) posiciones.push_back(minpos - 1);
else if (rpos < pos && rpos < lpos) posiciones.push_back(minpos + 1);
else posiciones.push_back(minpos);
```

When left and right are equal and both better than the middle, it goes to the middle. That is rare: 157 of 58,138 rows in the test photo.

### 3. Everything is computed again for every seam

Each seam allocates new images, recomputes every pixel and rescales the result to 0-256, although only the order matters.

**Now:** one buffer, edited in place, and only the pixels beside the seam are updated. It is about 20 times faster on the photo above and 7 to 12 times on a 1024x768 one.

## Image quilting

![Quilting](../docs/screenshots/cg2-03-image-quilting.png)

Small samples become larger textures by overlapping blocks and cutting along the best path. It still works well.

### 4. A sum that is not a sum

```cpp
valorIluminacion = (0.299*R)+(0.587*G)+(0.11*B);     // should be +=
```

The comment above says "the sum of the illumination". It keeps only the last pixel of each block. Blue should also be 0.114.

### 5. The difference that is not a difference

```cpp
double difIlum = pow(ilImg[i] + ilTex[i], 2);        // should be a minus
```

Texture transfer should pick blocks whose brightness is close to the photo's. This picks dark ones. It also compares block `i` of the texture with block `i` of the photo, not with the place being painted. Together with the previous point, the transfer mode could not follow the photo properly.

### 6. Destroying things that are still in use

```cpp
(*bloqueB).~Imagen();
```

Calling the destructor by hand frees the pixels but leaves the block in the list, and the code reads it again for the next block. AddressSanitizer reports this as a use-after-free. In practice the picture usually comes out fine, which is the worst kind of bug.

**Now:** a class that holds a `std::vector` needs no destructor at all.

## Mesh decimation

![Mesh](../docs/screenshots/cg2-02-mesh.png)

Unfinished, and the notes say so: normals failed because `verts->GetPoint()` "returns the same coordinates for different ids".

The answer, 16 years later: that function returns a pointer to **one shared buffer**, overwritten on each call. The six pointers were the same pointer. Passing your own array, `verts->GetPoint(id, xyz)`, fixes it. Also, `productoVectorial` writes to a pointer that was never given any memory.

The part that was finished works: 2,205 points, of which 2,021 are simple and 184 are on the border.
