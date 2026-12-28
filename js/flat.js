// Pixels, neuron and sound: the 2D demos.
{
  // ---------------------------------------------------------------- lines and circles, pixel by pixel
  const line = {
    bresenham(x0, y0, x1, y1) {
      const p = [], dx = Math.abs(x1 - x0), dy = -Math.abs(y1 - y0), sx = Math.sign(x1 - x0), sy = Math.sign(y1 - y0); let e = dx + dy;
      for (;;) { p.push([x0, y0]); if (x0 === x1 && y0 === y1) return p; const e2 = 2 * e; if (e2 >= dy) { e += dy; x0 += sx; } if (e2 <= dx) { e += dx; y0 += sy; } }
    },
    dda(x0, y0, x1, y1) {
      const n = Math.max(Math.abs(x1 - x0), Math.abs(y1 - y0)), p = [];
      for (let i = 0; i <= n; i++) p.push([Math.round(x0 + (n ? (x1 - x0) * i / n : 0)), Math.round(y0 + (n ? (y1 - y0) * i / n : 0))]); return p;
    },
    circle(cx, cy, x1, y1) {
      const r = Math.round(Math.hypot(x1 - cx, y1 - cy)), s = new Map; let x = 0, y = r, d = 1 - r;
      while (x <= y) { for (const [a, b] of [[x, y], [y, x], [y, -x], [x, -y], [-x, -y], [-y, -x], [-y, x], [-x, y]]) s.set(a + ',' + b, [cx + a, cy + b]); x++; d < 0 ? d += 2 * x + 1 : (y--, d += 2 * (x - y) + 1); }
      return [...s.values()];
    },
    free: (x0, y0, x1, y1) => line.bresenham(x0, y0, x1, y1)
  };
  demos.push({
    id: 'pixels', name: 'Pixel painter', title: 'A screen can only draw squares', shot: 'pixels', cap: 'lines and circles drawn with Bresenham, 2010.',
    hint: 'Drag to draw. Look closely at which squares light up.',
    how: 'A line has no gaps, but a screen is a grid. Bresenham\'s method decides, with whole numbers only, which square is closest to the line at every step. For circles it works out one eighth and mirrors the rest.',
    now: 'In 2010 the menu option called "Bresenham" always drew with the other method, DDA. It was a copy-paste slip, and the two look so alike that nobody noticed.',
    start(ui) {
      const W = 48, colors = ['#ff4fa8', '#ffd21f', '#4be37a', '#4ac7ff', '#ffffff', '#ff7a2f']; let H = 28, tool = 'bresenham', color = colors[0], a = null, b = null, shapes = [
        [colors[1], line.circle(24, 13, 32, 13)], [colors[3], line.bresenham(3, 24, 45, 20)], [colors[0], line.bresenham(20, 10, 20, 11)], [colors[0], line.bresenham(28, 10, 28, 11)], [colors[0], line.bresenham(20, 16, 24, 18)], [colors[0], line.bresenham(24, 18, 28, 16)]];
      const v = ui.flat((g, w, h) => {
        const s = w / W; H = Math.ceil(h / s); g.fillStyle = '#10212b'; g.fillRect(0, 0, w, h);
        const put = ([c, p]) => { g.fillStyle = c; for (const [x, y] of p) g.fillRect(x * s + .5, y * s + .5, s - 1, s - 1); };
        shapes.forEach(put); g.strokeStyle = '#ffffff14'; g.lineWidth = 1; g.beginPath(); for (let x = 0; x <= W; x++) { g.moveTo(x * s, 0); g.lineTo(x * s, h); } for (let y = 0; y <= H; y++) { g.moveTo(0, y * s); g.lineTo(w, y * s); } g.stroke();
        if (a && b && tool !== 'free') { put([color, line[tool](...a, ...b)]); g.strokeStyle = '#fff'; g.lineWidth = 2; g.beginPath(); const c = q => [(q[0] + .5) * s, (q[1] + .5) * s]; if (tool === 'circle') g.arc(...c(a), Math.round(Math.hypot(b[0] - a[0], b[1] - a[1])) * s, 0, 7); else { g.moveTo(...c(a)); g.lineTo(...c(b)); } g.stroke(); }
      });
      const cell = p => [clamp(Math.floor(p.x / v.w * W), 0, W - 1), Math.max(0, Math.floor(p.y / v.w * W))];
      ui.pointer(v.c, {
        down(p) { a = b = cell(p); if (tool === 'free') shapes.push([color, [a]]); v.draw(); },
        move(p) { const c = cell(p); if (tool === 'free') { shapes.at(-1)[1].push(...line.free(...b, ...c)); } b = c; v.draw(); if (tool !== 'free') ui.say(`${line[tool](...a, ...b).length} squares`); },
        up() { if (tool !== 'free') shapes.push([color, line[tool](...a, ...b)]); a = b = null; v.draw(); }
      });
      ui.choice('Draw', { bresenham: 'Line (Bresenham)', dda: 'Line (DDA)', circle: 'Circle', free: 'Freehand' }, tool, t => tool = t);
      ui.choice('Color', { 0: 'Pink', 1: 'Yellow', 2: 'Green', 3: 'Blue', 4: 'White', 5: 'Orange' }, 0, i => color = colors[i]);
      ui.button('Undo', () => { shapes.pop(); v.draw(); }); ui.button('Clear', () => { shapes = []; v.draw(); });
      v.draw();
    }
  });

  // ---------------------------------------------------------------- one neuron
  demos.push({
    id: 'neuron', name: 'Teach a neuron', title: 'One neuron learns to draw a line', shot: 'neuron', cap: 'the linear neuron and the perceptron in Octave, 2011.',
    hint: 'Tap to add dots. The neuron tries to keep the two colors apart.',
    how: 'The neuron starts with a random line. Each time a dot is on the wrong side, it turns the line a little towards it. When every dot is right, it stops changing.',
    now: 'Today\'s neural networks are millions of these together. One alone can only draw a straight line, so if you mix the colors it never finishes.',
    start(ui) {
      let kind = 1, pts = [], w = [.3, -1, .1], errors = 0, rounds = 0, k = 0, waiting = true; const r = random(5);
      const seed = () => { pts = []; for (let i = 0; i < 9; i++) { pts.push({ x: -.75 + r() * .6, y: -.6 + r() * .8, t: 1 }); pts.push({ x: .15 + r() * .6, y: -.2 + r() * .8, t: -1 }); } };
      const shake = () => { w = [r() * 2 - 1, r() * 2 - 1, r() - .5]; rounds = 0; k = 0; };
      const out = (x, y) => w[0] * x + w[1] * y + w[2];
      const v = ui.flat((g, W, H) => {
        const s = Math.min(W, H * 1.5) / 2, X = x => W / 2 + x * s, Y = y => H / 2 - y * s, c = 24;
        for (let y = 0; y < H; y += c) for (let x = 0; x < W; x += c) { g.fillStyle = out((x + c / 2 - W / 2) / s, (H / 2 - y - c / 2) / s) > 0 ? '#8d1d5d' : '#0e5f86'; g.fillRect(x, y, c, c); }
        const n = Math.hypot(w[0], w[1]) || 1, d = -w[2] / n, a = w[0] / n, b = w[1] / n; g.strokeStyle = '#fff'; g.lineWidth = 4; g.beginPath(); g.moveTo(X(a * d - b * 9), Y(b * d + a * 9)); g.lineTo(X(a * d + b * 9), Y(b * d - a * 9)); g.stroke();
        for (const p of pts) { const ok = out(p.x, p.y) * p.t > 0; g.beginPath(); g.arc(X(p.x), Y(p.y), 11, 0, 7); g.fillStyle = p.t > 0 ? '#ff8fcb' : '#7fdcff'; g.fill(); g.lineWidth = ok ? 2 : 5; g.strokeStyle = ok ? '#0008' : '#ffe14a'; g.stroke(); }
      });
      ui.pointer(v.c, { down(p) { const s = Math.min(v.w, v.h * 1.5) / 2; pts.push({ x: (p.x - v.w / 2) / s, y: (v.h / 2 - p.y) / s, t: kind }); rounds = 0; } });
      ui.choice('Add', { 1: 'Pink dots', '-1': 'Blue dots' }, 1, t => kind = +t);
      ui.button('Start again', shake, 'go'); ui.button('Undo dot', () => pts.pop()); ui.button('Clear dots', () => { pts = []; rounds = 0; }); ui.button('Example', () => { seed(); shake(); });
      seed(); let t = 0;
      ui.loop(dt => {
        t += dt; if (t > .05 && pts.length) { t = 0; for (let i = 0; i < pts.length; i++) { const p = pts[k = (k + 1) % pts.length]; if (!k) rounds++; if (out(p.x, p.y) * p.t <= 0) { w[0] += .12 * p.t * p.x; w[1] += .12 * p.t * p.y; w[2] += .12 * p.t * .5; break; } } }
        errors = pts.filter(p => out(p.x, p.y) * p.t <= 0).length;
        ui.say(!pts.length ? 'Add some dots of both colors.' : errors ? `${errors} ${errors === 1 ? 'dot is' : 'dots are'} on the wrong side${rounds > 400 ? '. This one may be impossible with a straight line' : ''}` : 'Learned. Every dot is on its side.'); v.draw();
      });
    }
  });

  // ---------------------------------------------------------------- sounds from sine waves
  demos.push({
    id: 'sound', name: 'Build a sound', title: 'Any note is a pile of simple waves', shot: 'sound', cap: 'taking sounds apart and rebuilding them in Octave, 2010.',
    hint: 'Drag the bars, then press the keys below or A to K on a keyboard.',
    how: 'The first bar is the note you hear. The others are higher waves that ring with it. The same note on a flute and on a violin has the same first bar, but a different mix of the rest.',
    now: 'The course project went the other way: it took a recording, found its waves with a Fourier transform, and rebuilt the sound from them.',
    start(ui) {
      const N = 14, presets = { flute: [1, .35, .12, .05, .02], clarinet: [1, .04, .75, .05, .5, .04, .32, .04, .2, .03, .1], violin: [1, .72, .6, .52, .42, .36, .28, .26, .2, .16, .13, .1, .08, .06], organ: [1, .8, 0, .7, 0, 0, 0, .6, 0, 0, 0, 0, 0, .1], pure: [1] };
      let a, ctx = null, master, playing = new Map, phase = 0; const load = n => { a = Array.from({ length: N }, (_, i) => presets[n][i] || 0); }; load('violin');
      const keys = [['C', 261.63], ['D', 293.66], ['E', 329.63], ['F', 349.23], ['G', 392], ['A', 440], ['B', 493.88], ['C', 523.25]];
      let zone = { top: 0, bars: 0, keys: 0 };
      const v = ui.flat((g, W, H) => {
        const K = Math.min(130, H * .28), B = H * .48, top = 14; zone = { top, bars: top + B - 20, keys: H - K }; g.fillStyle = '#1c0f2e'; g.fillRect(0, 0, W, H);
        const bw = W / N; for (let i = 0; i < N; i++) { const h = a[i] * (B - 30); g.fillStyle = '#ffffff12'; g.fillRect(i * bw + 4, top, bw - 8, B - 20); g.fillStyle = `hsl(${320 - i * 13} 85% 62%)`; g.fillRect(i * bw + 4, top + B - 20 - h, bw - 8, h + 2); g.fillStyle = '#fff'; g.font = '700 13px Nunito,sans-serif'; g.textAlign = 'center'; g.fillText(i + 1, i * bw + bw / 2, top + B - 2); }
        const y0 = (zone.bars + 26 + zone.keys) / 2, amp = Math.max(10, (zone.keys - zone.bars - 40) / 2), sum = Math.max(1, a.reduce((x, y) => x + y, 0) * .7); g.strokeStyle = '#7ff0c5'; g.lineWidth = 3; g.beginPath();
        for (let x = 0; x <= W; x += 2) { let y = 0; for (let i = 0; i < N; i++) if (a[i]) y += a[i] * Math.sin((i + 1) * (x / W * 4 * Math.PI * 2 + phase)); g.lineTo(x, y0 - y / sum * amp); } g.stroke();
        const kw = W / 8; keys.forEach(([n], i) => { g.fillStyle = playing.has(i) ? '#ff8fcb' : '#fff'; g.beginPath(); g.roundRect(i * kw + 2, zone.keys, kw - 4, K + 12, 10); g.fill(); g.fillStyle = '#231405'; g.font = '800 18px Nunito,sans-serif'; g.fillText(n, i * kw + kw / 2, H - 16); });
      });
      const wave = () => ctx.createPeriodicWave(new Float32Array(N + 1), new Float32Array([0, ...a]));
      const on = i => { if (playing.has(i)) return; try { ctx ||= new (self.AudioContext || self.webkitAudioContext)(); } catch { return ui.say('This browser cannot play sound here.'); } if (!master) { master = ctx.createGain(); master.gain.value = .22; master.connect(ctx.destination); } ctx.resume(); const o = ctx.createOscillator(), g = ctx.createGain(); if (a.some(x => x)) o.setPeriodicWave(wave()); o.frequency.value = keys[i][1]; g.gain.setValueAtTime(0, ctx.currentTime); g.gain.linearRampToValueAtTime(a.some(x => x) ? 1 : 0, ctx.currentTime + .03); o.connect(g).connect(master); o.start(); playing.set(i, { o, g }); };
      const offKey = i => { const n = playing.get(i); if (!n) return; playing.delete(i); n.g.gain.cancelScheduledValues(ctx.currentTime); n.g.gain.setTargetAtTime(0, ctx.currentTime, .06); n.o.stop(ctx.currentTime + .5); };
      let mode = null; const bar = p => { const i = clamp(Math.floor(p.x / v.w * N), 0, N - 1); a[i] = clamp((zone.bars - p.y) / (zone.bars - zone.top - 10), 0, 1); if (a[i] < .04) a[i] = 0; if (ctx) for (const n of playing.values()) if (a.some(x => x)) n.o.setPeriodicWave(wave()); }, key = p => clamp(Math.floor(p.x / v.w * 8), 0, 7);
      ui.pointer(v.c, { down(p) { if (p.y > zone.keys) { mode = key(p); on(mode); } else { mode = 'bar'; bar(p); } }, move(p) { if (mode === 'bar') bar(p); else if (key(p) !== mode) { offKey(mode); mode = key(p); on(mode); } }, up() { if (mode !== 'bar') offKey(mode); mode = null; } });
      const map = 'asdfghjk'; ui.on(document, 'keydown', e => { const i = map.indexOf(e.key.toLowerCase()); if (i >= 0 && !e.repeat && !e.metaKey && !e.ctrlKey && !/SELECT|INPUT/.test(e.target.tagName)) on(i); }); ui.on(document, 'keyup', e => { const i = map.indexOf(e.key.toLowerCase()); if (i >= 0) offKey(i); });
      ui.on(window, 'blur', () => [...playing.keys()].forEach(offKey));
      ui.choice('Sounds like', { violin: 'Violin', flute: 'Flute', clarinet: 'Clarinet', organ: 'Organ', pure: 'One pure wave' }, 'violin', load);
      ui.button('Play a tune', async b => { b.disabled = true; for (const [i, d] of [[0, 1], [0, 1], [4, 1], [4, 1], [5, 1], [5, 1], [4, 2], [3, 1], [3, 1], [2, 1], [2, 1], [1, 1], [1, 1], [0, 2]]) { if (!ui.alive) return; on(i); await new Promise(r => setTimeout(r, 330 * d)); if (ctx) offKey(i); await new Promise(r => setTimeout(r, 50)); } b.disabled = false; }, 'go');
      ui.onStop(() => { [...playing.keys()].forEach(offKey); setTimeout(() => ctx?.close(), 600); });
      ui.loop(dt => { if (playing.size && !calm) phase += dt * 4; v.draw(); });
    }
  });
}
