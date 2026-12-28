// Pixel art: the sprites, the world in the header, and the ground behind the page.
const ink = { k: '#1a1020', b: '#6b3a16', B: '#b06a2c', s: '#f4c08c', t: '#18a8a0', T: '#0c6870', r: '#e04048', R: '#981c34', w: '#ffffff', y: '#ffd030', Y: '#d08010', g: '#48b848', G: '#1c7038', p: '#ff90c0', P: '#e02878', D: '#901050', c: '#90e0ff', C: '#2890e0', E: '#104890', n: '#f0d890', N: '#d8b060', h: '#d8e8f0', m: '#fff0b0' };
const art = {
  hero: ['...bbbbb....', '..bBBBBBb...', '.bbbbbbbbbb.', '...bsskss...', '...ssssss...', '...tttttt...', '..Ttyyyyy...', '..yyyyyyys..', '..syyyyyys..', '...yyyyyy...', '...GGGGGG...', '...GG..GG...', '...GG..GG...', '...bb..bbb..'],
  walk: ['...bbbbb....', '..bBBBBBb...', '.bbbbbbbbbb.', '...bsskss...', '...ssssss...', '...tttttt...', '.TTtyyyyy...', '..yyyyyys...', '..yyyyysy...', '...yyyyyy...', '...GGGGGG...', '..GGG..GGG..', '..GG....GG..', '.bb.....bbb.'],
  crab: ['rr..........rr', 'r.r.ww..ww.r.r', 'rrr.wk..wk.rrr', '.rr.r....r.rr.', '..rrrrrrrrrr..', '.rrpprrrrrrrr.', '.rrprrrrrrrrr.', '.rrrrkkkkrrrr.', '..RRRRRRRRRR..', '.R.R.R..R.R.R.', 'R..R.R..R.R..R'],
  crab2: ['rr..........rr', 'r.r.ww..ww.r.r', 'rrr.wk..wk.rrr', '.rr.r....r.rr.', '..rrrrrrrrrr..', '.rrpprrrrrrrr.', '.rrprrrrrrrrr.', '.rrrrkkkkrrrr.', '..RRRRRRRRRR..', '..R.R.RR.R.R..', '.R.R.R..R.R.R.'],
  palm: ['................', '....GGG..GGG....', '..GGgggGGgggGG..', '.GggggggggggggG.', '.GgGGggggggGGgG.', '.GG..GgBBgG..GG.', '.G...GGBBGG...G.', '......GbBG......', '.......bB.......', '.......bB.......', '......bB........', '......bB........', '......bB........', '.....bbBB.......', '....NNNNNNN.....', '................'],
  chest: ['..bbbbbbbbbb..', '.bBBBBBBBBBBb.', 'bBBBBBBBBBBBBb', 'bBBBBByyBBBBBb', 'bbbbbbyybbbbbb', 'bBBBBByyBBBBBb', 'bBBBBBYYBBBBBb', 'bBBBBBBBBBBBBb', 'bBBBBBBBBBBBBb', 'bbbbbbbbbbbbbb'],
  open: ['.bbbbbbbbbbbb.', 'bBBBBBBBBBBBBb', 'bbbbbbbbbbbbbb', 'byywyyPyywyyyb', 'yyyyPyyyCyyyyy', 'bBBBBByyBBBBBb', 'bBBBBBYYBBBBBb', 'bBBBBBBBBBBBBb', 'bBBBBBBBBBBBBb', 'bbbbbbbbbbbbbb'],
  key: ['.kkkkk........', 'kyyyyykkkkkkkk', 'kykkkyyyyyyyyk', 'kykkkyyYYYyYyk', 'kyyyyykkkkykyk', '.kYYYk...kk.kk', '..kkk.........'],
  gem: ['..pppp..', '.pwwppP.', 'pwwpppPP', 'pwppppPP', 'ppppPPPP', '.pPPPPD.', '..PPDD..', '...DD...'],
  drop: ['..cccc..', '.cwwccC.', 'cwwcccCC', 'cwccccCC', 'ccccCCCC', '.cCCCCE.', '..CCEE..', '...EE...'],
  cloud: ['.......wwww.........', '.....wwwwwwww..www..', '..wwwwwwwwwwwwwwwww.', '.wwwwwwwwwwwwwwwwwww', 'wwwwwwwwwwwwwwwwwwww', '.hhhhhhhhhhhhhhhhhh.'],
  moon: ['.....mmmm...', '...mmmmm....', '..mmmm......', '.mmmm.......', '.mmmm.......', 'mmmm........', 'mmmm........', 'mmmmm.......', '.mmmm......m', '.mmmmmm..mmm', '..mmmmmmmmm.', '...mmmmmmm..', '.....mmm....'],
  bush: ['.....ggg...ggg......', '...gggggggggggggg...', '.gggggGggggggGgggg..', 'ggggGggggGgggggggGgg', 'GGGGGGGGGGGGGGGGGGGG']
};
const FONT = '"Press Start 2P",monospace';
const spriteCache = {};
function sprite(g, name, x, y, flip) {
  const a = art[name], id = name + (flip ? '<' : ''), w = a[0].length;
  const c = spriteCache[id] ||= (() => { const c = document.createElement('canvas'); c.width = w; c.height = a.length; const q = c.getContext('2d'); a.forEach((r, j) => [...r].forEach((ch, i) => { if (ink[ch]) { q.fillStyle = ink[ch]; q.fillRect(flip ? w - 1 - i : i, j, 1, 1); } })); return c; })();
  g.drawImage(c, Math.round(x), Math.round(y));
}
const rect = (g, c, x, y, w, h) => { g.fillStyle = c; g.fillRect(Math.round(x), Math.round(y), Math.round(w), Math.round(h)); };
// A raised block, like a stone in an old platform game
const block = (g, x, y, w, h, light, mid, dark) => { rect(g, dark, x, y, w, h); rect(g, light, x, y, w - 1, h - 1); rect(g, mid, x + 1, y + 1, w - 2, h - 2); };
const write = (g, t, x, y, color, size = 8, align = 'left') => { g.font = `${size}px ${FONT}`; g.textBaseline = 'top'; g.textAlign = 'left'; const w = g.measureText(t).width; g.fillStyle = color; g.fillText(t, Math.round(align === 'center' ? x - w / 2 : x), Math.round(y)); };

