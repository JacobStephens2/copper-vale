const assert = require('node:assert/strict')
const { readFileSync } = require('node:fs')
const { join } = require('node:path')
const { test } = require('node:test')

const html = readFileSync(join(__dirname, '..', 'copper-vale.prototype.html'), 'utf8')
const sharedRules = html.match(/<script>([\s\S]*?)<\/script>/)[1]
const lineRules = html.match(/<script id="line-rules">([\s\S]*?)<\/script>/)?.[1]
assert.ok(lineRules, 'The offline HTML exposes the production LineGame rules')
const { LineGame, cut } = Function(sharedRules + lineRules + '\nreturn { LineGame, cut }')()

const highMill = { k: 'extend', i: 2 }
const boostAlder = { k: 'boost', i: 7 }
const scoutGlen = { k: 'scout', i: 28 }

function advance(match, ticks) {
  for (let i = 1; i < ticks; i++) LineGame.tick(match)
  return LineGame.tick(match)
}

test('Build High Mill can finish and pay on the last tick', () => {
  const match = LineGame.create(1, 0, true)
  match.t = 930
  const forecast = LineGame.forecast(match, highMill)
  assert.equal(forecast.status, 'ready')
  assert.deepEqual(forecast.path, [7, 2])
  assert.equal(forecast.crew, 0)
  assert.equal(forecast.wait, 0)
  assert.equal(forecast.travel, 18)
  assert.equal(forecast.work, 52)
  assert.equal(forecast.eta, 70)
  assert.equal(forecast.guardDeparture, 7)
  assert.deepEqual(LineGame.submit(match, highMill), { status: 'started', crew: 0 })
  assert.deepEqual(match.teams[0][0].job.path, forecast.path)
  assert.equal(match.teams[0][0].job.total, forecast.eta)
  while (match.t < 999) LineGame.tick(match)
  const score = match.score[0]
  LineGame.tick(match)
  assert.equal(match.teams[0][0].job, null)
  assert.equal(match.teams[0][0].at, 2)
  assert.equal(match.earned[0][2], 4)
  assert.equal(match.score[0] - score, 6)
  assert.equal(match.history.at(-1)[0], match.score[0])

  const late = LineGame.create(1, 0, true)
  late.t = 931
  assert.equal(LineGame.forecast(late, highMill).status, 'too-late')
  assert.equal(LineGame.submit(late, highMill).status, 'too-late')
  assert.equal(late.teams[0][0].job, null)
})

test('Auto prefers a free crew even when a busy crew could finish sooner', () => {
  const match = LineGame.create(1, 0, true)
  LineGame.submit(match, highMill, 0)
  advance(match, 69)
  const busy = LineGame.forecast(match, boostAlder, 0)
  const auto = LineGame.forecast(match, boostAlder)
  assert.equal(busy.wait, 1)
  assert.deepEqual(busy.path, [2, 7])
  assert.equal(busy.eta, 63)
  assert.equal(auto.crew, 1)
  assert.equal(auto.eta, 80)
  assert.deepEqual(LineGame.submit(match, boostAlder, 0), { status: 'queued', crew: 0 })
  assert.deepEqual(LineGame.submit(match, boostAlder), { status: 'started', crew: 1 })
  assert.deepEqual(match.teams[0][1].job.path, auto.path)
  assert.equal(match.teams[0][1].job.total, auto.eta)
  assert.deepEqual(match.followUp, { crew: 0, order: boostAlder })
})

test('Auto breaks ties by crew number and skips crews already at the Guard site', () => {
  const match = LineGame.create(1, 0, true)
  match.teams[0][1].at = 7
  assert.equal(LineGame.forecast(match, highMill).crew, 0)
  assert.equal(LineGame.forecast(match, highMill).guardDeparture, null)
  assert.deepEqual(LineGame.submit(match, highMill), { status: 'started', crew: 0 })

  const opening = LineGame.create(1, 0, true)
  const guardAlder = { k: 'watch', i: 7 }
  assert.equal(LineGame.forecast(opening, guardAlder, 0).status, 'already-there')
  assert.equal(LineGame.submit(opening, guardAlder, 0).status, 'already-there')
  assert.equal(LineGame.forecast(opening, guardAlder).crew, 1)
  assert.deepEqual(LineGame.submit(opening, guardAlder), { status: 'started', crew: 1 })
})

test('West has one follow-up across both crews and can toggle or clear it', () => {
  const match = LineGame.create(1, 0, true)
  LineGame.submit(match, highMill, 0)
  LineGame.submit(match, scoutGlen, 1)
  assert.deepEqual(LineGame.submit(match, boostAlder, 0), { status: 'queued', crew: 0 })
  assert.deepEqual(LineGame.submit(match, boostAlder, 0), { status: 'cleared', crew: 0 })
  assert.equal(match.followUp, null)
  LineGame.submit(match, boostAlder, 0)
  assert.deepEqual(LineGame.submit(match, boostAlder, 1), { status: 'queued', crew: 1 })
  assert.deepEqual(match.followUp, { crew: 1, order: boostAlder })
  LineGame.clearFollowUp(match)
  assert.equal(match.followUp, null)
})

