// Seam carving (shrink a photo) and image quilting (grow a texture).
{
  const buffer = (w, h) => { const c = document.createElement('canvas'); c.width = w; c.height = h; return [c, c.getContext('2d', { willReadFrequently: true })]; };

  // A beach painted in code, so the demo opens with a picture of its own
  function beach(w, h) {
    const [c, g] = buffer(w, h), r = random(11), grad = (y0, y1, a, b) => { const q = g.createLinearGradient(0, y0, 0, y1); q.addColorStop(0, a); q.addColorStop(1, b); return q; };
    g.fillStyle = grad(0, h * .55, '#2f9fe0', '#c9ecf7'); g.fillRect(0, 0, w, h * .55); g.fillStyle = '#fff3b0'; g.beginPath(); g.arc(w * .5, h * .17, h * .07, 0, 7); g.fill();
    g.fillStyle = '#ffffffcc'; for (const [x, y, s] of [[.28, .14, 1], [.63, .3, .7], [.93, .1, .8]]) for (const [a, b, q] of [[-22, 4, 12], [0, 0, 17], [20, 5, 11]]) { g.beginPath(); g.ellipse(x * w + a * s, y * h + b * s, q * s * 1.3, q * s * .75, 0, 0, 7); g.fill(); }
    g.fillStyle = grad(h * .5, h * .7, '#1273a8', '#46c3cf'); g.fillRect(0, h * .5, w, h * .2); g.strokeStyle = '#ffffff55'; g.lineWidth = 1.5; for (let i = 0; i < 30; i++) { const x = r() * w, y = h * (.52 + r() * .15); g.beginPath(); g.moveTo(x, y); g.lineTo(x + 8 + r() * 16, y); g.stroke(); }
    g.fillStyle = grad(h * .68, h, '#f3dda3', '#dcb469'); g.beginPath(); g.moveTo(0, h * .7); for (let x = 0; x <= w; x += 8) g.lineTo(x, h * .69 + Math.sin(x / 38) * 4); g.lineTo(w, h); g.lineTo(0, h); g.fill();
    for (let i = 0; i < 500; i++) { g.fillStyle = r() < .5 ? '#c99c5055' : '#fff1c855'; g.fillRect(r() * w, h * (.74 + r() * .26), 2, 1); }
    const lx = w * .14; g.fillStyle = '#7b5a3c'; g.beginPath(); g.ellipse(lx, h * .72, 46, 16, 0, 0, 7); g.fill(); for (let i = 0; i < 6; i++) { g.fillStyle = i % 2 ? '#fff' : '#d8352a'; const a = 15 - i * 1.2, b = a - 1.2, y = h * .7 - i * h * .075; g.beginPath(); g.moveTo(lx - a, y); g.lineTo(lx + a, y); g.lineTo(lx + b, y - h * .075); g.lineTo(lx - b, y - h * .075); g.fill(); } g.fillStyle = '#ffd94a'; g.fillRect(lx - 7, h * .2, 14, h * .052); g.fillStyle = '#8e1c15'; g.beginPath(); g.moveTo(lx - 11, h * .2); g.lineTo(lx, h * .14); g.lineTo(lx + 11, h * .2); g.fill();
    const bx = w * .77, by = h * .24, R = h * .13; ['#e0218a', '#ffb52e', '#e0218a', '#ffb52e', '#e0218a'].forEach((q, i) => { g.fillStyle = q; g.beginPath(); g.ellipse(bx, by, R * (1 - i * .21), R * 1.08, 0, 0, 7); g.fill(); }); g.strokeStyle = '#543'; g.lineWidth = 1.5; for (const d of [-1, 1]) { g.beginPath(); g.moveTo(bx + d * R * .55, by + R * .9); g.lineTo(bx + d * 8, by + R * 1.45); g.stroke(); } g.fillStyle = '#8a5526'; g.fillRect(bx - 9, by + R * 1.43, 18, 13);
    const ux = w * .53, uy = h * .8; g.strokeStyle = '#6a4a2a'; g.lineWidth = 4; g.beginPath(); g.moveTo(ux, uy - 46); g.lineTo(ux + 6, uy + 26); g.stroke(); ['#1b9c85', '#fff', '#1b9c85', '#fff', '#1b9c85'].forEach((q, i) => { g.fillStyle = q; g.beginPath(); g.moveTo(ux, uy - 50); g.arc(ux, uy - 14, 42, Math.PI + i * Math.PI / 5, Math.PI + (i + 1) * Math.PI / 5); g.fill(); }); g.fillStyle = '#d8352a'; g.fillRect(ux + 18, uy + 20, 46, 8);
    return c;
  }

  demos.push({
    id: 'shrink', name: 'Shrink a photo', title: 'Making a photo narrower without squashing it', shot: 'shrink', cap: 'seam carving in C++, 2010.',
    hint: 'Press Shrink. Paint something red first to make it disappear.',
    how: 'The program finds the path from top to bottom that crosses the least detail, usually sky or sand, and takes it out. Doing that again and again makes the photo narrower while the interesting parts stay as they are.',
    now: 'The 2010 version looked only at the red part of each color and started from zero for every path. The new one uses all the colors and is about 20 times faster. The paint brushes are new too.',
    start(ui) {
      let w, h, W0, px, mark, lastSeam = null, running = false, target = 0, brush = 'erase', src = null, view = {};
      const load = img => { const k = Math.min(560 / img.width, 340 / img.height, 1), cw = Math.max(8, Math.round(img.width * k)), ch = Math.max(8, Math.round(img.height * k)), [, g] = buffer(cw, ch); g.drawImage(img, 0, 0, cw, ch); src = g.getImageData(0, 0, cw, ch); reset(); };
      const reset = () => { w = W0 = src.width; h = src.height; px = new Uint8ClampedArray(src.data); mark = new Int8Array(w * h); running = false; lastSeam = null; go.textContent = 'Shrink'; ui.say(`${w} pixels wide`); v.draw(); };
      // px and mark are kept packed: row length is always the current width
      const seam = () => {
        const L = new Float32Array(w * h); for (let i = 0, j = 0; i < w * h; i++, j += 4) L[i] = px[j] * .299 + px[j + 1] * .587 + px[j + 2] * .114;
        const M = new Float32Array(w * h); for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const i = y * w + x, e = Math.abs(L[x ? i - 1 : i] - L[x < w - 1 ? i + 1 : i]) + Math.abs(L[y ? i - w : i] - L[y < h - 1 ? i + w : i]) + mark[i] * 4000; M[i] = e + (y ? Math.min(M[i - w], x ? M[i - w - 1] : 1e9, x < w - 1 ? M[i - w + 1] : 1e9) : 0); }
        const s = new Int32Array(h); let b = (h - 1) * w; for (let x = 1; x < w; x++) if (M[(h - 1) * w + x] < M[b]) b = (h - 1) * w + x; s[h - 1] = b - (h - 1) * w;
        for (let y = h - 2; y >= 0; y--) { let x = s[y + 1], q = x; if (x && M[y * w + x - 1] < M[y * w + q]) q = x - 1; if (x < w - 1 && M[y * w + x + 1] < M[y * w + q]) q = x + 1; s[y] = q; } return s;
      };
      const cut = s => { const n = new Uint8ClampedArray((w - 1) * h * 4), m = new Int8Array((w - 1) * h); for (let y = 0; y < h; y++) { const a = y * w, b = y * (w - 1), x = s[y]; n.set(px.subarray(a * 4, (a + x) * 4), b * 4); n.set(px.subarray((a + x + 1) * 4, (a + w) * 4), (b + x) * 4); m.set(mark.subarray(a, a + x), b); m.set(mark.subarray(a + x + 1, a + w), b + x); } px = n; mark = m; w--; };
      const v = ui.flat((g, W, H) => {
        g.fillStyle = '#3a1d55'; g.fillRect(0, 0, W, H); if (!px) return; const k = Math.min((W - 24) / W0, (H - 24) / h), x0 = (W - w * k) / 2, y0 = (H - h * k) / 2; view = { k, x0, y0 };
        const im = new ImageData(new Uint8ClampedArray(px), w, h), d = im.data; for (let i = 0; i < mark.length; i++) if (mark[i]) { d[i * 4] = d[i * 4] * .4 + (mark[i] < 0 ? 150 : 10); d[i * 4 + 1] = d[i * 4 + 1] * .4 + (mark[i] < 0 ? 10 : 140); d[i * 4 + 2] *= .4; } if (lastSeam) lastSeam.forEach((x, y) => { for (const q of [x - 1, x]) if (q >= 0 && q < w) { const i = (y * w + q) * 4; d[i] = 255; d[i + 1] = 30; d[i + 2] = 140; } });
        const [c, q] = buffer(w, h); q.putImageData(im, 0, 0); g.strokeStyle = '#ffffff55'; g.setLineDash([6, 6]); g.strokeRect((W - W0 * k) / 2, y0, W0 * k, h * k); g.setLineDash([]); g.drawImage(c, x0, y0, w * k, h * k);
      });
      const paint = p => { const x = (p.x - view.x0) / view.k, y = (p.y - view.y0) / view.k, R = 13; for (let b = Math.max(0, Math.floor(y - R)); b < Math.min(h, y + R); b++) for (let a = Math.max(0, Math.floor(x - R)); a < Math.min(w, x + R); a++) if ((a - x) ** 2 + (b - y) ** 2 < R * R) mark[b * w + a] = brush === 'erase' ? -1 : brush === 'keep' ? 1 : 0; v.draw(); };
      ui.pointer(v.c, { down(p) { if (running) return false; paint(p); }, move: paint, up() { if (mark.includes(-1)) ui.say('Red goes first. Press Shrink.'); } });
      const go = ui.button('Shrink', () => { running = !running; go.textContent = running ? 'Stop' : 'Shrink'; if (running) { target = Math.max(20, Math.round(W0 * .62)); if (w <= target) target = 20; } else { lastSeam = null; v.draw(); } }, 'go');
      ui.button('Put it back', reset); ui.choice('Brush', { erase: 'Red: remove this', keep: 'Green: keep this', none: 'Rubber' }, brush, b => brush = b);
      ui.photo('Use your photo', load); load(beach(560, 330));
      ui.loop(() => { if (!running) return; if (w <= target) { running = false; lastSeam = null; go.textContent = 'Shrink'; ui.say(`${W0 - w} paths removed. It was ${W0} pixels wide and now it is ${w}.`); return v.draw(); } for (let i = 0; i < 2 && w > target; i++) { if (lastSeam) cut(lastSeam); lastSeam = seam(); } ui.say(`${w} pixels wide`); v.draw(); });
    }
  });

  // ---------------------------------------------------------------- quilting
  const samples = {
    pebbles(g, n, r) { g.fillStyle = '#3c352e'; g.fillRect(0, 0, n, n); for (let i = 0; i < 420; i++) { const x = r() * n, y = r() * n, s = 4 + r() * 6; g.save(); g.translate(x, y); g.rotate(r() * 3); g.fillStyle = '#0005'; g.beginPath(); g.ellipse(1, 2, s * 1.25, s, 0, 0, 7); g.fill(); g.fillStyle = `hsl(${[22, 34, 205, 12][i % 4]} ${12 + r() * 30}% ${38 + r() * 40}%)`; g.beginPath(); g.ellipse(0, 0, s * 1.2, s * .9, 0, 0, 7); g.fill(); g.fillStyle = '#fff4'; g.beginPath(); g.ellipse(-s * .3, -s * .3, s * .4, s * .25, 0, 0, 7); g.fill(); g.restore(); } },
    flowers(g, n, r) { g.fillStyle = '#2f7d32'; g.fillRect(0, 0, n, n); for (let i = 0; i < 900; i++) { g.strokeStyle = `hsl(${90 + r() * 40} 55% ${22 + r() * 30}%)`; g.lineWidth = 1.4; const x = r() * n, y = r() * n; g.beginPath(); g.moveTo(x, y); g.lineTo(x + r() * 6 - 3, y - 4 - r() * 6); g.stroke(); } for (let i = 0; i < 46; i++) { const x = r() * n, y = r() * n, s = 2.4 + r() * 1.6, c = ['#fff', '#ff7ac1', '#ffd63d', '#b98cff'][i % 4]; g.fillStyle = c; for (let k = 0; k < 5; k++) { g.beginPath(); g.arc(x + Math.cos(k * 1.257) * s, y + Math.sin(k * 1.257) * s, s * .75, 0, 7); g.fill(); } g.fillStyle = '#e88b00'; g.beginPath(); g.arc(x, y, s * .6, 0, 7); g.fill(); } },
    berries(g, n, r) { g.fillStyle = '#1b1030'; g.fillRect(0, 0, n, n); for (let i = 0; i < 330; i++) { const x = r() * n, y = r() * n, s = 5 + r() * 4, h = [345, 235, 285][i % 3]; g.fillStyle = '#0006'; g.beginPath(); g.arc(x + 1, y + 2, s, 0, 7); g.fill(); g.fillStyle = `hsl(${h} 65% ${34 + r() * 16}%)`; g.beginPath(); g.arc(x, y, s, 0, 7); g.fill(); g.fillStyle = '#fff8'; g.beginPath(); g.arc(x - s * .3, y - s * .35, s * .22, 0, 7); g.fill(); } },
    bricks(g, n, r) { g.fillStyle = '#c9bfae'; g.fillRect(0, 0, n, n); for (let y = 0; y < n / 12; y++) for (let x = -1; x < n / 28 + 1; x++) { const a = x * 28 + (y % 2) * 14; g.fillStyle = `hsl(${8 + r() * 12} ${45 + r() * 15}% ${36 + r() * 16}%)`; g.fillRect(a + 1, y * 12 + 1, 26, 10); for (let k = 0; k < 14; k++) { g.fillStyle = r() < .5 ? '#0002' : '#fff2'; g.fillRect(a + 2 + r() * 23, y * 12 + 2 + r() * 8, 1.5, 1.5); } } }
  };
  demos.push({
    id: 'grow', name: 'Grow a texture', title: 'A small patch becomes a big one', shot: 'grow', cap: 'image quilting in C++, 2010.',
    hint: 'Watch the small patch on the left grow into the big one.',
    how: 'The program copies little squares from the sample. Each new square has to match its neighbors where they overlap, and it is cut along the line where the difference is smallest, so the joins are hard to see.',
    now: 'This one still worked. The old code also tried to paint a photo with a texture, but a sum was missing its "+", so it used only the last dot of every square.',
    start(ui) {
      const N = 112; let S, out, OW = 420, OH = 260, B = 30, O = 6, pos = 0, spots = [], cols = 0, rows = 0, lines = true, sc = null, oc, og, r = random(3);
      const load = c => { sc = c; S = c.getContext('2d').getImageData(0, 0, N, N).data; begin(); };
      const make = n => { const [c, g] = buffer(N, N); samples[n](g, N, random(Math.floor(r() * 1e9))); load(c); };
      const begin = () => { const st = B - O; cols = Math.ceil((v.w > 620 ? 430 : 300) / st); rows = Math.ceil(290 / st); OW = cols * st + O; OH = rows * st + O; out = new Uint8ClampedArray(OW * OH * 4); [oc, og] = buffer(OW, OH); pos = 0; spots = []; v.draw(); };
      const at = (x, y) => (y * OW + x) * 4;
      const block = i => {
        const st = B - O, bx = (i % cols) * st, by = Math.floor(i / cols) * st, lim = N - B, c = []; let best = 1e18;
        for (let y = 0; y <= lim; y += 2) for (let x = 0; x <= lim; x += 2) { let e = 0; const cmp = (a, b) => { const p = at(bx + a, by + b), q = ((y + b) * N + x + a) * 4, d0 = out[p] - S[q], d1 = out[p + 1] - S[q + 1], d2 = out[p + 2] - S[q + 2]; e += d0 * d0 + d1 * d1 + d2 * d2; }; if (bx) for (let b = 0; b < B; b += 2) for (let a = 0; a < O; a++) cmp(a, b); if (by) for (let b = 0; b < O; b++) for (let a = bx ? O : 0; a < B; a += 2) cmp(a, b); if (e < best) best = e; c.push([e, x, y]); }
        const ok = c.filter(q => q[0] <= best * 1.1 + 1), [, sx, sy] = ok[Math.floor(r() * ok.length)];
        const diff = (a, b) => { const p = at(bx + a, by + b), q = ((sy + b) * N + sx + a) * 4; return (out[p] - S[q]) ** 2 + (out[p + 1] - S[q + 1]) ** 2 + (out[p + 2] - S[q + 2]) ** 2; };
        const path = f => { const M = []; for (let b = 0; b < B; b++) { M.push([]); for (let a = 0; a < O; a++) M[b][a] = f(a, b) + (b ? Math.min(M[b - 1][a], M[b - 1][a - 1] ?? 1e18, M[b - 1][a + 1] ?? 1e18) : 0); } const cut = Array(B); let a = M[B - 1].indexOf(Math.min(...M[B - 1])); for (let b = B - 1; b >= 0; b--) { cut[b] = a; if (b) { let n = a; for (const q of [a - 1, a + 1]) if (q >= 0 && q < O && M[b - 1][q] < M[b - 1][n]) n = q; a = n; } } return cut; };
        const L = bx ? path(diff) : null, T = by ? path((a, b) => diff(b, a)) : null; for (let b = 0; b < B; b++) for (let a = 0; a < B; a++) { if (L && a < L[b] || T && b < T[a]) continue; const p = at(bx + a, by + b), q = ((sy + b) * N + sx + a) * 4; out[p] = S[q]; out[p + 1] = S[q + 1]; out[p + 2] = S[q + 2]; out[p + 3] = 255; }
        return { bx, by, sx, sy };
      };
      const v = ui.flat((g, W, H) => {
        g.fillStyle = '#12353a'; g.fillRect(0, 0, W, H); if (!oc) return; const small = Math.min(W * .24, (H - 32), 190), k = Math.min((W - small - 52) / OW, (H - 32) / OH), x1 = small + 34 + (W - small - 52 - OW * k) / 2, y1 = (H - OH * k) / 2, sy = (H - small) / 2;
        g.imageSmoothingEnabled = true; g.drawImage(sc, 16, sy, small, small); g.strokeStyle = '#fff'; g.lineWidth = 2; g.strokeRect(16, sy, small, small); og.putImageData(new ImageData(new Uint8ClampedArray(out), OW, OH), 0, 0); g.fillStyle = '#0a2023'; g.fillRect(x1, y1, OW * k, OH * k); g.drawImage(oc, x1, y1, OW * k, OH * k);
        const s = spots.at(-1); if (s && pos < cols * rows && lines) { const q = small / N; g.strokeStyle = '#ff5fb7'; g.lineWidth = 3; g.strokeRect(16 + s.sx * q, sy + s.sy * q, B * q, B * q); g.strokeRect(x1 + s.bx * k, y1 + s.by * k, B * k, B * k); g.beginPath(); g.moveTo(16 + (s.sx + B / 2) * q, sy + (s.sy + B / 2) * q); g.lineTo(x1 + (s.bx + B / 2) * k, y1 + (s.by + B / 2) * k); g.stroke(); }
      });
      ui.button('Grow again', begin, 'go'); ui.choice('Sample', { pebbles: 'Pebbles', flowers: 'Flowers', berries: 'Berries', bricks: 'Bricks' }, 'pebbles', make); ui.slider('Square size', 16, 48, B, 2, x => { B = x; O = Math.max(3, Math.round(x / 5)); begin(); });
      ui.photo('Use your photo', img => { const s = Math.min(img.width, img.height), [c, g] = buffer(N, N); g.drawImage(img, (img.width - s) / 2, (img.height - s) / 2, s, s, 0, 0, N, N); load(c); });
      make('pebbles'); ui.loop(() => { if (pos >= cols * rows) return; const t = performance.now(); do spots.push(block(pos++)); while (performance.now() - t < 5 && pos < cols * rows); ui.say(pos < cols * rows ? `Square ${pos} of ${cols * rows}` : `Done: ${cols * rows} squares, all copied from the small patch.`); v.draw(); });
    }
  });
}
