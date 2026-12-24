// Run from the repository root with Playwright and its Chromium build.
// npm exec --yes --package=playwright@1.60.0 -- sh -c '
//   playwright install chromium &&
//   NODE_PATH="$(dirname "$(dirname "$(command -v playwright)")")" node --test tests/line-orders.browser.cjs
// '
const assert = require('node:assert/strict')
const { join } = require('node:path')
const { test } = require('node:test')
const { pathToFileURL } = require('node:url')
const { chromium } = require('playwright')

test('Guard mode preserves targeting instructions and reports unavailable follow-ups', async () => {
  const browser = await chromium.launch({
    args: ['--enable-unsafe-swiftshader', '--use-angle=swiftshader'],
  })
  try {
    const context = await browser.newContext({ offline: true })
    const page = await context.newPage()
    await page.goto(pathToFileURL(join(__dirname, '..', 'copper-vale.prototype.html')).href)
    const guard = page.getByRole('button', { name: 'Guard site' })
    const preview = page.locator('#linePreview')
    await guard.click()
    assert.match(await preview.innerText(), /Choose one of your sites to guard/)
    await page.keyboard.press('1')
    assert.equal(await guard.getAttribute('aria-pressed'), 'true')
    assert.match(await preview.innerText(), /Choose one of your sites to guard/)
    await page.evaluate(() => {
      const { game } = lineMode.snapshot()
      const scout = { k: 'scout', i: 28 }
      const boost = { k: 'boost', i: 7 }
      LineGame.submit(game, scout, 0)
      LineGame.submit(game, boost, 0)
      LineGame.submit(game, boost, 1)
      // Let Crew 2 finish boosting Alder one tick before Crew 1 finishes scouting Glen.
      for (const [crew, remaining] of [2, 1].entries()) {
        const job = game.teams[0][crew].job
        job.spent = job.total - remaining
      }
    })
    await page.getByRole('button', { name: 'Start duel →' }).click()
    await page.waitForFunction(() => lineMode.snapshot().game.followUp === null)
    assert.equal(await guard.getAttribute('aria-pressed'), 'true')
    assert.match(await preview.innerText(), /Queued order unavailable/)
  } finally {
    await browser.close()
  }
})
