// Exercise presentation-to-film transitions using the same keys as the viewer.
import { chromium } from 'playwright'
import { pathToFileURL } from 'node:url'
import { resolve } from 'node:path'
import assert from 'node:assert/strict'

const base = new URL(process.env.URL || pathToFileURL(resolve('release/framefold/index.html')))
const expected = {
  dawn: 56,
  echo: 44,
  photon: 40,
  stars: 40,
  silk: 36,
  tide: 35,
  form: 32,
  cloud: 36,
  wafer: 36,
}
const browser = await chromium.launch({
  executablePath: process.env.CHROME,
  args: ['--no-sandbox', '--disable-webgl'],
})
try {
  const page = await browser.newPage({ viewport: { width: 1280, height: 720 } })
  const errors = []
  page.on('pageerror', (e) => errors.push(e.message))
  page.on('request', (r) => {
    const u = new URL(r.url())
    if (u.protocol.startsWith('http') && u.origin !== base.origin) errors.push(u.href)
  })
  const key = (k) => page.keyboard.press(k)
  const waitPlaying = () =>
    page.waitForFunction(() => {
      const v = document.querySelector('#tide')
      return !document.querySelector('#cinema').hidden && !v.paused && v.currentTime > 0.12
    })
  await page.goto(base.href)
  for (const [name, seconds] of Object.entries(expected)) {
    assert.equal(await page.locator('html').getAttribute('data-theme'), name)
    if (await page.locator('#pages video').count()) {
      await page.waitForFunction(() => document.querySelector('#pages video').currentTime > 0)
    }
    await key('r')
    await waitPlaying()
    await key('Space')
    const stats = await page
      .locator('#tide')
      .evaluate((v) => [v.paused, v.duration, v.videoWidth, v.videoHeight])
    assert.equal(stats[0], true)
    assert.ok(Math.abs(stats[1] - seconds) < 0.1)
    assert.ok(stats[2] > 0 && stats[3] > 0)
    await page.locator('#tide').evaluate((v) => {
      v.currentTime = v.duration - 0.45
    })
    await key('Space')
    await page.waitForFunction(
      () => location.hash === '#13' && document.querySelector('#cinema').hidden,
    )
    assert.equal(await page.locator('#tide').evaluate((v) => v.error?.message || ''), '')
    console.log(name, stats[1].toFixed(2) + 's', stats.slice(2).join('x'), 'OK')
    await key('Home')
    await key('t')
  }
  assert.deepEqual(errors, [])
} finally {
  await browser.close()
}
