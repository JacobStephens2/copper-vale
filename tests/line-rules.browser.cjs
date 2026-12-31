// Run from the repository root like line-orders.browser.cjs.
const assert = require('node:assert/strict')
const { join } = require('node:path')
const { test } = require('node:test')
const { pathToFileURL } = require('node:url')
const { chromium } = require('playwright')

const url = pathToFileURL(join(__dirname, '..', 'copper-vale.prototype.html')).href
const pay = Array(29).fill(0)
Object.assign(pay, { 6: 4, 7: 5, 22: 4, 21: 5 })
const trial = {
  name: 'Quick hands',
  offered: true,
  work: { extend: 31, boost: 25, scout: 10, cut: 15, reset: 70 },
  leg: 12,
  outage: 90,
  boost: 3,
  scan: 60,
  charges: 2,
  stall: 40,
  pay,
}

test('The page shows the numbers of the rules in play and switches between sets', async () => {
  const browser = await chromium.launch({
    args: ['--enable-unsafe-swiftshader', '--use-angle=swiftshader'],
  })
  try {
    const context = await browser.newContext({ offline: true })
    const page = await context.newPage()
    const errors = []
    page.on('pageerror', (e) => errors.push(e.message))
    const text = (selector) => page.locator(selector).innerText()
    const rules = () => page.evaluate(() => lineMode.snapshot().game.rules)
    const button = (name) => page.getByRole('button', { name })
    const order = (name) => page.locator('#lineTargets').getByRole('button', { name, exact: true })

    // Only classic exists, so there is nothing to choose.
    await page.goto(url)
    assert.equal(await rules(), 'classic')
    assert.equal(await text('#lineRate'), '+2/s · Charged')
    await order('Boost Alder').hover()
    assert.match(await text('#linePreview'), /4\.4s work\. \+2\/s and refill your charge\./)
    await button('New match').click()
    assert.equal(await page.locator('#ruleSet').count(), 0)

    // A link to other rules replaces the match this tab saved.
    await page.addInitScript((set) => {
      window.COPPER_VALE_RULES = { trial: set }
    }, trial)
    await page.goto(url + '?rules=trial')
    assert.equal(await rules(), 'trial')
    assert.equal(await text('#lineRate'), '+5/s · ⚡ 1 of 2')
    await order('Boost Alder').hover()
    assert.match(await text('#linePreview'), /2\.5s work\. \+3\/s and one more charge\. You hold 1 of 2\./)
    await order('Extend to Elm').hover()
    assert.match(await text('#linePreview'), /1\.2s travel \+ 3\.1s work\. \+4\/s/)
    await order('Scout Ash').hover()
    assert.match(await text('#linePreview'), /for 6s/)
    await button('How to play').click()
    const help = await text('#lineRules')
    for (const words of [/every 1\.2s/, /in 3\.1s/, /2\.5s for \+3\/s/, /hold 2\./, /power for 9s after 1\.5s/, /for 7s\. The blocked crew loses 4s too/])
      assert.match(help, words)
    await button('Back to the valley').click()

    // A reload keeps the match. Nell teaches classic and hands it back.
    await page.evaluate(() => {
      const { game } = lineMode.snapshot()
      for (let i = 0; i < 30; i++) LineGame.tick(game)
    })
    await page.reload()
    assert.deepEqual(await page.evaluate(() => [lineMode.snapshot().game.t, lineMode.rules()]), [30, 'trial'])
    await button('Learn with Nell').click()
    assert.equal(await rules(), 'classic')
    assert.match(await text('#lineInfo'), /classic rules/i)
    await button('Exit tutorial').click()
    assert.equal(await rules(), 'trial')

    await button('New match').click()
    await page.selectOption('#mode', 'live')
    assert.equal(await page.locator('#ruleSet').isVisible(), false)
    await page.selectOption('#mode', 'lines')
    await page.selectOption('#ruleSet', 'classic')
    await button('Start a new duel').click()
    assert.equal(await rules(), 'classic')
    assert.equal(await text('#lineRate'), '+2/s · Charged')
    await page.reload()
    assert.equal(await rules(), 'classic')
    assert.deepEqual(errors, [])
  } finally {
    await browser.close()
  }
})

