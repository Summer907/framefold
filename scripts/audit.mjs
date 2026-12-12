import { chromium } from 'playwright'
import assert from 'node:assert/strict'
import { mkdir } from 'node:fs/promises'

const folder = process.env.CAPTURES || '.cache/shots'
const url = process.env.URL || 'http://127.0.0.1:5173/'
await mkdir(folder, { recursive: true })
const args = ['--no-sandbox', '--enable-unsafe-swiftshader']
if (process.env.NO_GL) args.push('--disable-webgl')
const b = await chromium.launch({ executablePath: process.env.CHROME, args })
try {
  console.log('browser', b.version())
  const p = await b.newPage({ viewport: { width: 1280, height: 720 } })
  if (process.env.WEBM) {
    await p.addInitScript(() => {
      const native = HTMLMediaElement.prototype.canPlayType
      HTMLMediaElement.prototype.canPlayType = function (type) {
        return type.startsWith('video/mp4') ? '' : native.call(this, type)
      }
    })
  }
  const issues = []
  const sources = new Set()
  p.on('request', (r) => {
    sources.add(new URL(r.url()).pathname.split('/').pop())
    if (/^https?:/.test(r.url()) && new URL(r.url()).origin !== new URL(url).origin)
      issues.push(r.url())
  })
  p.on('pageerror', (err) => issues.push(err.message))
  p.on('console', (m) => {
    if (m.type() === 'error') console.log('console', m.text().slice(0, 140))
  })
  const key = (k) => p.keyboard.press(k)
  const shot = async (name) => {
    await p
      .locator('#pages .page img')
      .evaluateAll((images) => Promise.all(images.map((img) => img.decode())))
    await p.evaluate(() => document.fonts.ready)
    await p.evaluate(() => {
      for (const animation of document.getAnimations()) {
        if (animation.effect.getComputedTiming().endTime < Infinity) animation.finish()
      }
    })
    await p.screenshot({ path: folder + '/' + name + '.png', animations: 'disabled' })
  }
  await p.goto(url, { waitUntil: 'domcontentloaded' })
  await p.waitForSelector('.page')
  await p.waitForFunction(
    () => document.querySelector('#tide').readyState >= 2 || document.querySelector('#tide').error,
  )
  console.log(
    'media',
    await p.evaluate(() => {
      const v = document.querySelector('#tide')
      return [v.readyState, v.error?.message, v.duration, v.videoWidth, v.videoHeight]
    }),
  )
  const theme = await p.locator('html').getAttribute('data-theme')
  if (process.env.WEBM) {
    assert.ok(sources.has(theme + '.webm'))
    assert.equal(
      await p.locator('#tide').evaluate((v) => v.videoWidth),
      ['echo', 'dawn'].includes(theme) ? 1920 : 1600,
    )
  }
  if (['silk', 'stars', 'photon', 'echo', 'dawn'].includes(theme)) {
    await p.waitForFunction(() => document.querySelector('#pages video').currentTime > 0.1)
    const loop = p.locator('#pages video')
    assert.ok(await loop.evaluate((v) => v.loop && v.muted && !v.paused))
    assert.equal(await loop.evaluate((v) => v.duration), 8)
    await key('g')
    assert.ok(await loop.evaluate((v) => v.paused))
    await key('Escape')
    await p.waitForFunction(() => !document.querySelector('#pages video').paused)
    await p.emulateMedia({ reducedMotion: 'reduce' })
    await p.waitForFunction(() => document.querySelector('#pages video').paused)
    await p.emulateMedia({ reducedMotion: 'no-preference' })
    await p.waitForFunction(() => !document.querySelector('#pages video').paused)
  }
  if (!process.env.FILM_ONLY) {
    for (let i = 1; i <= 12; i++) {
      const expected = '#' + i
      assert.equal(await p.evaluate(() => location.hash), expected)
      if (await p.locator('.pending').count()) {
        await shot('p' + i + 'a')
        await key('PageDown')
        assert.equal(await p.evaluate(() => location.hash), expected + '.1')
        await key('PageUp')
        assert.equal(await p.evaluate(() => location.hash), expected)
        await key('ArrowRight')
      }
      await shot('p' + String(i).padStart(2, '0'))
      const bad = await p.evaluate(() => {
        const scene = document.querySelector('#stage').getBoundingClientRect()
        return [
          ...document.querySelectorAll(
            '.page h2,.page article,.page td,.page b,.page p,.page h3,.page .metric',
          ),
        ]
          .filter((el) => {
            const r = el.getBoundingClientRect()
            return (
              r.right > scene.right + 1 || r.bottom > scene.bottom + 1 || r.left < scene.left - 1
            )
          })
          .map((el) => el.textContent)
      })
      if (bad.length) issues.push([i, bad])
      if (i < 12) await key('PageDown')
    }
    await key('g')
    await shot('index')
    await p.locator('.chapter div [data-page="4"]').click()
    assert.equal(await p.evaluate(() => location.hash), '#5')
    await key('End')
    await shot('p13')
    await key('Home')
    await key('4')
    assert.equal(await p.evaluate(() => location.hash), '#11')
    await key('m')
    assert.ok(await p.locator('#tide').evaluate((v) => v.muted))
    await key('m')
    for (const [width, height] of [
      [1920, 1080],
      [1024, 768],
      [390, 844],
      [2560, 1080],
    ]) {
      await p.setViewportSize({ width, height })
      await p.evaluate(
        () => new Promise((done) => requestAnimationFrame(() => requestAnimationFrame(done))),
      )
      const box = await p.locator('#stage').boundingBox()
      assert.ok(
        Math.abs(box.width / box.height - 16 / 9) < 0.001 &&
          box.height <= height + 1 &&
          box.width <= width + 1,
      )
    }
    await p.setViewportSize({ width: 1280, height: 720 })
    console.log('pages, builds, chapter navigation, ratio and mute passed', issues)
  }
  await key('r')
  await p.waitForFunction(() => document.querySelector('#tide').currentTime > 0.04, null, {
    timeout: 8500,
  })
  await p.waitForTimeout(480)
  await p.screenshot({ path: folder + '/opening.png' })
  await key('Space')
  await p.waitForTimeout(250)
  assert.ok(await p.locator('#tide').evaluate((v) => v.paused))
  await key('Space')
  await key('Escape')
  assert.equal(await p.evaluate(() => location.hash), '#13')
  await key('r')
  await key('PageUp')
  assert.equal(await p.evaluate(() => location.hash), '#12')
  await key('PageDown')
  await p.waitForFunction(() => document.querySelector('#tide').currentTime > 0.1)
  if (process.env.PLAY) {
    const samples = {
      dawn: [
        0.15, 0.72, 1.15, 1.45, 1.95, 3.6, 5, 6.5, 8, 10.5, 12, 14, 16.2, 18.6, 20.4, 22, 23.7, 25,
        27.4, 29.2, 31.5, 33.4, 35.8, 38, 39.65, 41.2, 43, 45, 46.32, 47.9, 49.3, 51.7, 53.5, 55.4,
      ],
      echo: [
        0.26, 0.87, 1.5, 2.8, 3.55, 4.55, 5.3, 6.7, 8.1, 9.6, 11.2, 12.7, 14.3, 16.4, 18, 19.5,
        21.3, 23.8, 25.7, 27.2, 29.6, 31.3, 33.6, 35.7, 37.9, 39.4, 40.8, 42.1, 43.6,
      ],
      photon: [
        0.3, 1.25, 2.7, 3.64, 5.9, 7.5, 9.2, 11.1, 13.1, 14.8, 16.6, 18.7, 20.5, 22.8, 24.8, 26.8,
        28.1, 29.2, 30.5, 32.1, 33.4, 34.2, 35.1, 37.25, 38.6, 39.6,
      ],
      stars: [
        0.3, 1.25, 2.7, 4.5, 6.4, 8.7, 10.4, 12.6, 14.2, 15.8, 17.1, 19, 21.7, 23.8, 25.4, 26.9,
        28.1, 29.7, 31.4, 33.3, 34.6, 36.4, 37.8, 39.6,
      ],
      silk: [
        0.3, 1.25, 3.2, 4.8, 6.4, 8.2, 10.3, 12.8, 14.8, 16.5, 18.2, 21.1, 23.4, 24.7, 25.8, 26.7,
        27.9, 29.2, 30.5, 32.3, 33.7, 35.6,
      ],
      cloud: [
        0.15, 0.7, 1.35, 2.1, 4.6, 7.5, 10.1, 12.4, 14.2, 15.6, 18.7, 21.9, 24, 26.2, 29.8, 32,
        35.1,
      ],
      wafer: [
        0.15, 0.7, 1.6, 2.8, 4.2, 6.5, 7.5, 8.9, 11, 13.7, 15.5, 16.7, 19, 22.5, 24.2, 27.6, 30,
        31.9, 33.6, 35.6,
      ],
    }[theme] ?? [0.3, 0.75, 1.35, 2.1, 3.4, 7, 11.5, 16.7, 22.9, 27.5, 31.4]
    for (const t of samples) {
      await p.waitForFunction((t) => document.querySelector('#tide').currentTime >= t, t)
      const at = await p.locator('#tide').evaluate((v) => v.currentTime)
      console.log('shot', t, at.toFixed(3))
      await p.screenshot({ path: folder + '/movie-' + t + '.jpg', quality: 90 })
    }
  } else
    await p.locator('#tide').evaluate((v) => {
      v.currentTime = v.duration - 0.6
    })
  await p.waitForURL((url) => url.hash === '#13', { timeout: 6000 })
  console.log(
    'film quality',
    await p.evaluate(() => {
      let q = document.querySelector('#tide').getVideoPlaybackQuality()
      return [q.droppedVideoFrames, q.totalVideoFrames]
    }),
  )
  assert.deepEqual(issues, [])
  console.log('playback, pause, skip, back, replay and auto-finish passed')
} finally {
  await b.close()
}
