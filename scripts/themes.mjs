import { chromium } from 'playwright'
import assert from 'node:assert/strict'

const url = new URL(process.env.URL || 'http://127.0.0.1:5173/')
url.searchParams.set('style', 'tide')
url.hash = '#3.1'
const browser = await chromium.launch({
  executablePath: process.env.CHROME,
  headless: false,
  args: ['--headless=new', '--no-sandbox', '--disable-webgl'],
})
try {
  const p = await browser.newPage({ viewport: { width: 1280, height: 720 } })
  const key = (k) => p.keyboard.press(k)
  const errors = []
  p.on('pageerror', (e) => errors.push(e.message))
  const ready = async (seconds) =>
    p.waitForFunction((duration) => {
      const v = document.querySelector('#tide')
      return (
        v.readyState === 4 && v.src.startsWith('blob:') && Math.abs(v.duration - duration) < 0.1
      )
    }, seconds)
  const verify = async (theme, hash) => {
    assert.equal(new URL(p.url()).searchParams.get('style') ?? 'dawn', theme)
    assert.equal(new URL(p.url()).hash, hash)
    assert.equal(await p.locator('html').getAttribute('data-theme'), theme)
    assert.equal(await p.locator('#pages .page.daybreak').count(), Number(theme === 'dawn'))
    assert.equal(await p.locator('#pages .page.resonance').count(), Number(theme === 'echo'))
    assert.equal(await p.locator('#pages .page.photonic').count(), Number(theme === 'photon'))
    assert.equal(await p.locator('#pages .page.cosmos').count(), Number(theme === 'stars'))
    assert.equal(await p.locator('#pages .page.silk').count(), Number(theme === 'silk'))
    assert.equal(await p.locator('#pages .page.modular').count(), Number(theme === 'form'))
    assert.equal(await p.locator('#pages .page.landscape').count(), Number(theme === 'cloud'))
    assert.equal(await p.locator('#pages .page.silicon').count(), Number(theme === 'wafer'))
  }
  // Change styles during an incomplete fetch and ensure stale media cannot take over.
  const firstFilm = p.waitForRequest((r) => /tide\.(mp4|webm)$/.test(r.url()))
  await p.goto(url.href, { waitUntil: 'domcontentloaded' })
  await firstFilm
  await key('m')
  await p.locator('button[data-action=theme]').click()
  await verify('form', '#3.1')
  assert.equal(await p.locator('.pending').count(), 0)
  assert.ok(await p.locator('#tide').evaluate((v) => v.muted))
  for (let i = 0; i < 9; i++) await key('t')
  await ready(32)
  await key('t')
  await verify('cloud', '#3.1')
  await ready(36)
  await key('t')
  await verify('wafer', '#3.1')
  await ready(36)
  await p.reload()
  await ready(36)
  await verify('wafer', '#3.1')
  await key('PageUp')
  await key('g')
  await key('t')
  await verify('dawn', '#3')
  await ready(56)
  await key('t')
  await verify('echo', '#3')
  await ready(44)
  assert.ok(await p.locator('#index').isVisible())
  await key('t')
  await verify('photon', '#3')
  await ready(40)
  assert.ok(await p.locator('#index').isVisible())
  await key('t')
  await verify('stars', '#3')
  await ready(40)
  assert.ok(await p.locator('#index').isVisible())
  await key('t')
  await verify('silk', '#3')
  await ready(36)
  assert.ok(await p.locator('#index').isVisible())
  await key('t')
  await verify('tide', '#3')
  assert.ok(await p.locator('#index').isVisible())
  await key('Escape')
  assert.ok(await p.locator('.pending').count())
  await ready(35)
  await key('f')
  await p.waitForFunction(() => !!document.fullscreenElement)
  await key('t')
  await ready(32)
  await key('t')
  await ready(36)
  await p.waitForLoadState('networkidle')
  await p.context().setOffline(true)
  for (const [theme, duration, volume] of [
    ['cloud', 36, 0.57],
    ['wafer', 36, 0.65],
    ['dawn', 56, 0.62],
    ['echo', 44, 0.56],
    ['photon', 40, 0.5],
    ['stars', 40, 0.5],
    ['silk', 36, 0.51],
    ['tide', 35, 0.76],
    ['form', 32, 0.76],
    ['cloud', 36, 0.57],
  ]) {
    if ((await p.locator('html').getAttribute('data-theme')) !== theme) await key('t')
    await ready(duration)
    await key('r')
    await p.waitForFunction(() => document.querySelector('#tide').currentTime > 0.75)
    const gain = await p.locator('#tide').evaluate((video) => video.volume)
    assert.equal(gain, volume)
    await key('t')
    await verify(theme, '#12')
    assert.ok(await p.locator('#cinema').isVisible())
    await key('PageDown')
    await verify(theme, '#13')
    await p.waitForFunction(() => document.querySelector('#pages h1').innerText.trim().length > 0)
    assert.ok(await p.evaluate(() => !!document.fullscreenElement))
  }
  assert.deepEqual(errors, [])
  console.log(
    browser.version(),
    'switch, rapid toggles, restore, builds, menu, mute, fullscreen and nine cached films offline passed',
  )
} finally {
  await browser.close()
}
