const assert = require('node:assert/strict')
const { readFileSync } = require('node:fs')
const { join } = require('node:path')
const { test } = require('node:test')

const html = readFileSync(join(__dirname, '..', 'copper-vale.prototype.html'), 'utf8')
const sharedRules = html.match(/<script>([\s\S]*?)<\/script>/)[1]
const lineRules = html.match(/<script id="line-rules">([\s\S]*?)<\/script>/)[1]

// Load the page's rules with extra sets, as a page that defines COPPER_VALE_RULES would.
function load(extra) {
  const source = sharedRules + lineRules + '\nreturn { LineGame, cut, links, power, begin }'
  return Function('globalThis', source)({ COPPER_VALE_RULES: extra })
}
const { links, cut } = load()
const link = (a, b) => cut(a, b).i
const payouts = Array(29).fill(1)
payouts[2] = 7
const trial = {
  name: 'Trial',
  work: { extend: 30, boost: 25, scout: 10, cut: 15, watch: 0, reset: 70 },
  leg: 12,
  outage: 90,
  boost: 3,
  scan: 60,
  charges: 2,
  stall: 40,
  pay: payouts,
  closed: [link(7, 2)],
}
const { LineGame, power, begin } = load({ trial })
const create = (id) => LineGame.create(1, 0, true, id)

function advance(match, ticks, game = LineGame) {
  for (let i = 0; i < ticks; i++) game.tick(match)
}

test('A match is classic unless it asks for another rule set', () => {
  assert.equal(LineGame.create(1, 0).rules, 'classic')
  assert.equal(create('trial').rules, 'trial')
  const old = LineGame.create(1, 0, true)
  delete old.rules
  assert.equal(LineGame.rulesOf(old).id, 'classic')
  assert.equal(LineGame.forecast(old, { k: 'extend', i: 2 }).eta, 70)
})

test('A page can add rule sets but cannot change classic', () => {
  const page = load({ classic: { leg: 1 }, quick: { name: 'Quick', leg: 9, work: { cut: 20 } } })
  const { classic, quick } = page.LineGame.ruleSets
  assert.equal(classic.leg, 18)
  assert.equal(quick.leg, 9)
  assert.deepEqual(quick.work, { ...classic.work, cut: 20 })
  assert.equal(quick.outage, 140)
  assert.equal(quick.offered, false)
})

test('Every rule set in the game can reach all 28 sites', () => {
  for (const rules of Object.values(load().LineGame.ruleSets))
    for (const [i, routes] of rules.paths.entries())
      if (i !== 14) assert.equal(routes.filter(Boolean).length, 28, rules.name)
})

test('Travel, work and recovery times come from the match’s rules', () => {
  const match = create('trial')
  const elm = LineGame.forecast(match, { k: 'extend', i: 6 }, 0)
  assert.deepEqual([elm.travel, elm.work, elm.eta], [12, 30, 42])
  const alder = LineGame.forecast(match, { k: 'boost', i: 7 }, 0)
  assert.deepEqual([alder.travel, alder.work], [0, 25])
  match.t = 958
  assert.equal(LineGame.forecast(match, { k: 'extend', i: 6 }, 0).status, 'ready')
  match.t = 959
  assert.equal(LineGame.forecast(match, { k: 'extend', i: 6 }, 0).status, 'too-late')
  match.t = 0
  LineGame.submit(match, { k: 'extend', i: 6 }, 0)
  advance(match, 6)
  assert.deepEqual(LineGame.location(match, match.teams[0][0]), { from: 7, to: 6, mix: 0.5 })
  advance(match, 36)
  assert.equal(match.owner[6], 0)
})

test('Scouting lasts as long as the rules say', () => {
  const match = create('trial')
  LineGame.submit(match, { k: 'scout', i: 15 }, 1)
  advance(match, match.teams[0][1].job.total)
  assert.deepEqual(match.scans[0], [{ i: 15, left: 60 }])
  advance(match, 59)
  assert.equal(match.scans[0].length, 1)
  advance(match, 1)
  assert.equal(match.scans[0].length, 0)
})

