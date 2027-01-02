// Classic matches and the untimed rules must match git HEAD exactly.
const { execFileSync } = require('child_process'), fs = require('fs'), assert = require('assert')
const repo = require('path').join(__dirname, '../../..'), file = 'copper-vale.prototype.html'
const old = execFileSync('git', ['-C', repo, 'show', (process.argv[2] || 'a82239c') + ':' + file], { maxBuffer: 1e8 }).toString()
const now = fs.readFileSync(repo + '/' + file, 'utf8')
const load = (h) => Function(h.match(/<script>([\s\S]*?)<\/script>/)[1] + h.match(/<script id="line-rules">([\s\S]*?)<\/script>/)[1] +
  '\nreturn { LineGame, random, begin, resolve, plan, choices, orders, exposure, power, visibility, atRisk, links, near, sites }')()
const A = load(old), B = load(now)
assert.notEqual(old, now)
assert.deepEqual([A.links, A.near, A.sites], [B.links, B.near, B.sites])
const text = (s) => { const { rules, ...rest } = s; return JSON.stringify(rest, (k, v) => (k === 'rng' ? v.state() : v)) }
const view = (L, s, p) => { const r = L.read(s, p); return JSON.stringify([[...r.seen], [...r.lit], r.rate, r.legal, r.rivals]) }
let ticks = 0, matches = 0, cuts = 0, blocks = 0, orders = 0, eastBusy = 0
for (let style = 0; style < 3; style++) for (let n = 0; n < 40; n++) {
  const seed = 1 + style * 1000 + n * 77, a = A.LineGame.create(seed, style), b = B.LineGame.create(seed, style)
  assert.equal(b.rules, 'classic')
  if (n % 4 === 0) delete b.rules // an old save
  const r = A.random(seed * 31), chance = 0.05 + 0.3 * r(), cutty = r()
  while (a.t < 1000) {
    if (r() < chance) {
      let legal = A.LineGame.read(a, 0).legal
      const c = legal.filter((m) => m.k === 'cut')
      if (c.length && r() < cutty) legal = c
      const m = legal[Math.floor(r() * legal.length)], crew = Math.floor(r() * 3) - 1
      assert.deepEqual(B.LineGame.forecast(b, m, crew), A.LineGame.forecast(a, m, crew))
      assert.deepEqual(B.LineGame.submit(b, m, crew), A.LineGame.submit(a, m, crew))
      orders++
    }
    assert.deepEqual(B.LineGame.tick(b), A.LineGame.tick(a))
    assert.equal(text(b), text(a))
    if (a.t % 10 === 0) {
      for (const p of [0, 1]) assert.equal(view(B.LineGame, b, p), view(A.LineGame, a, p))
      const va = A.LineGame.read(a, 0), vb = B.LineGame.read(b, 0)
      for (let e = 0; e < A.links.length; e++) {
        assert.equal(B.LineGame.exposure(b, vb, e, 1), A.LineGame.exposure(a, va, e, 1))
        assert.equal(B.atRisk(b, e), A.atRisk(a, e))
      }
    }
    if (a.events[0]?.t === a.t) { cuts += / cut /.test(a.events[0].text) && !/blocked/.test(a.events[0].text); blocks += /blocked/.test(a.events[0].text) }
    eastBusy += a.teams[1].some((c) => c.job)
    ticks++
  }
  matches++
}
let rounds = 0
for (let seed = 1; seed <= 60; seed++) for (let style = 0; style < 3; style++) {
  let a = A.begin(), b = B.begin()
  while (a.t < 12) {
    assert.deepEqual(B.choices(b, 0, style), A.choices(a, 0, style))
    const x = [A.plan(a, 0, (style + 1) % 3, seed), A.plan(a, 1, style, seed)]
    assert.deepEqual([B.plan(b, 0, (style + 1) % 3, seed), B.plan(b, 1, style, seed)], x)
    a = A.resolve(a, ...x).next; b = B.resolve(b, ...x).next
    assert.deepEqual(b, a); assert.equal(B.exposure(b, 0), A.exposure(a, 0)); rounds++
  }
}
console.log({ matches, ticks, orders, cuts, blocks, eastBusy, rounds, result: 'identical' })
