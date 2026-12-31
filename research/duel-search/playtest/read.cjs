// node read.cjs answers.txt [answers.json ...]
// A text file holds pasted codes, one per line. A JSON file holds an array of saved answers.
const { readFileSync } = require('node:fs')

const REAL = { tern: 'old', moth: 'new' } // must match build.py
const SETS = ['tern', 'moth'], KINDS = ['extend', 'boost', 'cut', 'scout', 'watch']
const need = (ok, why) => { if (!ok) throw Error(why) }

function decode(line) {
  const code = line.match(/CV1([A-Za-z0-9_-]+)/)?.[1]
  need(code, 'no code on this line')
  let data
  try { data = JSON.parse(Buffer.from(code, 'base64url').toString('utf8')) } catch { throw Error('the code is cut short or changed') }
  need(Array.isArray(data) && data.length === 13 && data[0] === 1, 'unknown code format')
  const [, build, id, a, first, prefer, strength, changed, comment, restarts, skipped, dropped, rows] = data
  need([0, 1].includes(a) && [0, 1].includes(first) && Array.isArray(rows), 'bad order or matches')
  const matches = rows.map((r) => {
    const [side, style, seed, west, east, halfWest, halfEast, ticks, seconds, extend, boost, cut, scout, guard, hits, blocked, rivalHits, rivalBlocked, moves] = r
    const orders = moves ? moves.split('.').map((s) => {
      const n = parseInt(s, 36), rest = Math.floor(n / 64)
      return { t: Math.floor(rest / 5), k: KINDS[rest % 5], i: n % 64 }
    }) : []
    return { side, set: SETS[side ? 1 - a : a], style, seed, west, east, halfWest, halfEast, ticks, seconds, extend, boost, cut, scout, guard, hits, blocked, rivalHits, rivalBlocked, orders }
  })
  return { build, id, setA: SETS[a], setB: SETS[1 - a], first: 'AB'[first], prefer, strength, changed, comment, restarts, skipped, dropped, matches }
}

function check(d) {
  need(d && typeof d === 'object', 'not an answer')
  need(typeof d.id === 'string' && /^[a-z0-9]{10}$/.test(d.id), 'bad id')
  need(typeof d.build === 'string' && d.build, 'no build')
  need(REAL[d.setA] && REAL[d.setB] && d.setA !== d.setB, 'bad version labels')
  need(['A', 'B'].includes(d.first), 'bad order')
  need(['A', 'B', 'none'].includes(d.prefer), 'no preference')
  need(d.prefer === 'none' ? d.strength === null : ['little', 'clear'].includes(d.strength), 'bad strength')
  need(['A', 'B', 'same'].includes(d.changed), 'no answer on changing plans')
  need(Array.isArray(d.matches), 'no matches')
  for (const m of d.matches) {
    need([0, 1].includes(m.side) && m.set === (m.side ? d.setB : d.setA), 'a match is filed under the wrong version')
    for (const k of ['west', 'east', 'ticks', 'seconds']) need(Number.isFinite(m[k]) && m[k] >= 0, 'bad ' + k)
    need(m.ticks <= 1000, 'bad match length')
    if (m.ticks === 1000) need(Number.isFinite(m.halfWest) && Number.isFinite(m.halfEast), 'no half-time score')
  }
  for (const side of [0, 1]) need(d.matches.some((m) => m.side === side && m.ticks === 1000), 'no finished match of Version ' + 'AB'[side])
  return d
}

function load(files) {
  const good = new Map(), bad = []
  let copies = 0
  for (const file of files) {
    const text = readFileSync(file, 'utf8').trim()
    const items = text.startsWith('[')
      ? JSON.parse(text).map((d, i) => [file + ' item ' + (i + 1), () => d.data ?? d])
      : text.split('\n').flatMap((line, i) => (line.trim() ? [[file + ' line ' + (i + 1), () => decode(line)]] : []))
    for (const [where, get] of items)
      try {
        const d = check(get())
        // The same person can arrive as a code and as a saved answer. The later one wins.
        if (good.has(d.id)) copies++
        good.set(d.id, d)
      } catch (error) {
        bad.push(where + ': ' + error.message)
      }
  }
  return { answers: [...good.values()], bad, copies }
}

