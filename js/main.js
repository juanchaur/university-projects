// Picks the demo named in the address (#road) and shows it.
{
  const order = ['road', 'coaster', 'treasure', 'puzzle', 'mirrors', 'mountain', 'shrink', 'grow', 'sound', 'light', 'neuron', 'pixels'];
  demos.sort((a, b) => order.indexOf(a.id) - order.indexOf(b.id));
  $('nav').innerHTML = demos.map(d => `<a href="#${d.id}" id="n-${d.id}">${d.name}</a>`).join('');
  const center = d => { const a = $('n-' + d.id), n = $('nav'); n.scrollLeft = a.offsetLeft - n.offsetLeft - (n.clientWidth - a.offsetWidth) / 2; };
  let ui = null, open = null;
  async function show() {
    const d = demos.find(d => '#' + d.id === location.hash) || demos[0];
    if (open === d) return;
    open = d; ui?.stop(); const mine = ui = makeUI();
    for (const a of $('nav').children) a.id === 'n-' + d.id ? a.setAttribute('aria-current', 'page') : a.removeAttribute('aria-current');
    center(d);
    $('t').textContent = d.title; $('how').textContent = d.how; $('now').textContent = d.now;
    $('shot').src = 'then/' + d.shot + '.jpg'; $('shot').alt = 'The original program: ' + d.cap; $('cap').textContent = 'Then: ' + d.cap;
    $('hint').textContent = d.hint;
    try {
      if (d.three) { mine.say('Loading the 3D view…'); await loadThree(); if (!mine.alive) return; mine.say(''); }
      await d.start(mine);
    } catch (e) { console.error(e); if (mine.alive) mine.say(e.message === 'three' ? 'The 3D library did not load. Check your connection and pick the demo again.' : 'This demo needs a browser feature that is not available here.'); if (open === d) open = null; }
  }
  addEventListener('hashchange', show); show(); document.fonts?.ready.then(() => open && center(open));
}