test('A follow-up clears and reports unavailable after the other crew boosts its target', () => {
  const match = LineGame.create(1, 0, true)
  LineGame.submit(match, scoutGlen, 0)
  LineGame.submit(match, boostAlder, 0)
  LineGame.submit(match, boostAlder, 1)
  assert.deepEqual(advance(match, 80), { changed: true, followUpStatus: null })
  assert.equal(match.up[7], 2)
  assert.deepEqual(match.followUp, { crew: 0, order: boostAlder })
  assert.deepEqual(advance(match, 12), { changed: true, followUpStatus: 'unavailable' })
  assert.equal(match.teams[0][0].at, 28)
  assert.equal(match.teams[0][0].job, null)
  assert.equal(match.followUp, null)
})

test('A queued Cut starts from the assigned crew’s arrival site and spends Charge at dispatch', () => {
  const match = LineGame.create(1, 0, true)
  const scoutAsh = { k: 'scout', i: 15 }
  const cutBirch = cut(15, 21)
  LineGame.submit(match, scoutAsh, 1)
  advance(match, 92)
  assert.equal(match.teams[0][1].at, 15)
  LineGame.submit(match, scoutGlen, 0)
  const forecast = LineGame.forecast(match, cutBirch, 0)
  assert.equal(forecast.status, 'ready')
  assert.equal(forecast.path[0], 28)
  assert.deepEqual(LineGame.submit(match, cutBirch, 0), { status: 'queued', crew: 0 })
  advance(match, 91)
  assert.equal(match.cuts[0], 1)
  assert.deepEqual(LineGame.tick(match), { changed: true, followUpStatus: 'started' })
  assert.equal(match.cuts[0], 0)
  assert.equal(match.followUp, null)
  const crew = match.teams[0][0]
  assert.equal(crew.at, 28)
  assert.equal(crew.job.k, 'cut')
  assert.deepEqual(crew.job.path, forecast.path)
  assert.equal(crew.job.spent, 0)
  assert.equal(match.teams[0][1].job, null)
})

test('A Guard that blocks a Cut stays busy through recovery before starting its follow-up', () => {
  const match = LineGame.create(1, 0, true)
  match.teams[1][0].at = 7
  assert.equal(LineGame.dispatch(match, 1, 0, { k: 'scout', i: 7 }), true)
  advance(match, 20)
  assert.deepEqual(LineGame.submit(match, boostAlder, 0), { status: 'started', crew: 0 })
  LineGame.submit(match, scoutGlen, 0)
  const cutAlder = cut(7, 13)
  assert.equal(LineGame.dispatch(match, 1, 0, cutAlder), true)
  assert.deepEqual(advance(match, 44), { changed: true, followUpStatus: null })
  assert.match(match.events[0].text, /West blocked the cut at Alder/)
  assert.equal(match.off[cutAlder.i], 0)
  assert.equal(match.teams[0][0].job.k, 'reset')
  advance(match, 49)
  assert.deepEqual(match.followUp, { crew: 0, order: scoutGlen })
  assert.deepEqual(LineGame.tick(match), { changed: true, followUpStatus: 'started' })
  assert.equal(match.teams[0][0].job.k, 'scout')
  assert.equal(match.followUp, null)
})

test('The final tick silently clears a pending follow-up', () => {
  const match = LineGame.create(1, 0, true)
  LineGame.submit(match, highMill, 0)
  LineGame.submit(match, boostAlder, 0)
  advance(match, 69)
  // A saved match can reach the deadline with a follow-up still attached.
  match.t = 999
  const notes = match.events.length
  assert.deepEqual(LineGame.tick(match), { changed: true, followUpStatus: 'cleared' })
  assert.equal(match.followUp, null)
  assert.equal(match.teams[0][0].job, null)
  assert.equal(match.events.length, notes + 1)
  assert.equal(match.score[0], 18)
})

test('Loading a match imports a v1 queue only when the match has no follow-up field', () => {
  const match = LineGame.create(1, 0, true)
  const legacy = { n: 1, m: boostAlder }
  LineGame.restoreFollowUp(match, legacy)
  assert.equal(match.followUp, null)
  delete match.followUp
  LineGame.restoreFollowUp(match, legacy)
  assert.deepEqual(match.followUp, { crew: 1, order: boostAlder })
  LineGame.restoreFollowUp(match, { n: 0, m: scoutGlen })
  assert.deepEqual(match.followUp, { crew: 1, order: boostAlder })
})
