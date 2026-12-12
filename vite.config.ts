import { defineConfig } from 'vite'
import { existsSync } from 'node:fs'

// Build a small allowlist. An unrendered theme still presents every slide,
// with no background requests for missing movie files.
const themes = ['dawn', 'echo', 'photon', 'stars', 'silk', 'tide', 'form', 'cloud', 'wafer']
const loops = ['dawn/lens', 'echo/record', 'photon/flight', 'stars/flight', 'silk/flight']
const movies = themes.flatMap((id) => [id + '.mp4', id + '.webm'])
const media = [...movies, ...loops.map((id) => id + '.webm')].filter((file) =>
  existsSync('public/' + file),
)

export default defineConfig({
  base: './',
  define: { __LOCAL_MEDIA__: JSON.stringify(media) },
  build: { target: ['edge118', 'chrome118'], cssTarget: 'chrome118' },
})
