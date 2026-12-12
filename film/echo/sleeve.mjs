// Export the live transition for viewers who play the film outside the deck.
// Only the first GOP is replaced. Retain the original audio and the rest
// of the encoded picture, including the end credit.
import { chromium } from 'playwright'
import { mkdir, writeFile } from 'node:fs/promises'
import { execFileSync } from 'node:child_process'
import { pathToFileURL } from 'node:url'
import { resolve } from 'node:path'

const theme = process.argv[2] || 'echo'
if (!['echo', 'dawn'].includes(theme)) throw Error('Expected echo or dawn')
const name = theme === 'dawn' ? 'dawn-first-light' : 'echo-sleeve'
const dir = resolve('.cache', name)
await mkdir(dir, { recursive: true })
const url = pathToFileURL(resolve('release/framefold/index.html'))
url.searchParams.set('style', theme)
url.hash = '12'
const browser = await chromium.launch({
  executablePath: process.env.CHROME,
  args: ['--no-sandbox'],
})
try {
  const page = await browser.newPage({
    viewport: { width: 1920, height: 1080 },
    reducedMotion: 'reduce',
  })
  await page.goto(url.href)
  await page.waitForFunction(() => document.querySelector('#tide').readyState === 4)
  await page.evaluate(() => document.fonts.ready)
  await page.keyboard.press('ArrowRight')
  await page.waitForFunction(() => document.querySelector('#tide').currentTime > 0)
  await page.evaluate(async () => {
    const v = document.querySelector('#tide')
    if (v.videoWidth !== 1920) throw Error('The export needs an H.264 capable browser')
    v.pause()
    await document.fonts.ready
  })
  for (let i = 0; i < 48; i++) {
    await page.evaluate(async (n) => {
      const v = document.querySelector('#tide')
      const complete = new Promise((resolve) =>
        v.addEventListener('seeked', resolve, { once: true }),
      )
      v.currentTime = (n + 0.01) / 24
      await complete
      // Sample the same animation clock as the player, without running it.
      v.dispatchEvent(new Event('playing'))
      await new Promise((done) => requestAnimationFrame(() => requestAnimationFrame(done)))
    }, i)
    await page.screenshot({ path: dir + '/frame' + i + '.png' })
  }
} finally {
  await browser.close()
}

const ff = (...args) =>
  execFileSync(process.env.FFMPEG || 'ffmpeg', ['-v', 'error', '-y', ...args], {
    cwd: dir,
    stdio: 'inherit',
  })
const film = resolve('public', theme + '.mp4')
ff(
  '-framerate',
  '24',
  '-i',
  'frame%d.png',
  '-frames:v',
  '48',
  '-vf',
  'scale=out_color_matrix=bt709:in_range=full:out_range=tv,format=yuv420p',
  '-colorspace',
  'bt709',
  '-c:v',
  'libx264',
  '-profile:v',
  'high',
  '-level:v',
  '4.1',
  '-crf',
  '15',
  '-preset',
  'veryfast',
  '-g',
  '48',
  '-video_track_timescale',
  '12288',
  'head.mp4',
)
ff('-ss', '2', '-i', film, '-an', '-c:v', 'copy', 'body.mp4')
await writeFile(dir + '/parts.txt', "file 'head.mp4'\nfile 'body.mp4'\n")
ff(
  '-f',
  'concat',
  '-safe',
  '0',
  '-i',
  'parts.txt',
  '-i',
  film,
  '-map',
  '0:v:0',
  '-map',
  '1:a:0',
  '-c',
  'copy',
  '-movflags',
  '+faststart',
  resolve('release', name + '.mp4'),
)
