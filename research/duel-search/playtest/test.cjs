// BUG TEST ONLY. Drives the real page with made-up answers. Nothing here is a result.
const { chromium } = require('playwright'), http = require('http'), fs = require('fs'), path = require('path'), assert = require('assert')
const { decode, check, load, binomial, report } = require('./read.cjs')
const shots = __dirname + '/shots/'; fs.mkdirSync(shots, { recursive: true })
const [W, H] = (process.argv[2] || '1280x900').split('x').map(Number)
const runs = +(process.argv[3] || 2)
const server = http.createServer((q, r) => fs.readFile(path.join(__dirname, 'out', q.url === '/' ? 'index.html' : path.basename(q.url)), (e, b) => { r.writeHead(e ? 404 : 200, { 'content-type': 'text/html' }); r.end(b) }))
;(async () => {
  await new Promise((r) => server.listen(0, r))
  const url = 'http://localhost:' + server.address().port + '/'
  const browser = await chromium.launch({ args: ['--enable-unsafe-swiftshader', '--use-angle=swiftshader'] })
  const codes = [], docs = []
  for (let run = 0; run < runs; run++) {
    const context = await browser.newContext({ viewport: { width: W, height: H }, hasTouch: W < 500, isMobile: W < 500 })
    const page = await context.newPage(), errors = []
    page.on('pageerror', (e) => errors.push(e.message))
    page.on('console', (m) => m.type() === 'error' && !/favicon|404/.test(m.text()) && errors.push(m.text()))
    // Fix the coin flips: run 0 has old as A and A first, run 1 new as A and B first.
    const a = W < 500 ? 1 - (run % 2) : run % 2 // both label assignments, both orders
    await page.addInitScript(({ run, a, db }) => {
      if (window !== top) return
      const real = Math.random; let n = 0
      Math.random = () => { const fixed = n === 10 ? a : n === 11 ? run : null; n++; return fixed === null ? real() : fixed ? 0.9 : 0.1 }
      if (db) window.claude = { use: async (name) => name === 'db' ? { doc: (p) => ({ set: async (d) => { window.saved = [p, JSON.parse(JSON.stringify(d))] } }) } : { id: async () => 'u' + run } }
    }, { run: run % 2, a, db: run % 2 === 1 })
    if (process.env.SLOW) await page.route(url, async (route) => { const res = await route.fetch(), body = await res.text(); assert.ok(body.includes('    between(left ? side : -1)\n')); await route.fulfill({ response: res, body: body.replace('    between(left ? side : -1)\n', '    setTimeout(() => between(left ? side : -1), 700)\n') }) })
    await page.goto(url)
    const shot = (n) => page.screenshot({ path: `${shots}${W}-${run}-${n}.png` })
    const wide = async () => assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth), 'sideways scroll')
    const words = () => page.evaluate(() => document.title + ' ' + location.href + ' ' + document.body.innerText)
    const secret = /tern|moth|classic|raider|prospector|breaker|nightjar|warden|old rules|new rules|today|nell/i
    const small = () => page.evaluate(() => [...document.querySelectorAll('main *')].filter((e) => e.offsetParent && [...e.childNodes].some((c) => c.nodeType === 3 && c.data.trim()) && parseFloat(getComputedStyle(e).fontSize) < 13).length)
    if (run === 0) await shot('0-intro')
    await wide(); assert.doesNotMatch(await words(), secret); assert.equal(await small(), 0)
    await page.click('#begin')
    const labels = [], sets = [], styles = []
    const total = run === 0 ? 4 : 5
    for (let n = 0; n < total; n++) {
      await wide(); assert.doesNotMatch(await words(), secret); assert.equal(await small(), 0)
      if (n < 2 && run === 0) await shot(`1-next${n}`)
      assert.equal(await page.locator('#how').isVisible(), n === 0)
      if (n < 4) { labels.push(await page.locator('#turn').innerText()); await page.getByRole('button', { name: 'Start match' }).click() }
      else { await shot('4-more'); await page.getByRole('button', { name: 'Play Version A again' }).click() }
      await page.waitForSelector('body.running', { state: 'attached', timeout: 40000 })
      const game = page.frames().find((f) => /game\.html$/.test(f.url()))
      const box = await page.locator('#game').boundingBox()
      assert.deepEqual([box.x, box.y, box.width, box.height], [0, 0, W, H])
      const text = () => game.evaluate(() => document.title + ' ' + document.body.innerText + [...document.querySelectorAll('[title],[aria-label]')].filter((e) => e.offsetParent).map((e) => e.title + e.ariaLabel).join())
      assert.doesNotMatch(await text(), secret); assert.doesNotMatch(await text(), /New match|Tutorial|Learn with/)
      { const seen = await game.locator('h1').innerText(), want = n < 4 ? labels[n] : 'Version A'; if (seen !== want) { await shot('fail'); console.log('n', n, { seen, want }, labels, await page.evaluate(() => document.body.className + ' ' + sessionStorage[Object.keys(sessionStorage)[0]]), await game.locator('h1').innerText()) } assert.equal(seen, want) }
      assert.match(await text(), /East · Rival/); assert.match(await text(), /Start duel/)
      const g = await game.evaluate(() => { const g = lineMode.snapshot().game; return [g.rules, g.style, g.t] })
      sets.push(g[0]); styles.push(g[1]); assert.equal(g[2], 0)
      if (run === 0 && n < 2) await shot(`2-ready${n}`)
      if (run === 0 && n === 1) { // leave one early, then try it again
        await game.locator('#lineTargets [aria-label="Boost Alder"]').click({ force: true })
        await page.waitForTimeout(600)
        await game.getByRole('button', { name: 'Leave match' }).click()
        await page.waitForSelector('body:not(.playing)'); await shot('3-left')
        await page.getByRole('button', { name: 'Try that match again' }).click()
        await page.waitForSelector('body.running', { state: 'attached' })
      }
      await game.locator('#lineTargets [aria-label="Boost Alder"]').click({ force: true })
      await game.locator('#lineTargets [aria-label="Extend to Elm"]').click({ force: true })
      // Speed up time and have the test play a few orders for West.
      await game.evaluate(() => {
        const g = lineMode.snapshot().game
        while (g.t < 990) {
          LineGame.tick(g)
          for (let c = 0; c < 2; c++) if (!g.teams[0][c].job && g.t % 7 === 0) {
            const l = LineGame.read(g, 0).legal, m = l.find((m) => m.k === 'cut' && !LineGame.guard(g, 1, m.i)) || l.find((m) => m.k === 'boost') || l.find((m) => m.k === 'extend')
            if (m) LineGame.dispatch(g, 0, c, m)
          }
        }
      })
      await game.getByRole('button', { name: 'Continue →' }).waitFor({ timeout: 20000 })
      assert.doesNotMatch(await text(), secret)
      if (run === 0 && n === 0) await shot('2-over')
      await game.getByRole('button', { name: 'Continue →' }).click()
      await page.waitForSelector('body:not(.playing)')
      if (run === 0 && n === 2) { await page.reload(); await page.waitForSelector('#next', { state: 'visible' }) }
    }
    assert.deepEqual(labels, run % 2 ? ['Version B', 'Version A', 'Version B', 'Version A'] : ['Version A', 'Version B', 'Version A', 'Version B'])
    assert.equal(sets[0], sets[2]); assert.equal(sets[1], sets[3]); assert.notEqual(sets[0], sets[1])
    assert.equal(styles[0], styles[1]); assert.equal(styles[2], styles[3]); assert.notEqual(styles[0], styles[2])
    if (run === 0) await shot('4-compare')
    await page.getByRole('button', { name: 'Answer the questions' }).click()
    await page.getByRole('button', { name: 'Finish' }).click()
    assert.match(await page.locator('#oops').innerText(), /still needs/)
    await page.getByText('Version A', { exact: true }).first().click()
    await page.getByText('Clearly').click()
    await page.locator('#form fieldset').nth(2).getByText('Version B').click()
    const note = run ? '“Bug test” – ' + '🙂'.repeat(90) : 'BUG TEST, not an answer'
    await page.fill('#comment', note); await wide(); assert.equal(await small(), 0); await shot('5-ask')
    if (run === 0) { await page.reload(); assert.equal(await page.inputValue('#comment'), note); assert.ok(await page.isChecked('#strengthC')) }
    await page.getByRole('button', { name: 'Finish' }).click()
    await page.waitForSelector('#end', { state: 'visible' }); await page.waitForTimeout(200); await wide(); assert.doesNotMatch(await words(), secret); await shot('6-end')
    const code = await page.inputValue('#code')
    assert.ok(code.length < 1500); console.log(`${W} run ${run}: code ${code.length} characters`)
    const back = check(decode(code)), expect = sets[labels.indexOf('Version A')]
    assert.equal(back.setA, expect); assert.equal(back.setA, a ? 'moth' : 'tern'); assert.equal(back.first, run % 2 ? 'B' : 'A')
    assert.equal(back.matches.length + (back.dropped || 0), 5)
    assert.deepEqual([back.prefer, back.strength, back.changed], ['A', 'clear', 'B'])
    if (run % 2) {
      assert.match(await page.locator('#saved').innerText(), /saved/); assert.equal(await page.locator('#code').isVisible(), false)
      const [where, doc] = await page.evaluate(() => window.saved)
      assert.equal(where, 'answers/u1'); check(doc); assert.equal(doc.setA, back.setA); assert.equal(doc.comment, note); docs.push(doc)
      assert.deepEqual(doc.matches[0].orders.length, 12); assert.ok(doc.matches[0].extend + doc.matches[0].boost >= 5)
      doc.matches.forEach((m, i) => { for (const k of ['west', 'east', 'halfWest', 'halfEast', 'hits', 'blocked', 'guard']) if (back.matches[i]) assert.equal(back.matches[i][k], m[k]) })
    } else {
      assert.match(await page.locator('#saved').innerText(), /Send this code/); assert.equal(back.comment, note)
      assert.deepEqual(back.restarts, [0, 1]); assert.ok(back.matches[1].ticks < 1000); assert.equal(back.matches[0].orders.length, Math.min(12, ['extend', 'boost', 'cut', 'scout', 'guard'].reduce((n, k) => n + back.matches[0][k], 0)), JSON.stringify(back.matches[0])); assert.equal(back.matches[0].orders[0].k, 'boost')
      await page.click('#copy'); await page.waitForFunction(() => document.getElementById('copied').textContent, null, { timeout: 5000 }); assert.match(await page.locator('#copied').innerText(), /Copied|selected/)
    }
    codes.push(code); assert.deepEqual(errors, []); await context.close()
  }
  await browser.close(); server.close()
  // The reader: a code and a saved copy of the same person merge; damaged codes are refused.
  const dir = fs.mkdtempSync(require('os').tmpdir() + '/bugtest-')
  fs.writeFileSync(dir + '/codes.txt', codes.join('\n') + '\nhi there\n' + codes[0].slice(0, 300) + '\n')
  fs.writeFileSync(dir + '/docs.json', JSON.stringify(docs.map((data, i) => ({ id: 'u' + i, data }))))
  const r = load([dir + '/codes.txt', dir + '/docs.json'])
  assert.equal(r.answers.length, runs); assert.equal(r.copies, docs.length); assert.equal(r.bad.length, 2)
  const text = report('BUG TEST', r.answers); assert.match(text, /Prefer new 1 \(clearly 1\), old 1 \(clearly 1\)/)
  assert.ok(Math.abs(binomial(20, 28) - 0.0357) < 0.0002); assert.equal(binomial(5, 10), 1); assert.ok(Math.abs(binomial(0, 5) - 0.0625) < 1e-9)
  console.log('BUG TEST OUTPUT, NOT RESULTS\n' + text); console.log(r.bad.map((b) => b.replace(dir, '')).join('\n'))
})().catch((e) => { console.error(e); process.exit(1) })