// Chance of a split at least this lopsided if people chose by coin flip.
function binomial(k, n) {
  if (!n) return 1
  let p = 0.5 ** n
  const all = [p]
  for (let i = 1; i <= n; i++) all.push((p *= (n - i + 1) / i))
  return Math.min(1, all.filter((x) => x <= all[k] * (1 + 1e-9)).reduce((a, b) => a + b))
}

function report(build, answers) {
  const out = []
  const pct = (a, b) => (b ? Math.round((100 * a) / b) + '%' : '-')
  const real = (d, label) => (label === 'A' ? REAL[d.setA] : label === 'B' ? REAL[d.setB] : null)
  const chose = (who) => answers.filter((d) => real(d, d.prefer) === who)
  const [fresh, old] = [chose('new'), chose('old')], n = fresh.length + old.length
  out.push(`Build ${build}: ${answers.length} testers`)
  out.push(`  Prefer new ${fresh.length} (clearly ${fresh.filter((d) => d.strength === 'clear').length}), old ${old.length} (clearly ${old.filter((d) => d.strength === 'clear').length}), no difference ${answers.length - n}`)
  out.push(`  New chosen by ${pct(fresh.length, n)} of the ${n} with a preference. Exact two-sided p = ${binomial(fresh.length, n).toFixed(4)}`)
  for (const who of ['new', 'old']) {
    const group = answers.filter((d) => real(d, d.first) === who)
    const count = (w) => group.filter((d) => real(d, d.prefer) === w).length
    out.push(`  Played ${who} first (${group.length}): new ${count('new')}, old ${count('old')}, no difference ${count(null)}`)
  }
  const label = (l) => answers.filter((d) => d.prefer === l).length
  out.push(`  By label: A ${label('A')}, B ${label('B')}. New was Version A for ${answers.filter((d) => REAL[d.setA] === 'new').length} of ${answers.length}`)
  const changed = (w) => answers.filter((d) => real(d, d.changed) === w).length
  out.push(`  Changed plan more often in: new ${changed('new')}, old ${changed('old')}, same ${changed(null)}`)
  for (const who of ['new', 'old']) {
    const all = answers.flatMap((d) => d.matches.filter((m) => REAL[m.set] === who)), full = all.filter((m) => m.ticks === 1000)
    const wins = full.filter((m) => m.west > m.east).length
    const behind = full.filter((m) => (m.halfWest - m.halfEast) * (m.west - m.east) < 0).length
    const mean = (f) => (full.length ? (full.reduce((a, m) => a + f(m), 0) / full.length).toFixed(0) : '-')
    const side = (d) => (REAL[d.setA] === who ? 0 : 1)
    out.push(`  ${who}: ${full.length} finished matches, ${all.length - full.length} left early, ${answers.reduce((a, d) => a + (d.restarts?.[side(d)] ?? 0), 0)} restarts`)
    out.push(`    player won ${pct(wins, full.length)}, comebacks (behind at half time, still won) ${pct(behind, full.length)}`)
    out.push(`    mean length ${mean((m) => m.ticks / 10)}s on the clock, ${mean((m) => m.seconds)}s with pauses`)
  }
  const short = answers.filter((d) => [0, 1].some((s) => d.matches.filter((m) => m.side === s && m.ticks === 1000).length < 2)).length
  if (short) out.push(`  ${short} testers finished fewer than two matches of a version (counted above)`)
  // JSON.stringify keeps odd characters in a comment from reaching the terminal.
  for (const d of answers) if (d.comment) out.push(`  "${JSON.stringify(String(d.comment)).slice(1, -1)}" (prefers ${real(d, d.prefer) ?? 'neither'})`)
  return out.join('\n')
}

module.exports = { decode, check, load, binomial, report, REAL }
if (require.main === module) {
  const files = process.argv.slice(2)
  if (!files.length) {
    console.error('usage: node read.cjs answers.txt [answers.json ...]')
    process.exit(1)
  }
  const { answers, bad, copies } = load(files)
  for (const build of new Set(answers.map((d) => d.build))) console.log(report(build, answers.filter((d) => d.build === build)))
  if (!answers.length) console.log('No valid answers')
  if (new Set(answers.map((d) => d.build)).size > 1) console.log('Different builds compared different games, so they are reported apart.')
  if (copies) console.log(copies + ' repeated answers merged')
  for (const line of bad) console.log('Skipped ' + line)
}
