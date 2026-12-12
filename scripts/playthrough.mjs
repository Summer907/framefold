// Measure a normal presentation without the extra load of capturing frames.
import { chromium } from 'playwright'
import assert from 'node:assert/strict'
import { mkdir } from 'node:fs/promises'

const url = new URL(process.env.URL || 'http://127.0.0.1:5173/')
url.hash = '12'
const browser = await chromium.launch({
  executablePath: process.env.CHROME,
  args: ['--no-sandbox', '--disable-webgl'],
})
try {
  const page = await browser.newPage({ viewport: { width: 1920, height: 1080 } })
  const sources = new Set()
  page.on('request', (r) => sources.add(new URL(r.url()).pathname.split('/').pop()))
  if (process.env.WEBM) {
    await page.addInitScript(() => {
      const native = HTMLMediaElement.prototype.canPlayType
      HTMLMediaElement.prototype.canPlayType = function (mime) {
        return mime.startsWith('video/mp4') ? '' : native.call(this, mime)
      }
    })
  }
  await page.goto(url.href)
  await page.waitForFunction(() => document.querySelector('#tide').readyState === 4)
  const video = page.locator('#tide')
  const duration = await video.evaluate((v) => v.duration)
  await page.keyboard.press('ArrowRight')
  await page.waitForFunction(() => document.querySelector('#tide').currentTime > 0.2)
  await page.waitForURL((u) => u.hash === '#13', { timeout: duration * 1000 + 12000 })
  const stats = await video.evaluate((v) => {
    const q = v.getVideoPlaybackQuality()
    return {
      theme: document.documentElement.dataset.theme,
      width: v.videoWidth,
      duration: v.duration,
      ended: v.ended,
      error: v.error?.message,
      total: q.totalVideoFrames,
      dropped: q.droppedVideoFrames,
    }
  })
  console.log(stats)
  if (process.env.WEBM) {
    assert.ok(sources.has(stats.theme + '.webm'))
    assert.equal(stats.width, ['echo', 'dawn'].includes(stats.theme) ? 1920 : 1600)
  }
  assert.ok(stats.ended && !stats.error && stats.total > 0)
  if (process.env.CAPTURES) {
    await mkdir(process.env.CAPTURES, { recursive: true })
    await page.waitForTimeout(1500)
    await page.screenshot({ path: process.env.CAPTURES + '/finale.png' })
  }
} finally {
  await browser.close()
}
