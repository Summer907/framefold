// Inline the module graph so a file:// presentation never fetches modules
// across opaque origins. Keep videos external for seeking and hardware decode.
import { build } from 'vite'
import { copyFile, readFile, writeFile, unlink } from 'node:fs/promises'
import { join } from 'node:path'

const outDir = 'release/framefold'
const result = await build({
  logLevel: 'warn',
  build: {
    outDir,
    emptyOutDir: true,
    chunkSizeWarningLimit: 600,
    assetsInlineLimit: 256 * 1024,
    rollupOptions: { output: { inlineDynamicImports: true } },
  },
})
const bundle = Array.isArray(result) ? result[0] : result
const entry = bundle.output.find((item) => item.type === 'chunk' && item.isEntry)
const page = join(outDir, 'index.html')
const html = (await readFile(page, 'utf8')).replace(
  'rel="stylesheet" crossorigin',
  'rel="stylesheet"',
)
const script = /<script type="module"[^>]* src="[^"]+"><\/script>/
if (!entry || !script.test(html)) throw Error('Missing presentation entry')
await writeFile(
  page,
  html.replace(script, () => `<script type="module">${entry.code}</script>`),
)
await unlink(join(outDir, entry.fileName))
await copyFile('LICENSE', join(outDir, 'LICENSE'))
console.log('Portable presentation:', page)
