# Playground

Twelve demos you can play in a browser, rewritten from the projects in this repo.

**[Play them here](https://juanchaur.github.io/university-projects/)**

```bash
python3 -m http.server -d play    # then open http://localhost:8000
```

| File | Demos |
|---|---|
| `js/space.js` | Road, roller coaster, mountain, shaders, ray tracer |
| `js/images.js` | Seam carving, image quilting |
| `js/puzzles.js` | 15-puzzle, treasure island |
| `js/flat.js` | Pixels, neuron, sound |
| `js/core.js`, `js/main.js` | Shared controls, and the switch between demos |

There is nothing to build. The 3D demos load three.js from a CDN. Photos you open stay in your browser.

## Publish a change

The site is the `gh-pages` branch, which holds a copy of this folder. After committing to `main`:

```bash
git push origin $(git subtree split --prefix play main):refs/heads/gh-pages --force
```
