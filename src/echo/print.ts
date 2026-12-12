// Engraved sleeve art and small, two-ink pressings for the inside pages.
export const each = (n: number, fn: (i: number) => string) =>
  Array.from({ length: n }, (_, i) => fn(i)).join('')
const { PI, sin, cos, round } = Math
const tau = 2 * PI
export const blue = '#172745',
  persimmon = '#dc4927',
  teal = '#057979',
  cream = '#fcf3d7'
export const pad = (n: number) => ('0' + n).slice(-2)
export function point(r: number, deg: number) {
  const a = (deg * PI) / 180
  return [r * sin(a), -r * cos(a)].map((x) => +x.toFixed(2)).join(' ')
}
export const arc = (r: number, start: number, stop: number) =>
  `M${point(r, start)}A${r} ${r} 0 ${stop - start > 180 ? 1 : 0} 1 ${point(r, stop)}`
export function rosette(ink: string, petals: number, thickness: number) {
  return `<svg viewBox="-110 -110 220 220" aria-hidden="true" class="ec-flower" stroke="${ink}" fill="none">
 ${each(petals, (i) => `<ellipse rx="36" ry="101" transform="rotate(${(i * 180) / petals})" stroke-width="${thickness}"/>`)}
 </svg>`
}
function contour(n: number, point: (s: number) => number[]) {
  return each(
    n + 1,
    (i) =>
      (i ? 'L' : 'M') +
      point(i / n)
        .map((v) => round(v * 10) / 10)
        .join(' '),
  )
}
export function sleeveArt() {
  const threads = each(27, (i) => {
    const u = i / 26 - 0.5
    const path = `M${u * 384} 2 C${u * 468 - 99} 152 ${u * 77 + 125} 188 ${u * 317} 336 S${u * 420 - 301} 485 ${u * 320 - 128} 623 S${u * 61 + 235} 787 ${u * 127 - 58} 990`
    return `<path d="${path}" stroke="${i % 6 === 1 ? cream : i % 3 ? blue : teal}" stroke-width="${i % 6 === 4 ? 7 : i % 4 === 1 ? 3 : 1.8}"/>`
  })
  const frills = each(5, (j) =>
    each(12, (i) => {
      const y = i * 2.6 - 17
      return `<path d="${contour(83, (t) => {
        const a = t * 19 + j * 4.3
        const x =
          (j - 2) * 57 -
          21 -
          155 * t +
          98 * sin(t * 8 + j * 0.37) +
          y * (cos(a) + 0.6 * sin(a * 2)) +
          14 * sin(a)
        return [x, t * (471 + 71 * (j % 3)) + y * sin(a)]
      })}" stroke="${j % 2 ? teal : blue}" stroke-width="1.8"/>`
    }),
  )
  const bell = each(84, (j) => {
    const v = j / 83
    const h = 47 - 255 * Math.pow(v, 0.86)
    const w = 237 * Math.sqrt(1 - v * v)
    return `<path d="M${-w} ${h} Q0 ${h - 155 * (1 - v)} ${w} ${h}" opacity="${0.47 + 0.53 * v}" stroke-width="${j % 5 === 0 ? 1.95 : 1.05}" stroke="${j % 8 === 1 ? cream : '#8bcfc2'}"/>`
  })
  const meridians = each(31, (i) => {
    const u = (i - 15) / 15
    return `<path d="M${u * 232} 49 Q${u * 263} -185 ${u * 42} -203" stroke="${i % 6 ? cream : '#ffbd40'}" stroke-width="${i % 6 ? 1.1 : 3.2}"/>`
  })
  return `<svg class="ec-print" viewBox="0 0 920 920" aria-hidden="true">
 <defs><pattern id="ec-engraving" patternUnits="userSpaceOnUse" width="5" height="5"><path d="M0 1H5" stroke="${blue}" stroke-width=".92"/></pattern>
 <clipPath id="ec-cap"><path d="M-236 43C-256 -274 248 -311 236 43 Q115 -24 0 -5 T-236 43"/></clipPath></defs>
 <circle cx="663" cy="617" r="327" fill="#f14a26"/>
 <circle cx="677" cy="628" r="299" stroke="${cream}" stroke-width="1.4" fill="none"/>
 <path d="M-20 645Q120 584 226 643Q365 746 516 673T944 674V960H-20Z" fill="url(#ec-engraving)"/>
 <g transform="translate(701 496) rotate(32) scale(.94)" fill="none">
 ${threads}
 ${frills}
 <ellipse rx="236" ry="73" cy="43" fill="${teal}" stroke="${blue}" stroke-width="4"/>
 ${each(15, (i) => `<ellipse rx="${234 - i * 4.2}" ry="${67 - i * 2.4}" cy="${44 - i * 2}" stroke="${cream}" stroke-width="1.5"/>`)}
 <path d="M-236 43C-256 -274 248 -311 236 43 Q115 -24 0 -5 T-236 43" stroke="${blue}" stroke-width="6" fill="${blue}"/>
 <g clip-path="url(#ec-cap)">${bell}${meridians}
 ${each(95, (i) => `<circle cx="${Math.round(sin(i * 8.76) * 204)}" cy="${-138 + i * 1.8}" r="${(i % 5) + 1}" fill="${cream}"/>`)}</g>
 ${each(13, (i) => `<path d="M-238 ${46 - i * 3.8}Q-125 ${-25 - i * 4} 0 ${-6 - i * 3}T237 ${47 - i * 3.8}" stroke="${i % 3 ? blue : cream}" stroke-width="${i % 3 ? 3 : 2}"/>`)}
 </g>
 ${each(31, (i) => `<circle cx="${101 + 250 * (1 + sin(i * 1.1)) * 0.5}" cy="${509 + 255 * (1 + cos(i * 2.16)) * 0.5}" r="${2 + (i % 6)}" stroke="${blue}" stroke-width="1.6" fill="none"/>`)}
 </svg>`
}
export function sound(tint: string, count = 29) {
  return `<svg viewBox="0 0 640 128" aria-hidden="true" fill="none" stroke="${tint}">${each(
    count,
    (i) => {
      const v = i / (count - 1)
      return `<path d="M0 ${10 + v * 108} C178 ${10 + v * 108} 151 ${165 - 204 * v} 304 ${72 - v * 43} S429 ${115 * v - 72} 640 ${19 + v * 95}" stroke-width="1.9"/>`
    },
  )}</svg>`
}
export function pressing(i: number) {
  const paint = [persimmon, teal, blue][i]
  const pattern = each(33, (j) => {
    const w = j / 32
    const d = contour(96, (t) => {
      const a = t * tau
      const r = 76 + 24 * sin(a * (i + 3) + w * 4)
      return [r * cos(a), r * sin(a)]
    })
    return `<path d="${d}" stroke-width="1.6"/>`
  })
  return `<svg viewBox="-112 -112 224 224" aria-hidden="true"><rect x="-112" y="-112" width="224" height="224" fill="${paint}"/><g stroke="${cream}" fill="none">${pattern}</g><circle r="32" fill="${cream}"/><circle r="7" fill="${paint}"/></svg>`
}
