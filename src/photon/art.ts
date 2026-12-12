// All technical illustrations share a shallow dimetric projection.
const copper = '#c7491c',
  copperLight = '#ed8249',
  ink = '#344d54',
  verdigris = '#007779'
const repeat = (n: number, f: (i: number) => string) =>
  Array.from({ length: n }, (_, i) => f(i)).join('')
const point = (x: number, y: number, z: number) => [x - y, (x + y) * 0.51 - z]
const path = (d: string, color: string, fill = 'none', weight = 1.7) =>
  `<path d="${d}" stroke="${color}" stroke-width="${weight}" fill="${fill}" stroke-linejoin="round"/>`
function plate(size: number, z: number, h: number, light: string, side: string, edge: string) {
  const top = -z
  return (
    path(
      `M${-size} ${top} l${size} ${size * 0.51} ${size} ${-size * 0.51}v${h}l${-size} ${size * 0.51} ${-size} ${-size * 0.51}Z`,
      edge,
      side,
    ) +
    path(
      `M${-size} ${top} l${size} ${-size * 0.51} ${size} ${size * 0.51} ${-size} ${size * 0.51}Z`,
      edge,
      light,
    ) +
    path(`M0 ${top + size * 0.51}v${h}`, edge)
  )
}
function vias(z: number, size: number) {
  return repeat(2, (side) =>
    repeat(11, (j) => {
      const u = (size * (j + 1)) / 12
      return path(`M${(side ? 1 : -1) * u} ${(size - u) * 0.51 - z + 1}v6`, '#f9c594', 'none', 3.4)
    }),
  )
}
function drawing(art: string) {
  return `<svg class="ph-iso" viewBox="-128 -133 256 233" aria-hidden="true">
 <path d="M-126 5 0 71 126 5M-96 -59v85M96 -59v85M0 -128v216" stroke="#98acac" fill="none" stroke-dasharray="4 6" stroke-width="1.1"/>
 ${art}</svg>`
}
export function chiplet(mode: number) {
  const copperSide = mode === 1 ? verdigris : copper
  const tint = mode === 1 ? '#d3eeeb' : '#ffe3ce'
  let art = plate(97, -5, 12, '#e7efee', ink, ink) + vias(-5, 97)
  art += repeat(2, (s) =>
    repeat(8, (j) => {
      const x = -63 + j * 18
      return path(
        `M${point(x * 0.5, 0, 2)}L${point(x * 0.5, s ? -42 : 42, 2)}`,
        '#789594',
        'none',
        1.1,
      )
    }),
  )
  if (mode === 0) {
    art += repeat(
      3,
      (i) =>
        plate(
          73,
          22 + i * 27,
          8,
          i === 2 ? tint : '#fafbf8',
          i === 2 ? copperSide : '#c0cfcd',
          i === 2 ? copperSide : ink,
        ) + vias(22 + i * 27, 73),
    )
    art += repeat(3, (i) =>
      repeat(3, (j) => {
        const x = i * 21 - 21,
          y = j * 21 - 21
        return path(
          `M${point(x - 8, y - 8, 76)}l16 8.16 -16 8.16 -16 -8.16Z`,
          copper,
          i === 1 && j === 1 ? copperLight : 'none',
          1.3,
        )
      }),
    )
  } else if (mode === 1) {
    art += plate(72, 19, 8, '#e8f7f6', verdigris, ink)
    art += repeat(
      4,
      (i) =>
        `<ellipse cx="0" cy="-20" rx="${12 + i * 12}" ry="${6 + i * 6}" fill="none" stroke="${verdigris}" stroke-width="1.6"/>`,
    )
    art += path('M-45 -19L-19 -45 -4 -27 23 -79 39 -62 66 -92', copper, 'none', 3.8)
    art += `<circle cx="66" cy="-92" r="6" fill="${copper}"/><ellipse cy="-93" cx="66" rx="15" ry="15" fill="none" stroke="${copper}" stroke-width="1.7"/>`
  } else {
    art += plate(76, 23, 9, '#edf2f0', ink, ink) + vias(23, 76)
    for (const sign of [-1, 1])
      for (let i = 0; i < 5; i++) {
        const q = i * 9 + 28
        art += path(
          `M${sign * q} ${-24 + 0.51 * (76 - q)} v-53 l${sign * 23} -12`,
          copper,
          'none',
          1.6,
        )
        art += `<circle cx="${sign * (q + 23)}" cy="${-89 + 0.51 * (76 - q)}" r="3.6" fill="${copper}"/>`
      }
    art += plate(44, 57, 11, tint, copperLight, copper)
    art += path('M-20 -59 -6 -50 22 -65', copper, 'none', 5)
  }
  return drawing(art)
}
export function traces(active: number) {
  return `<svg class="ph-traces" viewBox="0 0 560 235" fill="none" aria-hidden="true">
 ${repeat(10, (i) => {
   const x = 31 + i * 35,
     y = 90 + i * 11,
     color = i === active ? '#cc4a19' : '#a6b5b6'
   return `<path d="M${x} -5V${y - 40}l40 40H560" stroke="${color}" stroke-width="${active === i ? 2.3 : 1}" opacity="${active === i ? 0.87 : 0.5}"/>
     <rect x="${x + 35}" y="${y - 5}" width="10" height="10" fill="${color}"/>`
 })}
 </svg>`
}
export function tray(results: boolean[]) {
  return `<svg viewBox="0 0 480 146" class="ph-tray" aria-hidden="true">
 ${results
   .map(
     (ok, i) => `<g transform="translate(${54 + i * 92} 79)">
 ${plate(49, 0, 9, ok ? '#daeeee' : '#fbe2cf', ok ? verdigris : copper, ok ? verdigris : copper)}
 ${path(ok ? 'M-13 -2 -4 4 16 -6' : 'M-11 -6 11 6M-11 6 11 -6', ok ? verdigris : copper, 'none', 4)}
 </g>`,
   )
   .join('')}
 </svg>`
}
// Allocate equal-area dies using cumulative rounding so the colour totals
// always add up to the exact number of visible cells.
export function yieldMap(values: number[], colors: string[]) {
  const points: number[][] = []
  for (let y = -7; y <= 7; y++)
    for (let x = -7; x <= 7; x++) if (x * x + y * y <= 52) points.push([x * 28, y * 28])
  const total = values.reduce((sum, n) => sum + n, 0)
  let running = 0
  const stop = values.map((n) => Math.round(((running += n) / total) * points.length))
  return `<svg viewBox="-248 -248 496 496" class="ph-map" aria-hidden="true">
 <circle r="236" stroke="#afc0bf" fill="#f3f6f4" stroke-width="1.6"/>
 <circle r="224" stroke="#b1c1bf" fill="none" stroke-dasharray="2 7.77" stroke-width="8"/>
 ${points
   .map(([x, y], i) => {
     const c = colors[stop.findIndex((n) => i < n)]
     return `<g transform="translate(${x} ${y})"><rect x="-12" y="-12" width="24" height="24" rx="1.8" fill="${c}"/>
 <path d="M-9 9V-9H9M-5 6V-5H5V5H0" stroke="#fff" stroke-opacity=".37" fill="none"/></g>`
   })
   .join('')}
 </svg>`
}
