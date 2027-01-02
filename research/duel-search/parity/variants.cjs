// Random rule sets: this repo's LineGame against the search engine in C (../replay).
const { spawnSync } = require('child_process'), fs = require('fs')
const html = fs.readFileSync(__dirname + '/../../../copper-vale.prototype.html', 'utf8')
const src = html.match(/<script>([\s\S]*?)<\/script>/)[1] + html.match(/<script id="line-rules">([\s\S]*?)<\/script>/)[1] + '\nreturn {LineGame,sites,links}'
const load = (g) => Function('globalThis', src)(g), base = load({})
const rng = (s => () => ((s = Math.imul(s ^ s >>> 15, 2246822519) + 0x9e3779b9 | 0) >>> 0) / 4294967296)(+process.argv[2] || 5)
const pick = (a, b) => a + Math.floor(rng() * (b - a + 1))
const kinds = ['extend', 'boost', 'scout', 'cut', 'watch']
const sets = {}
for (let v = 0; v < (+process.argv[3] || 60); v++) {
  const pay = base.sites.map(s => s[2]), closed = []
  for (let i = 0; i < 14; i++) if (rng() < .4) pay[i] = pay[28 - i] = pick(0, 5)
  while (rng() < .6) { const e = pick(0, 61), [x, y] = base.links[e]; for (const z of new Set([e, base.links.findIndex(([p, q]) => p === 28 - y && q === 28 - x)])) if (!closed.includes(z)) closed.push(z) }
  sets['v' + v] = { name: 'v' + v, work: { extend: pick(25, 90), boost: pick(20, 80), scout: pick(5, 40), cut: pick(8, 60), watch: 0, reset: pick(20, 200) }, leg: pick(5, 24), outage: pick(50, 400), boost: pick(1, 4), scan: pick(60, 400), charges: pick(1, 3), stall: rng() < .5 ? 0 : pick(10, 120), guardPay: v % 5, capture: rng() < .5, pay, closed }
}
const { LineGame: L, links } = load({ COPPER_VALE_RULES: sets })
let bad = 0, games = 0, lines = 0, skipped = 0, stalls = 0, both = 0, paid = 0, won = 0
for (const [id, v] of Object.entries(sets)) {
  const R = L.ruleSets[id]
  if (R.paths[11].filter(Boolean).length < 28) { skipped++; continue }
  const w = v.work
  let inp = `R ${w.extend} ${w.boost} ${w.scout} ${w.cut} 0 ${w.reset} ${v.leg} ${v.outage} ${v.boost} ${v.scan} ${v.charges} ${v.stall} ${v.guardPay} ${+v.capture} ${v.pay.join(' ')} ${v.closed.length} ${v.closed.join(' ')}\n`, want = ''
  for (let gi = 0; gi < 6; gi++) {
    const seed = pick(1, 1e9), s = L.create(seed, 0, true, id), T = [], cutty = rng()
    for (;;) {
      for (let p = 0; p < 2; p++) for (let c = 0; c < 2; c++) if (!s.teams[p][c].job && s.t >= (gi % 2 ? 0 : s.teams[p][c].ready) && rng() < .2) {
        let l = L.read(s, p).legal; const cs = l.filter(m => m.k === 'cut')
        if (cs.length && rng() < cutty) l = cs; else if (rng() < .7) l = rng() < .15 ? l.filter(m => m.k === 'watch') :  l.filter(m => m.k === 'extend' || m.k === 'boost')
        if (!l.length) continue
        const m = l[pick(0, l.length - 1)]
        if (L.dispatch(s, p, c, m)) T.push([s.t, p, c, kinds.indexOf(m.k), m.i])
      }
      if (s.t % 7 === 0 && s.t < 1000) {
        const r = [L.read(s, 0), L.read(s, 1)], mask = x => [...x].reduce((a, i) => (a | 1 << i) >>> 0, 0), lit = p => mask([...r[0].lit].filter(i => s.owner[i] === p))
        want += [s.t, ...s.score, s.cuts[0] * 10 + s.cuts[1], lit(0), lit(1), mask(r[0].seen), mask(r[1].seen), r[0].legal.length, r[1].legal.length].join(' ') + '\n'
        for (let p = 0; p < 2; p++) for (let c = 0; c < 2; c++) { const x = r[p].rivals.find(z => z.c === s.teams[1 - p][c]); want += (x ? 1 : 0) + '' + (x && x.order ? 1 : 0) + ' ' }
        for (let e = 0; e < 62; e += 5) if (!v.closed.includes(e)) want += (L.guard(s, 1, e) ? 1 : 0) + '.' + (links[e].every(i => s.owner[i] === 1) ? L.exposure(s, r[0], e, 1) : -1) + ' '
        want += '\n'
        stalls += s.teams.some(t => t.some(c => c.job?.k === 'reset' && c.job.total === v.stall))
        for (const p of [0, 1]) { const S = L.staffed(s, p, r[p].lit); paid += S.size > 0 }
        won += s.events.filter(e => /won a charge/.test(e.text) && e.t > s.t - 7).length
        both += s.cuts.some(c => c > 1)
      }
      if (s.t >= 1000) break
      L.tick(s)
    }
    want += 'END\n'; inp += `G ${seed} ${T.length}\n` + T.map(x => x.join(' ')).join('\n') + '\n'; games++
  }
  const got = spawnSync(__dirname + '/../replay', { input: inp }).stdout.toString().split('\n'), ws = want.split('\n'); lines += ws.length
  for (let i = 0; i < Math.max(ws.length, got.length); i++) if ((ws[i] || '') !== (got[i] || '')) { bad++; if (bad < 5) console.log(id, v.stall, 'line', i, '\nJS', ws[i], '\nC ', got[i]); break }
}
// The bots must also play every set to the end.
let botGames = 0
for (const id of Object.keys(sets)) if (L.ruleSets[id].paths[11].filter(Boolean).length === 28) for (let style = 0; style < 3; style++) { const s = L.create(pick(1, 1e6), style, false, id); while (s.t < 1000) L.tick(s); if (s.score.some(Number.isNaN)) throw id; botGames++ }
console.log({ games, lines, bad, skipped, stalls, both, paid, won, botGames })
