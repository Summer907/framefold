// This smoke test also runs straight from a source-only checkout.
import { chromium } from 'playwright'
import { mkdir } from 'node:fs/promises'
import assert from 'node:assert/strict'

const base = new URL(process.env.URL || 'http://127.0.0.1:5173/')
const captures = process.env.CAPTURES
const themes = ['dawn', 'echo', 'photon', 'stars', 'silk', 'tide', 'form', 'cloud', 'wafer']
const errors = []
if (captures) await mkdir(captures, { recursive: true })
const browser = await chromium.launch({
  executablePath: process.env.CHROME,
  args: ['--no-sandbox', '--disable-webgl', '--disable-ipc-flooding-protection'],
})
try {
  const page = await browser.newPage({
    viewport: { width: 1280, height: 720 },
    reducedMotion: 'reduce',
  })
  page.setDefaultTimeout(30000)
  page.on('pageerror', (e) => errors.push(e.message))
  page.on('response', (r) => {
    if (r.status() >= 400) errors.push(r.url())
  })
  page.on('request', (r) => {
    const u = new URL(r.url())
    if (u.protocol.startsWith('http') && u.origin !== base.origin) errors.push(u.href)
  })
  await page.goto(base.href)
  await page.addStyleTag({ content: '#controls { visibility: hidden !important }' })
  for (const theme of themes) {
    assert.equal(await page.locator('html').getAttribute('data-theme'), theme)
    let steps = 0
    for (let n = 1; n <= 13; n++) {
      assert.equal(await page.evaluate(() => location.hash), '#' + n)
      if (await page.locator('#pages .pending').count()) {
        await page.keyboard.press('ArrowRight')
        steps++
        assert.equal(await page.evaluate(() => location.hash), '#' + n + '.1')
      }
      await page.evaluate(async () => {
        await Promise.all([...document.querySelectorAll('#pages .page img')].map((i) => i.decode()))
        await document.fonts.ready
        for (const a of document.getAnimations())
          if (Number.isFinite(a.effect.getComputedTiming().endTime)) a.finish()
      })
      const bad = await page.evaluate(() => {
        const box = document.querySelector('#stage').getBoundingClientRect()
        return [
          ...document.querySelectorAll(
            '#pages h1, #pages h2, #pages p, #pages h3, #pages article, #pages td, #pages th, #pages strong, #pages time',
          ),
        ]
          .filter((el) => {
            const r = el.getBoundingClientRect()
            return (
              r.right > box.right + 1 ||
              r.left < box.left - 1 ||
              r.bottom > box.bottom + 1 ||
              r.top < box.top - 1
            )
          })
          .map((el) => el.textContent.slice(0, 55))
      })
      if (bad.length) errors.push([theme, n, bad])
      if (captures && (process.env.ALL_PAGES || n === 1 || theme === 'dawn')) {
        await page.screenshot({
          path: captures + '/' + theme + '-' + String(n).padStart(2, '0') + '.jpg',
          quality: 94,
        })
      }
      if (n === 12 && (await page.locator('#controls button[data-action="mute"]').count())) {
        await page.keyboard.press('End')
      } else if (n < 13) await page.keyboard.press('ArrowRight')
    }
    assert.equal(steps, 8)
    console.log(theme, '13 pages', steps, 'reveals')
    await page.keyboard.press('Home')
    await page.keyboard.press('t')
  }
  assert.deepEqual(errors, [])
} finally {
  await browser.close()
}
