// Render the actual WebGL page fold to a sequence with alpha for offline composition.
import { chromium } from 'playwright'
import { mkdir, writeFile } from 'node:fs/promises'
import { createServer } from 'vite'
const dir = process.argv[2] || '.cache/film'
await mkdir(dir + '/opening', { recursive: true })
const server = await createServer({ server: { host: '127.0.0.1', port: 5193 } })
await server.listen()
const b = await chromium.launch({
  executablePath: process.env.CHROME,
  args: ['--no-sandbox', '--enable-unsafe-swiftshader'],
})
try {
  const p = await b.newPage()
  p.on('pageerror', console.error)
  await p.goto(server.resolvedUrls.local[0] + 'film/entry.html')
  await p.waitForFunction(() => !!window.render)
  const signature = await p.evaluate(() => window.signature)
  for (let i = 0; i < 72; i++) {
    const image = await p.evaluate((t) => window.render(t), i / 78)
    await writeFile(
      dir + '/opening/' + String(i).padStart(3, '0') + '.png',
      Buffer.from(image, 'base64'),
    )
  }
  await writeFile(dir + '/signature', signature)
} finally {
  await b.close()
  await server.close()
}
