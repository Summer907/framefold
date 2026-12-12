import sunUrl from './sun.svg?inline'
import { paint } from './art'
import { outlook, edition, sections } from './content'

// This page is also the exact texture that gets folded into the opening shot.
export async function makeOutlook() {
  const mark = new Image()
  mark.src = sunUrl
  const copy = [
    edition.collection,
    sections[3],
    outlook.kicker,
    ...outlook.headline,
    ...outlook.milestones.flat(),
  ].join('')
  await Promise.all([
    mark.decode(),
    document.fonts.load('600 28px "Noto Sans SC Variable"', copy),
    document.fonts.load('520 28px "DM Sans Variable"', '2027'),
  ])
  const canvas = document.createElement('canvas')
  canvas.width = 2880
  canvas.height = 1620
  const ctx = canvas.getContext('2d')!
  ctx.scale(1.5, 1.5)
  ctx.fillStyle = '#f9f8f4'
  ctx.fillRect(0, 0, 1920, 1080)
  ctx.drawImage(paint('ripple'), 204, 62, 1632, 918)
  ctx.drawImage(mark, 98, 69, 49, 49)
  function text(value: string, x: number, y: number, size: number, weight: number, color = '#202421') {
    ctx.fillStyle = color
    ctx.font = `${weight} ${size}px "DM Sans Variable", "Noto Sans SC Variable"`
    ctx.fillText(value, x, y)
    return ctx.measureText(value).width
  }
  const right = 170 + text(sections[3], 168, 105, 26, 560)
  text('/', right + 22, 103, 25, 400, '#9a9a96')
  text(edition.collection, right + 57, 104, 24, 440, '#5a5c58')
  text(outlook.kicker, 108, 257, 34, 570, '#d53a19')
  outlook.headline.forEach((s, i) => text(s, 101, 406 + 116 * i, 92, 690))
  outlook.milestones.forEach(([date, summary], i) => {
    const y = 674 + i * 81
    ctx.fillStyle = '#cccac2'
    ctx.fillRect(106, y - 54, 654, 1.5)
    text(date, 106, y, 28, 560, '#ce3b1c')
    text(summary, 244, y, 29, 480)
  })
  canvas.className = 'art outlook'
  canvas.setAttribute('role', 'img')
  canvas.setAttribute('aria-label', copy)
  return canvas
}

// A data signature keeps an edited slide from ever switching to the old copy.
export function openingKey() {
  const content = JSON.stringify([
    edition.collection,
    sections[3],
    outlook.kicker,
    outlook.headline,
    outlook.milestones,
  ])
  let hash = 2166136261
  for (let i = 0; i < content.length; i++) hash = Math.imul(hash ^ content.charCodeAt(i), 16777619)
  return (hash >>> 0).toString(16)
}
