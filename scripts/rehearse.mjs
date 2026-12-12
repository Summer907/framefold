import { chromium } from 'playwright'
import assert from 'node:assert/strict'
import { mkdir } from 'node:fs/promises'
const base = new URL(process.env.URL || 'http://127.0.0.1:5173/')
base.searchParams.set('style', 'tide')
const url = base.href
const folder = process.env.CAPTURES || '.cache/rehearsal'
await mkdir(folder, { recursive: true })
for (const mode of ['standard', 'edited', 'fallback']) {
  const args = ['--headless=new', '--no-sandbox', '--enable-unsafe-swiftshader']
  if (mode === 'fallback') args.push('--disable-webgl')
  const browser = await chromium.launch({
    headless: false,
    executablePath: process.env.CHROME,
    args,
  })
  try {
    const p = await browser.newPage({ viewport: { width: 1920, height: 1080 } })
    p.on('pageerror', console.error)
    if (mode !== 'standard') {
      await p.route('**/index-*.js', async (route) => {
        const response = await route.fetch()
        const js = await response.text()
        const replacement = js.replace('灯光渐暗', '此刻入夜')
        assert.notEqual(js, replacement)
        await route.fulfill({ response, body: replacement })
      })
    }
    await p.goto(url + '#12')
    await p.waitForFunction(() => document.querySelector('#tide').readyState === 4)
    await p.waitForLoadState('networkidle')
    await p.keyboard.press('f')
    await p.waitForFunction(() => document.fullscreenElement !== null, null, { timeout: 4500 })
    await p.keyboard.press('f')
    await p.waitForFunction(() => document.fullscreenElement === null)
    await p.context().setOffline(true)
    await p.keyboard.press('PageDown')
    await p.waitForSelector('#cinema:visible')
    await p.waitForFunction(() => document.querySelector('#tide').currentTime > 0.2)
    const played = await p.evaluate(() => {
      const v = document.querySelector('#tide')
      return {
        time: v.currentTime,
        src: v.src.split(':')[0],
        live: !document.querySelector('#curtain').hidden,
      }
    })
    console.log(mode, played)
    assert.equal(played.src, 'blob')
    assert.equal(played.live, mode !== 'standard')
    if (mode !== 'standard') assert.ok(played.time >= 3)
    await p.waitForTimeout(400)
    await p.screenshot({ path: folder + '/' + mode + '.jpg' })
    await p.keyboard.press('PageDown')
    await p.waitForSelector('[data-page="13"].page')
    await p.keyboard.press('ArrowLeft')
    await p.waitForSelector('[data-page="12"].page')
    console.log(mode, 'offline, fullscreen and controls passed')
  } finally {
    await browser.close()
  }
}
