#!/usr/bin/env bash
# Builds the old and new code side by side and prints the comparison used in the reviews.
set -euo pipefail
cd "$(dirname "$0")"; root=$(cd ../.. && pwd); out="$root/build/review"; mkdir -p "$out"
geo="$root/courses/computational-geometry/03-roads-on-terrain"; seam="$root/courses/computer-graphics-2/01-seam-carving"
common="-O2 -fpermissive -w -include cstring -include cstdlib -include cmath -include cstdio -include cassert"
gl="-include GL/glew.h -include GL/glut.h"
for fpu in sse 387; do
  for f in decals spline mesh framework parser camera; do
    g++ $common -std=gnu++11 $gl -include "$PWD/minmax.h" -mfpmath=$fpu -c "$geo/src/$f.cpp" -o "$out/$f-$fpu.o"
  done
  g++ $common -std=c++20 $gl -I"$geo/src" -c road_bench.cpp -o "$out/road-$fpu.o"
  g++ "$out"/{road,decals,spline,mesh,framework,parser,camera}-$fpu.o -lSDL -lGLEW -lglut -lGLU -lGL -o "$out/road-$fpu"
  echo "== Roads, old code compiled for $([ $fpu = sse ] && echo 'a modern CPU' || echo 'the old x87 floating-point unit')"
  "$out/road-$fpu" "$geo/data/scenes/mesh.txt"
done
im="-I/usr/include/ImageMagick-6 -I/usr/include/x86_64-linux-gnu/ImageMagick-6 -DMAGICKCORE_HDRI_ENABLE=0 -DMAGICKCORE_QUANTUM_DEPTH=16"
for f in Imagen inout utiles; do g++ $common -std=gnu++11 $im -I"$seam/include" -c "$seam/src/$f.cpp" -o "$out/$f.o"; done
g++ $common -std=c++20 $im -I"$seam/include" seam_bench.cpp "$out"/{Imagen,inout,utiles}.o -lMagick++-6.Q16 -lMagickCore-6.Q16 -o "$out/seam"
echo "== Seam carving"; cd "$out"; for p in Desert.jpg:250 test7.jpg:180; do ./seam "$seam/data/${p%:*}" "${p#*:}"; mv old.png "old-${p%.*}.png"; mv new.png "new-${p%.*}.png"; done
