// Shared helpers. A demo is {id, name, title, hint, how, now, shot, cap, start(ui)}.
const demos = [];
const $ = id => document.getElementById(id);
const clamp = (x, a, b) => Math.max(a, Math.min(b, x));
const lerp = (a, b, t) => a + (b - a) * t;
const calm = matchMedia('(prefers-reduced-motion:reduce)').matches;

function random(seed) {            // small repeatable random generator
  let a = seed >>> 0;
  return () => { a = (a + 0x6D2B79F5) >>> 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
}

// Everything a demo creates through `ui` is cleaned up when another demo opens.
function makeUI() {
  const stage = $('stage'), bar = $('bar'), off = [];
  let alive = true;
  const ui = {
    stage, get alive() { return alive; },
    say: t => { if (alive) $('say').textContent = t; },
    onStop: f => off.push(f),
    stop() { alive = false; off.forEach(f => f()); stage.replaceChildren(); bar.replaceChildren(); $('say').textContent = ''; },
    on(el, type, f, opt) { el.addEventListener(type, f, opt); off.push(() => el.removeEventListener(type, f, opt)); },
    loop(f) { let last = performance.now(); const tick = t => { if (!alive) return; const dt = Math.min(.05, (t - last) / 1000); last = t; f(dt, t / 1000); requestAnimationFrame(tick); }; requestAnimationFrame(tick); },
    canvas() { const c = document.createElement('canvas'); stage.prepend(c); return c; },
    size(f) { const ro = new ResizeObserver(() => { if (alive && stage.clientWidth) f(stage.clientWidth, stage.clientHeight); }); ro.observe(stage); off.push(() => ro.disconnect()); f(stage.clientWidth, stage.clientHeight); },
    // 2D canvas that keeps CSS pixels as its unit
    flat(draw) {
      const c = ui.canvas(), g = c.getContext('2d'), v = { c, g, w: 0, h: 0, draw: () => { if (alive) draw(g, v.w, v.h); } };
      ui.size((w, h) => { const d = Math.min(2, devicePixelRatio || 1); v.w = w; v.h = h; c.width = w * d; c.height = h * d; g.setTransform(d, 0, 0, d, 0, 0); if (v.ready) v.draw(); });
      v.ready = true; return v;
    },
    pointer(el, h) {               // h.down may return false to ignore the press
      const at = e => { const r = el.getBoundingClientRect(); return { x: e.clientX - r.left, y: e.clientY - r.top, e }; };
      let id = null;
      ui.on(el, 'pointerdown', e => { if (id !== null) return; const p = at(e); if (h.down(p) === false) return; id = e.pointerId; try { el.setPointerCapture(id); } catch {} });
      ui.on(el, 'pointermove', e => { if (e.pointerId === id) h.move && h.move(at(e)); else if (id === null && h.hover) h.hover(at(e)); });
      const up = e => { if (e.pointerId === id) { id = null; h.up && h.up(at(e)); } };
      ui.on(el, 'pointerup', up); ui.on(el, 'pointercancel', up);
    },
    button(text, f, cls) { const b = document.createElement('button'); b.type = 'button'; b.textContent = text; if (cls) b.className = cls; b.onclick = () => f(b); bar.append(b); return b; },
    toggle(text, on, f) { const b = ui.button(text, () => { on = !on; b.setAttribute('aria-pressed', on); f(on); }); b.setAttribute('aria-pressed', on); return b; },
    slider(text, min, max, value, step, f) {
      const l = document.createElement('label'), i = document.createElement('input'); l.className = 'f'; l.append(text, i);
      Object.assign(i, { type: 'range', min, max, step, id: 's-' + text.toLowerCase().replace(/\W+/g, '-') }); i.value = value; i.oninput = () => f(+i.value); bar.append(l); return i;
    },
    choice(text, options, value, f) {
      const l = document.createElement('label'), s = document.createElement('select'); l.className = 'f'; s.id = 'c-' + text.toLowerCase().replace(/\W+/g, '-');
      for (const [k, t] of Object.entries(options)) s.add(new Option(t, k)); s.value = value; s.onchange = () => f(s.value); l.append(text, s); bar.append(l); return s;
    },
    photo(text, f) {               // the picture stays in the browser
      const l = document.createElement('label'), i = document.createElement('input'); l.className = 'file'; Object.assign(i, { type: 'file', accept: 'image/*', id: 'photo' }); l.append(text, i); bar.append(l);
      i.onchange = async () => { const file = i.files[0]; if (!file) return; try { f(await createImageBitmap(file)); } catch { ui.say('That file could not be opened as a picture.'); } i.value = ''; };
    }
  };
  return ui;
}

let threeLoading;
function loadThree() {
  return threeLoading ||= new Promise((ok, no) => {
    const s = document.createElement('script'); s.src = 'https://cdn.jsdelivr.net/npm/three@0.158.0/build/three.min.js';
    s.onload = () => ok(self.THREE); s.onerror = () => { threeLoading = null; no(new Error('three')); }; document.head.append(s);
  });
}