{
  // ---------------------------------------------------------------- the ground behind the page
  const c = document.createElement('canvas'); c.width = c.height = 32; const g = c.getContext('2d'), r = random(9); rect(g, '#43261a', 0, 0, 32, 32);
  for (const [x, y, w] of [[0, 0, 15], [16, 0, 15], [0, 16, 7], [8, 16, 15], [24, 16, 8]]) { rect(g, '#4d2d1f', x, y, w, 15); rect(g, '#573525', x, y, w, 1); rect(g, '#361d13', x, y + 14, w, 1); for (let i = 0; i < 4; i++) rect(g, i % 2 ? '#573525' : '#3b2116', x + 1 + r() * (w - 3), y + 3 + r() * 9, 2, 1); }
  const big = document.createElement('canvas'); big.width = big.height = 96; const q = big.getContext('2d'); q.imageSmoothingEnabled = false; q.drawImage(c, 0, 0, 96, 96); document.body.style.backgroundImage = `url(${big.toDataURL()})`;

  // ---------------------------------------------------------------- the world in the header
  const world = $('world'), w = world.getContext('2d'), K = 3; let W = 0, H = 0, taken = [], x = 40;
  const night = () => { const t = document.documentElement.dataset.theme; return t ? t === 'dark' : matchMedia('(prefers-color-scheme:dark)').matches; };
  const fit = () => { W = world.width = Math.ceil(world.clientWidth / K); H = world.height = Math.ceil(world.clientHeight / K); draw(0); };
  // Hills made of steps
  const hill = (cx, base, h, step, light, dark) => { for (let i = 0; i < h; i += 4) { const half = (h - i) * step; rect(w, light, cx - half, base - i - 4, half * 2, 4); rect(w, dark, cx + half - 4 - half * .25, base - i - 4, half * .25 + 4, 4); } };
  function draw(t) {
    const n = night(), base = H - 12; rect(w, n ? '#181848' : '#68c0f8', 0, 0, W, H); rect(w, n ? '#282868' : '#a0dcf8', 0, base - 26, W, 26);
    if (n) { const s = random(3); for (let i = 0; i < 40; i++) rect(w, i % 3 ? '#fff' : '#ffd030', s() * W, s() * (H - 34), 1, 1); sprite(w, 'moon', W - 36, 6); }
    else { rect(w, '#ffe060', W - 34, 8, 12, 12); rect(w, '#ffe060', W - 36, 10, 16, 8); for (let i = 0; i < W / 70 + 1; i++) sprite(w, 'cloud', ((i * 83 + t * 3) % (W + 40)) - 22, 6 + (i * 13) % 20); }
    for (let i = 0; i < W / 90 + 1; i++) { hill(i * 104 + 70, base, 24 + (i % 3) * 8, 1.4, n ? '#304888' : '#70b8a0', n ? '#263a70' : '#589c88'); hill(i * 90 + 24, base, 12 + (i % 2) * 8, 1.7, n ? '#205848' : '#58b850', n ? '#184438' : '#3c9440'); }
    for (let i = 0; i < W / 76; i++) sprite(w, 'bush', i * 76 + 48, base - 5);
    for (let i = 0; i < W / 34; i++) if (!taken[i]) sprite(w, i % 3 ? 'gem' : 'drop', i * 34 + 16, base - 11 - (calm ? 0 : Math.round(Math.sin(t * 3 + i)) + 1));
    rect(w, '#4d2d1f', 0, base, W, 14); for (let i = 0; i < W / 12; i++) { rect(w, '#58c848', i * 12, base, 12, 4); rect(w, '#2c8c3c', i * 12, base + 3, 12, 1); rect(w, '#2c8c3c', i * 12 + 3, base + 4, 3, 2); rect(w, '#2c8c3c', i * 12 + 9, base + 4, 2, 1); }
    for (let i = 0; i < W / 12; i++) { rect(w, '#2c8c3c', i * 12 + 3, base + 4, 3, 3); rect(w, '#361d13', i * 12 + 8, base + 9, 2, 1); }
    const step = Math.floor(t * 7) % 2; sprite(w, step ? 'walk' : 'hero', x, base - 14 - (jump > 0 ? Math.sin(jump * Math.PI) * 14 : 0)); sprite(w, step ? 'crab' : 'crab2', x - 44, base - 11);
  }
  let jump = 0, last = 0; new ResizeObserver(fit).observe(world); new MutationObserver(() => draw(last)).observe(document.documentElement, { attributes: true, attributeFilter: ['data-theme'] });
  const tick = ms => { const t = ms / 1000, dt = Math.min(.05, t - last); if (t - last > .045) { last = t; if (document.visibilityState === 'visible' && scrollY < 260) { x += 22 * dt; if (x > W + 60) { x = -16; taken = []; } const i = Math.round((x - 16) / 34); if (i >= 0 && Math.abs(x + 2 - i * 34 - 16) < 5) taken[i] = true; const near = (x + 6) % 102; if (jump <= 0 && near > 92) jump = 1; if (jump > 0) jump -= dt * 1.7; draw(t); } } requestAnimationFrame(tick); };
  if (!calm) requestAnimationFrame(tick);
}