test('Guard pay, captured charges and a rule set’s own rivals show on the page', async () => {
  const browser = await chromium.launch({
    args: ['--enable-unsafe-swiftshader', '--use-angle=swiftshader'],
  })
  try {
    const page = await (await browser.newContext({ offline: true })).newPage()
    const errors = []
    page.on('pageerror', (e) => errors.push(e.message))
    const text = (selector) => page.locator(selector).innerText()
    const button = (name) => page.getByRole('button', { name })
    const rivals = ['Grower', 'Raider', 'Striker', 'Watcher'].map((name) => ({
      name,
      habit: name + ' habit.',
      site: 2, extend: 1, reach: 0, loop: 1, boost: 2, recharge: 1, cut: 0, cutLoad: 1, cutStart: 101,
      cutEnd: 100, scout: -9, guardThreat: 3, guardRisk: 1, guardStart: 0, travel: 0.05, border: 0,
      lateGrow: 0, cutLoop: 0, post: 1,
    }))
    await page.addInitScript((set) => {
      window.COPPER_VALE_RULES = { posts: set }
    }, { name: 'Posts', offered: true, guardPay: 2, capture: true, charges: 2, rivals })
    await page.goto(url)
    assert.equal(await page.locator('.guardPay').count(), 0)

    await button('New match').click()
    const names = () => page.locator('#rival option').allInnerTexts()
    assert.deepEqual(await names(), ['Prospector', 'Engineer', 'Breaker'])
    await page.selectOption('#ruleSet', 'posts')
    assert.deepEqual(await names(), ['Grower', 'Raider', 'Striker', 'Watcher'])
    await page.selectOption('#rival', '3')
    assert.equal(await text('#habit'), 'Watcher habit.')
    // The other modes keep the usual three.
    await page.selectOption('#mode', 'command')
    assert.deepEqual(await names(), ['Prospector', 'Engineer', 'Breaker'])
    await page.selectOption('#mode', 'lines')
    await page.selectOption('#rival', '3')
    await button('Start a new duel').click()
    assert.match(await text('#lineEastName'), /East · Watcher/)
    assert.equal(await page.evaluate(() => lineMode.snapshot().game.style), 3)

    // Alder pays two and its guard adds two.
    assert.match(await text('#lineRate'), /^\+4\/s/)
    assert.equal(await text('#lineTargets [data-site="7"] .guardPay'), '+2')
    assert.match(await text('#crewSelect0'), /Guarding · \+2\/s/)
    assert.match(await text('#crewSelect1'), /Guarding adjacent lines/)
    const order = (name) => page.locator('#lineTargets').getByRole('button', { name, exact: true })
    await order('Extend to High Mill').hover()
    assert.match(
      await text('#linePreview'),
      /\+4\/s while connected\. \+2\/s more while a crew stays\. Crew 1 stops guarding Alder and earning its \+2\/s\./,
    )
    await button('Guard site').click()
    assert.match(await text('#linePreview'), /earn \+2\/s while a crew stays/)
    await order('Guard Pine').hover()
    assert.doesNotMatch(await text('#linePreview'), /\+2\/s while/)
    await order('Guard Alder').hover()
    assert.match(await text('#linePreview'), /A crew already earns \+2\/s here.*A block wins you a charge/s)
    await button('How to play').click()
    assert.match(await text('#lineRules'), /Each block wins the guard’s company a charge\. A lit town or mill pays \+2\/s more/)
    await button('Back to the valley').click()

    // The fourth rival survives a reload, and classic falls back to one of its three.
    await page.reload()
    assert.match(await text('#lineEastName'), /East · Watcher/)
    await button('New match').click()
    assert.equal(await page.locator('#rival').inputValue(), '3')
    await page.selectOption('#ruleSet', 'classic')
    assert.deepEqual(await names(), ['Prospector', 'Engineer', 'Breaker'])
    await button('Start a new duel').click()
    assert.match(await text('#lineEastName'), /East · Prospector/)
    assert.equal(await page.locator('.guardPay').count(), 0)
    assert.deepEqual(errors, [])
  } finally {
    await browser.close()
  }
})