test('Payouts and boosts come from the match’s rules and leave the other modes alone', () => {
  const match = create('trial')
  // Five sites at 1 each, relays and headquarters included.
  assert.equal(LineGame.read(match, 0).rate, 5)
  assert.equal(LineGame.read(create('classic'), 0).rate, 2)
  LineGame.submit(match, { k: 'boost', i: 7 }, 0)
  advance(match, 30)
  assert.equal(match.up[7], 3)
  // Boosted at 2.5s, so it adds three to the payment at 3s.
  assert.equal(match.score[0], 5 + 5 + 8)
  assert.equal(match.earned[0][7], 1 + 1 + 4)
  assert.deepEqual(power(begin()).rate, [2, 2])
})

test('Boosts store charges up to the cap and each cut spends one', () => {
  for (const [id, cap] of [['classic', 1], ['trial', 2]]) {
    const match = create(id)
    assert.deepEqual(match.cuts, [1, 1])
    match.owner[2] = match.owner[1] = 0
    for (const i of [7, 1]) {
      LineGame.dispatch(match, 0, 0, { k: 'boost', i })
      advance(match, match.teams[0][0].job.total)
      assert.equal(match.cuts[0], cap)
    }
    match.scans[0].push({ i: 15, left: 900 })
    assert.equal(LineGame.dispatch(match, 0, 0, cut(15, 21)), true)
    assert.equal(match.cuts[0], cap - 1)
    assert.equal(LineGame.dispatch(match, 0, 1, cut(8, 15)), cap > 1)
    assert.equal(match.cuts[0], 0)
  }
})

test('Closed roads carry no crews, power or sight', () => {
  const closed = trial.closed[0]
  assert.deepEqual(links[closed], [2, 7])
  const mill = { k: 'extend', i: 2 }
  assert.equal(LineGame.read(create('classic'), 0).legal.some((m) => m.k === 'extend' && m.i === 2), true)
  const match = create('trial')
  assert.equal(LineGame.forecast(match, mill).status, 'unavailable')
  assert.equal(LineGame.read(match, 0).seen.has(2), false)
  // The way around is longer.
  assert.equal(LineGame.forecast(match, { k: 'scout', i: 2 }, 0).path.length, 3)
  match.owner[2] = 0
  assert.equal(LineGame.read(match, 0).lit.has(2), false)
  // Nobody can cut a line that isn't there, even with both ends lit.
  match.owner[1] = 0
  const { lit } = LineGame.read(match, 0)
  assert.ok(lit.has(7) && lit.has(1) && lit.has(2))
  match.scans[1].push({ i: 2, left: 900 })
  const cuts = LineGame.read(match, 1).legal.filter((m) => m.k === 'cut')
  assert.ok(cuts.some((m) => m.i === link(1, 2)))
  assert.ok(!cuts.some((m) => m.i === closed))
})

test('An outage lasts as long as the rules say', () => {
  const match = create('trial')
  const { i } = cut(15, 21)
  match.teams[0][0].at = 20
  match.teams[1][0].at = 17
  match.scans[0].push({ i: 15, left: 900 })
  LineGame.dispatch(match, 0, 0, { k: 'cut', i })
  advance(match, match.teams[0][0].job.total)
  assert.equal(match.off[i], 90)
  assert.match(match.events[0].text, /· 9s$/)
  advance(match, 89)
  assert.equal(match.off[i], 1)
  advance(match, 1)
  assert.equal(match.off[i], 0)
})

test('A blocked cut stalls the attacker only when the rules say so', () => {
  for (const [id, reset, stall] of [['classic', 50, 0], ['trial', 70, 40]]) {
    const match = create(id)
    match.scans[1].push({ i: 7, left: 900 })
    match.teams[1][0].at = 7
    LineGame.dispatch(match, 1, 0, cut(7, 13))
    advance(match, match.teams[1][0].job.total)
    assert.match(match.events[0].text, /West blocked the cut at Alder/)
    assert.equal(match.teams[0][0].job.total, reset)
    const attacker = match.teams[1][0]
    if (!stall) {
      assert.equal(attacker.job, null)
      continue
    }
    assert.equal(attacker.job.k, 'reset')
    advance(match, stall - 1)
    assert.equal(LineGame.dispatch(match, 1, 0, { k: 'watch', i: 21 }), false)
    advance(match, 1)
    assert.equal(attacker.job, null)
    assert.equal(attacker.at, 7)
    assert.equal(LineGame.dispatch(match, 1, 0, { k: 'watch', i: 21 }), true)
  }
})

