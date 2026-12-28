// The 15-puzzle with an IDA* solver, and the treasure island with its guardian.
{
  // Runs in a worker so the page never freezes. Same search as in 2011: IDA* with Manhattan distance.
  const solver = `
  const far = Array.from({length:16},(_,a)=>Array.from({length:16},(_,b)=>Math.abs((a>>2)-(b>>2))+Math.abs(a%4-b%4)));
  const next = Array.from({length:16},(_,p)=>{const r=[];if(p>3)r.push(p-4);if(p%4)r.push(p-1);if(p%4<3)r.push(p+1);if(p<12)r.push(p+4);return r});
  let t, nodes, goal, path, over;                    // goal[tile] = where that tile belongs
  function look(blank, from, g, h, limit){
    nodes++;
    for(const n of next[blank]){ if(n===from) continue;
      const v=t[n], h2=h-far[goal[v]][n]+far[goal[v]][blank], f=g+1+h2;
      if(f>limit){ if(f<over) over=f; continue }
      t[blank]=v; t[n]=0; path[g]=v;
      if(h2===0){ path.length=g+1; return true }
      if(look(n,blank,g+1,h2,limit)) return true;
      t[n]=v; t[blank]=0;
    }
    return false;
  }
  onmessage=e=>{ t=e.data.slice(); goal=Array.from({length:16},(_,v)=>v?v-1:15); nodes=0; let h=0; t.forEach((v,p)=>{if(v)h+=far[goal[v]][p]});
    if(!h) return postMessage({done:true,path:[],nodes});
    const start=t.slice(); for(let limit=h;;limit=over){ over=1e9; path=[]; t=start.slice(); postMessage({limit,nodes}); if(look(t.indexOf(0),-1,0,h,limit)) return postMessage({done:true,path,nodes}) } }`;

  demos.push({
    id: 'puzzle', name: '15-puzzle', title: 'The computer finds the shortest way out', shot: 'puzzle', cap: 'the solver printing its search, 2011.',
    hint: 'Tap a tile next to the gap, or a whole row to push it.',
    how: 'The solver guesses how many moves are needed, by counting how far each tile is from home. It tries every path of that length. If none works, it allows two more moves and starts again, so the first answer it finds is always the shortest.',
    now: 'The 2011 program offered a second, smarter way of counting. A mistake in one "if" meant it was never used. The answers were right all the same: 57, 55 and 59 moves on the three test puzzles.',
    start(ui) {
      let t, moves = 0, anim = null, worker = null, plan = null, r = random(Date.now()), best = null; const home = () => [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0], done = () => t.every((v, i) => v === (i + 1) % 16);
      let box = { x: 0, y: 0, s: 1 };
      const v = ui.flat((g, W, H) => {
        const s = Math.min((W - 40) / 4, (H - 48) / 4, 150), x0 = (W - s * 4) / 2, y0 = (H - s * 4) / 2; box = { x: x0, y: y0, s }; g.fillStyle = '#1d5b2c'; g.fillRect(0, 0, W, H);
        g.fillStyle = '#4a2408'; g.beginPath(); g.roundRect(x0 - 12, y0 - 12, s * 4 + 24, s * 4 + 24, 18); g.fill(); g.fillStyle = '#2a1304'; g.fillRect(x0, y0, s * 4, s * 4);
        t.forEach((n, i) => { if (!n) return; let x = i % 4, y = i >> 2; if (anim && anim.n === n) { x = lerp(anim.from % 4, x, anim.k); y = lerp(anim.from >> 2, y, anim.k); } x = x0 + x * s; y = y0 + y * s; const right = n === i + 1; g.fillStyle = right ? '#c98a3c' : '#e3b46e'; g.beginPath(); g.roundRect(x + 3, y + 3, s - 6, s - 6, 12); g.fill(); g.fillStyle = right ? '#dba052' : '#f3cb8b'; g.beginPath(); g.roundRect(x + 3, y + 3, s - 6, s - 14, 12); g.fill(); g.fillStyle = '#3b1c05'; g.font = `700 ${s * .42}px "Baloo 2",Nunito,sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(n, x + s / 2, y + s / 2); });
      });
      const slide = (i, quick) => { const b = t.indexOf(0), n = t[i]; t[b] = n; t[i] = 0; if (!quick) { anim = { n, from: i, k: 0 }; moves++; } };
      const halt = () => { worker?.terminate(); worker = null; plan = null; solve.textContent = 'Solve it'; };
      const mix = n => { halt(); t = home(); let last = -1; for (let i = 0; i < n; i++) { const b = t.indexOf(0), o = [b - 4, b + 4, b % 4 ? b - 1 : -1, b % 4 < 3 ? b + 1 : -1].filter(p => p >= 0 && p < 16 && p !== last); last = b; slide(o[Math.floor(r() * o.length)], true); } moves = 0; best = null; ui.say('Put the tiles in order, from 1 to 15.'); v.draw(); };
      const tap = i => { const b = t.indexOf(0); if (i === b || i < 0 || i > 15) return; halt(); if (i % 4 === b % 4 || i >> 2 === b >> 2) { const d = i % 4 === b % 4 ? Math.sign(i - b) * 4 : Math.sign(i - b); for (let p = b + d; ; p += d) { slide(p); if (p === i) break; } ui.say(done() ? `Solved in ${moves} moves.${best ? ` The shortest way was ${best}.` : ''}` : `${moves} moves`); v.draw(); } };
      ui.pointer(v.c, { down(p) { const x = Math.floor((p.x - box.x) / box.s), y = Math.floor((p.y - box.y) / box.s); if (x >= 0 && x < 4 && y >= 0 && y < 4) tap(y * 4 + x); } });
      ui.on(document, 'keydown', e => { const d = { ArrowLeft: 1, ArrowRight: -1, ArrowUp: 4, ArrowDown: -4 }[e.key]; if (!d || /SELECT|INPUT/.test(e.target.tagName)) return; e.preventDefault(); const b = t.indexOf(0), i = b + d; if (Math.abs(d) === 1 && i >> 2 !== b >> 2) return; tap(i); });
      const solve = ui.button('Solve it', () => {
        if (worker || plan) { halt(); return ui.say('Stopped.'); } if (done()) return ui.say('It is already solved.');
        solve.textContent = 'Stop'; const t0 = performance.now(), url = URL.createObjectURL(new Blob([solver], { type: 'text/javascript' })); worker = new Worker(url); URL.revokeObjectURL(url);
        worker.onmessage = ({ data: d }) => { if (!d.done) return ui.say(`Trying every path of ${d.limit} moves. ${d.nodes.toLocaleString('en')} boards so far.`); worker.terminate(); worker = null; plan = d.path; best ??= moves ? null : plan.length; ui.say(`Shortest way: ${plan.length} moves. Looked at ${d.nodes.toLocaleString('en')} boards in ${((performance.now() - t0) / 1000).toFixed(2)} seconds.`); };
        worker.postMessage(t);
      }, 'go');
      ui.choice('Mix', { 12: 'Easy', 40: 'Medium', 120: 'Hard' }, 40, n => mix(+n)); ui.button('New puzzle', () => mix(+$('c-mix').value));
      ui.onStop(() => worker?.terminate()); mix(40);
      ui.loop(dt => { if (anim) { anim.k += dt * 9; if (anim.k >= 1) anim = null; } else if (plan?.length) { slide(t.indexOf(plan.shift())); } else if (plan) { plan = null; solve.textContent = 'Solve it'; } v.draw(); });
    }
  });

  // ---------------------------------------------------------------- treasure island
  // P player, G guardian, K key, T treasure, # sea or rock. The first map is the shape used in 2011: 5 by 9.
  const maps = {
    first: ['P...K', '.....', '...#.', '.#...', '.....', '.#.#.', 'G....', '.....', '....T'],
    rocks: ['P#.....K', '.#..#...', '........', '..#.#..#', '......#.', 'T..#.G#.'],
    maze: ['P.#..K..', '..#.###.', '........', '.##.#.#.', '....#...', '.#G.#.#.', '...T....'],
    long: ['P.......G', '.##.#.##.', '....#....', '.#.....#.', '....#....', '.##.#.##.', 'K.......T']
  };
  demos.push({
    id: 'treasure', name: 'Find the treasure', title: 'A crab that plans its next step', shot: 'treasure', cap: 'the same game in a terminal, 2011. P is the player, G the guardian, L the key and T the treasure.',
    hint: 'Get the key, then the chest. Arrow keys, or tap a square next to you.',
    how: 'Each turn you take one step, and then the crab works out its shortest path to you and takes one step too. The Help button searches every possible game, yours and the crab\'s, to find one where you win.',
    now: 'In 2011 the computer played both sides with a planner, and the player only thought about the treasure. It never looked at where the guardian was, so it was caught in the first game.',
    start(ui) {
      let m, W, H, you, him, key, chest, hasKey, state, turn, lazy = true, hist = [], see = { p: null, g: null }, name = 'first', path = [];
      const wall = p => m[p] === '#', near = p => { const r = [], x = p % W, y = Math.floor(p / W); if (y) r.push(p - W); if (x < W - 1) r.push(p + 1); if (y < H - 1) r.push(p + W); if (x) r.push(p - 1); return r.filter(q => !wall(q)); };
      const step = (from, to) => { if (from === to) return from; const d = new Map([[to, 0]]), q = [to]; for (const p of q) for (const n of near(p)) if (!d.has(n)) { d.set(n, d.get(p) + 1); q.push(n); } return near(from).reduce((b, n) => (d.get(n) ?? 1e9) < (d.get(b) ?? 1e9) ? n : b); };
      const chase = (g, p, t) => lazy && t % 3 === 2 ? g : step(g, p);
      const help = () => {                 // breadth-first over (you, guardian, key, turn)
        const id = s => (s.y * 100 + s.g) * 6 + s.k * 3 + s.t % 3, q = [{ y: you, g: him, k: +hasKey, t: turn }], seen = new Set([id(q[0])]);
        for (const s of q) for (const y of near(s.y)) { if (y === s.g) continue; const k = s.k || +(y === key); if (k && y === chest) { const r = [y]; for (let a = s; a.from; a = a.from) r.unshift(a.y); return r; } const g = chase(s.g, y, s.t); if (g === y) continue; const n = { y, g, k, t: s.t + 1, from: s }; if (!seen.has(id(n))) { seen.add(id(n)); q.push(n); } }
        return null;
      };
      const load = n => { name = n; const rows = maps[n]; W = rows[0].length; H = rows.length; m = rows.join(''); you = m.indexOf('P'); him = m.indexOf('G'); key = m.indexOf('K'); chest = m.indexOf('T'); hasKey = false; state = 'play'; turn = 0; hist = []; path = []; see = { p: null, g: null }; ui.say('Find the key first.'); };
      const go = p => {
        if (state !== 'play' || !near(you).includes(p)) return; hist.push({ you, him, hasKey, turn }); if (path[0] === p) path.shift(); else path = []; you = p; if (you === key) hasKey = true;
        if (you === him) state = 'caught'; else if (hasKey && you === chest) state = 'won'; else { him = chase(him, you, turn); if (him === you) state = 'caught'; } turn++;
        ui.say(state === 'won' ? `You got the treasure in ${turn} steps.` : state === 'caught' ? 'Caught. Press Undo to take a step back.' : hasKey ? 'You have the key. Now the chest.' : you === chest ? 'The chest is locked. You need the key.' : 'Find the key first.');
      };
      let B = { x: 0, y: 0, s: 1 };
      const v = ui.flat((g, w, h) => {
        const s = Math.min((w - 30) / W, (h - 40) / H), x0 = (w - s * W) / 2, y0 = (h - s * H) / 2; B = { x: x0, y: y0, s }; g.fillStyle = '#1aa5c8'; g.fillRect(0, 0, w, h);
        g.fillStyle = '#7fe0ee'; g.beginPath(); g.roundRect(x0 - s * .32, y0 - s * .32, s * W + s * .64, s * H + s * .64, s * .6); g.fill(); g.fillStyle = '#e2c17b'; g.beginPath(); g.roundRect(x0 - s * .16, y0 - s * .16, s * W + s * .32, s * H + s * .32, s * .4); g.fill();
        const at = p => [x0 + (p % W + .5) * s, y0 + (Math.floor(p / W) + .5) * s];
        for (let p = 0; p < W * H; p++) { const [x, y] = at(p); if (wall(p)) { g.fillStyle = '#5a3a1e'; g.beginPath(); g.roundRect(x - s * .1, y - s * .02, s * .2, s * .42, 4); g.fill(); g.fillStyle = '#1f7a35'; for (const [a, b] of [[-.2, 0], [.2, 0], [0, -.2]]) { g.beginPath(); g.arc(x + a * s, y + b * s - s * .08, s * .24, 0, 7); g.fill(); } g.fillStyle = '#39a552'; g.beginPath(); g.arc(x - s * .08, y - s * .24, s * .15, 0, 7); g.fill(); } else { g.fillStyle = (p % W + Math.floor(p / W)) % 2 ? '#efd495' : '#e8ca86'; g.beginPath(); g.roundRect(x - s / 2 + 1, y - s / 2 + 1, s - 2, s - 2, s * .12); g.fill(); } }
        path.forEach(p => { const [x, y] = at(p); g.fillStyle = '#c40d74'; g.beginPath(); g.arc(x, y, s * .08, 0, 7); g.fill(); });
        if (state === 'play') for (const p of near(you)) { const [x, y] = at(p); g.strokeStyle = '#c40d7488'; g.lineWidth = 3; g.beginPath(); g.roundRect(x - s * .42, y - s * .42, s * .84, s * .84, s * .12); g.stroke(); }
        if (state !== 'won') { const [x, y] = at(chest); g.fillStyle = '#6b3410'; g.beginPath(); g.roundRect(x - s * .32, y - s * .24, s * .64, s * .5, s * .08); g.fill(); g.fillStyle = '#93501f'; g.beginPath(); g.roundRect(x - s * .32, y - s * .24, s * .64, s * .2, s * .08); g.fill(); g.fillStyle = '#ffd21f'; g.fillRect(x - s * .07, y - s * .1, s * .14, s * .17); }
        if (!hasKey) { const [x, y] = at(key); g.strokeStyle = '#a56a00'; g.lineWidth = s * .09; g.beginPath(); g.arc(x - s * .16, y, s * .13, 0, 7); g.moveTo(x - s * .03, y); g.lineTo(x + s * .3, y); g.lineTo(x + s * .3, y + s * .14); g.moveTo(x + s * .17, y); g.lineTo(x + s * .17, y + s * .12); g.stroke(); }
        const [gx, gy] = see.g || at(him), [px, py] = see.p || at(you);
        g.strokeStyle = '#8c1f2b'; g.lineWidth = s * .05; g.lineCap = 'round'; for (const d of [-1, 1]) for (const k of [0, 1, 2]) { g.beginPath(); g.moveTo(gx + d * s * .2, gy + s * (.06 + k * .06)); g.lineTo(gx + d * s * .38, gy + s * (.04 + k * .1)); g.lineTo(gx + d * s * .4, gy + s * (.14 + k * .1)); g.stroke(); }
        for (const d of [-1, 1]) { g.beginPath(); g.moveTo(gx + d * s * .22, gy); g.lineTo(gx + d * s * .33, gy - s * .16); g.stroke(); g.fillStyle = '#d43a45'; g.beginPath(); g.moveTo(gx + d * s * .33, gy - s * .22); g.arc(gx + d * s * .33, gy - s * .22, s * .13, -Math.PI / 2 + .45, Math.PI * 1.5 - .45); g.fill(); g.beginPath(); g.moveTo(gx + d * s * .09, gy - s * .1); g.lineTo(gx + d * s * .1, gy - s * .24); g.stroke(); }
        g.fillStyle = '#d43a45'; g.beginPath(); g.ellipse(gx, gy + s * .07, s * .29, s * .2, 0, 0, 7); g.fill(); g.fillStyle = '#ee6a6d'; g.beginPath(); g.ellipse(gx - s * .06, gy + s * .01, s * .15, s * .07, 0, 0, 7); g.fill();
        for (const d of [-.1, .1]) { g.fillStyle = '#fff'; g.beginPath(); g.arc(gx + d * s, gy - s * .25, s * .07, 0, 7); g.fill(); g.fillStyle = '#231405'; g.beginPath(); g.arc(gx + d * s, gy - s * .24, s * .035, 0, 7); g.fill(); } g.lineCap = 'butt';
        g.fillStyle = '#d6451b'; g.beginPath(); g.roundRect(px - s * .2, py, s * .4, s * .34, s * .1); g.fill(); g.fillStyle = '#f2b98a'; g.beginPath(); g.arc(px, py - s * .1, s * .2, 0, 7); g.fill(); g.fillStyle = '#7a4a1a'; g.beginPath(); g.ellipse(px, py - s * .2, s * .3, s * .07, 0, 0, 7); g.fill(); g.beginPath(); g.arc(px, py - s * .2, s * .17, Math.PI, 0); g.fill(); g.fillStyle = '#231405'; for (const d of [-.07, .07]) { g.beginPath(); g.arc(px + d * s, py - s * .07, s * .025, 0, 7); g.fill(); }
        if (hasKey) { g.fillStyle = '#ffd21f'; g.beginPath(); g.arc(px + s * .24, py + s * .1, s * .09, 0, 7); g.fill(); }
        if (state !== 'play') { g.fillStyle = state === 'won' ? '#1f7a35ee' : '#8c1f2bee'; g.beginPath(); g.roundRect(w / 2 - 130, h / 2 - 34, 260, 68, 18); g.fill(); g.fillStyle = '#fff'; g.font = '700 30px "Baloo 2",Nunito,sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(state === 'won' ? 'Treasure found' : 'Caught', w / 2, h / 2 + 2); }
      });
      ui.pointer(v.c, { down(p) { const x = Math.floor((p.x - B.x) / B.s), y = Math.floor((p.y - B.y) / B.s); if (x >= 0 && x < W && y >= 0 && y < H) go(y * W + x); } });
      ui.on(document, 'keydown', e => { const d = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] }[e.key]; if (!d || /SELECT|INPUT/.test(e.target.tagName)) return; e.preventDefault(); const x = you % W + d[0], y = Math.floor(you / W) + d[1]; if (x >= 0 && x < W && y >= 0 && y < H) go(y * W + x); });
      ui.button('Undo', () => { const h = hist.pop(); if (h) { ({ you, him, hasKey, turn } = h); state = 'play'; path = []; ui.say('One step back.'); } });
      ui.button('Help', () => { if (state !== 'play') return; const p = help(); path = p || []; ui.say(p ? `Follow the dots: ${p.length} steps to win.` : 'From here the crab always wins. Press Undo.'); }, 'go');
      ui.choice('Island', { first: 'The first one', rocks: 'Palm trees', maze: 'Maze', long: 'Far away' }, name, load); ui.choice('Crab', { 1: 'Sleepy', 0: 'Awake' }, 1, x => { lazy = x === '1'; load(name); }); ui.button('Restart', () => load(name));
      load(name);
      ui.loop(dt => { const at = p => [B.x + (p % W + .5) * B.s, B.y + (Math.floor(p / W) + .5) * B.s], k = calm ? 1 : 1 - Math.exp(-dt * 16); for (const [n, p] of [['p', you], ['g', him]]) { const a = at(p); see[n] = see[n] && Math.hypot(see[n][0] - a[0], see[n][1] - a[1]) < B.s * 3 ? [lerp(see[n][0], a[0], k), lerp(see[n][1], a[1], k)] : a; } v.draw(); });
    }
  });
}
