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

test('Guard mode shows why an unavailable follow-up cleared', async () => {
  const browser = await chromium.launch({
    args: ['--enable-unsafe-swiftshader', '--use-angle=swiftshader'],
  })
  try {
    const context = await browser.newContext({ offline: true })
    const page = await context.newPage()
    await page.goto(pathToFileURL(join(__dirname, '..', 'copper-vale.prototype.html')).href)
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
    const guard = page.getByRole('button', { name: 'Guard site' })
    await guard.click()
    await page.getByRole('button', { name: 'Start duel →' }).click()
    await page.waitForFunction(() => lineMode.snapshot().game.followUp === null)
    assert.equal(await guard.getAttribute('aria-pressed'), 'true')
    assert.match(await page.locator('#linePreview').innerText(), /Queued order unavailable/)
  } finally {
    await browser.close()
  }
})