test('Bots finish a match with or without their own parameters', () => {
  const page = load({ trial, tuned: { ...trial, rivals: [{}, null, {}] } }).LineGame
  for (const id of ['trial', 'tuned'])
    for (const style of [0, 1, 2]) {
      const match = page.create(3, style, false, id)
      while (match.t < page.limit) page.tick(match)
      assert.ok(match.score[1] > 200, id + ' ' + style + ' scored ' + match.score[1])
    }
})

const paid = load({
  posts: { name: 'Posts', guardPay: 2, capture: true, charges: 2 },
  stalled: { name: 'Stalled', capture: true, charges: 2, stall: 40 },
}).LineGame

test('A guard earns extra at a lit site that pays, once per site', () => {
  const match = paid.create(1, 0, true, 'posts')
  const [alder, bend] = match.teams[0]
  const rate = () => paid.read(match, 0).rate
  // Crew 1 guards Alder. Crew 2 is at Bend, a relay.
  assert.equal(rate(), 4)
  bend.at = 7
  assert.equal(rate(), 4)
  bend.at = 12
  advance(match, 10, paid)
  assert.equal(match.score[0], 4)
  assert.equal(match.earned[0][7], 4)
  assert.deepEqual(match.income[0], [4, 4])
  // A dark site pays its guard nothing.
  match.off[link(7, 13)] = 15
  assert.equal(rate(), 0)
  advance(match, 20, paid)
  assert.equal(match.score[0], 8)
  // Working at the site isn't guarding it.
  paid.submit(match, { k: 'boost', i: 7 }, 0)
  assert.equal(rate(), 2)
  advance(match, 44, paid)
  assert.equal(alder.job, null)
  assert.equal(rate(), 6)
  assert.equal(LineGame.read(create('classic'), 0).rate, 2)
})

test('A job that ends on a payment earns guard pay in that payment', () => {
  const match = paid.create(1, 0, true, 'posts')
  match.t = 26
  paid.submit(match, { k: 'boost', i: 7 }, 0)
  advance(match, 43, paid)
  const [score] = match.score
  advance(match, 1, paid)
  assert.equal(match.t, 70)
  assert.equal(match.score[0] - score, 6)
})

test('Guard pay leaves the income a cut would darken alone', () => {
  const page = load({ posts: { guardPay: 2 } })
  const match = page.LineGame.create(1, 0, true, 'posts')
  const rules = page.LineGame.rulesOf(match)
  assert.deepEqual(page.power(match, rules).rate, [2, 2])
  const view = page.LineGame.read(match, 0)
  assert.equal(page.LineGame.exposure(match, view, link(15, 21), 1), 2)
})

test('A block wins the guard’s company a charge up to the cap', () => {
  for (const [id, charges, after] of [['posts', 0, 1], ['posts', 1, 2], ['posts', 2, 2], ['stalled', 1, 2], ['classic', 0, 0]]) {
    const match = paid.create(1, 0, true, id)
    match.cuts[0] = charges
    match.scans[1].push({ i: 7, left: 900 })
    match.teams[1][0].at = 7
    paid.dispatch(match, 1, 0, cut(7, 13))
    advance(match, match.teams[1][0].job.total, paid)
    assert.deepEqual(match.cuts, [after, 0])
    assert.equal(/ and won a charge\.$/.test(match.events[0].text), after > charges)
    assert.equal(match.teams[1][0].job?.total, id === 'stalled' ? 40 : undefined)
  }
})

test('Bots take guard pay when their parameters ask for it', () => {
  const quiet = {
    site: 2, extend: 0, reach: 0, loop: 0, boost: 1, recharge: 0, cut: 0, cutLoad: 0, cutStart: 101,
    cutEnd: 100, scout: -9, guardThreat: 0, guardRisk: 0, guardStart: 0, travel: 0.01, border: 0,
    lateGrow: 1, cutLoop: 0,
  }
  const rivals = [quiet, { ...quiet, post: 3 }, { ...quiet, post: 0.05 }]
  const { LineGame: page } = load({ posts: { guardPay: 3, rivals } })
  const guarding = rivals.map((_, style) => {
    const match = page.create(5, style, false, 'posts')
    let ticks = 0
    while (match.t < page.limit) {
      page.tick(match)
      ticks += page.staffed(match, 1, page.read(match, 1).lit).size
    }
    for (const p of [0, 1])
      assert.equal(match.earned[p].reduce((a, b) => a + b), match.score[p])
    return ticks
  })
  assert.ok(guarding[1] > guarding[0] * 1.5, guarding.join())
  assert.equal(guarding[2], guarding[0])
})
