// Modular poster type. The 2027 sculpture in the film repeats these silhouettes.
const navy = '#0c1020',
  blue = '#1d38f6',
  lime = '#d1f623',
  lilac = '#b1a5ff',
  poppy = '#ff5020'
function segments(n: number, render: (i: number) => string) {
  return Array.from({ length: n }, (_, i) => render(i)).join('')
}

function two(striped: boolean) {
  const arc = 'M0 200A200 200 0 0 1 400 200H264A64 64 0 0 0 136 200Z'
  const fan = segments(
    19,
    (i) => `<path d="M0 0L-205 0V-18Z" transform="translate(200 200) rotate(${(i * 180) / 19})"/>`,
  )
  return `<path fill="${striped ? lilac : blue}" d="M0 398 264 196H400L400 211 151 414H0Z"/>
  <g class="arc">
  ${striped ? `<clipPath id="fan-type"><path d="${arc}"/></clipPath><g clip-path="url(#fan-type)" fill="${navy}">${fan}</g>` : `<path fill="${blue}" d="${arc}"/>`}
  </g>
  <path fill="${striped ? blue : navy}" d="M0 398H400V520H0Z"/>`
}
function zero() {
  return `<path d="M0 260V200a200 200 0 0 1 400 0v60H265v-60a65 65 0 0 0-130 0v60Z" fill="${lime}"/>
   <path d="M0 259v61a200 200 0 0 0 400 0v-61H265v61a65 65 0 0 1-130 0v-61Z" fill="${blue}"/>`
}
function six() {
  return `<path d="M0 321V200A200 200 0 0 1 200 0H388V124H216A84 84 0 0 0 132 208V321Z" fill="${blue}"/>
   <circle cx="200" cy="320" r="200" fill="${navy}"/>
   <circle class="seed" cx="200" cy="320" r="77" fill="${poppy}"/>`
}
export function typeArt(year: number) {
  const letters = [two(false), zero(), two(true), six()]
  if (year !== 2026) return `<div class="alt-year">${year}</div>`
  return `<div class="type-art" role="img" aria-label="${year}">
 ${letters.map((shape, i) => `<svg aria-hidden="true" viewBox="0 0 400 520" style="--i:${i}">${shape}</svg>`).join('')}</div>`
}

export function symbol(kind: number) {
  let shape = ''
  if (kind === 0)
    shape = segments(
      5,
      (i) => `<rect x="${16 * i}" y="${66 - 16 * i}" width="14" height="${14 + 16 * i}"/>`,
    )
  if (kind === 1)
    shape = `<circle fill="none" stroke="currentColor" stroke-width="11" cx="40" cy="40" r="34"/><circle cx="40" cy="40" r="13"/>`
  if (kind === 2)
    shape = segments(
      3,
      (i) => `<path d="M0 0H14L34 40 14 80H0L20 40Z" transform="translate(${i * 23} 0)"/>`,
    )
  if (kind === 3) shape = `<path d="M1 40 14 26 32 45 66 9 80 23 32 73Z"/>`
  return `<svg class="symbol" aria-hidden="true" viewBox="0 0 80 80" fill="currentColor">${shape}</svg>`
}
