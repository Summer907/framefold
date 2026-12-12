// The folded bird is shared by the deck and the procedural skyline.
export const ink = '#045f60',
  sky = '#0c817e',
  cold = '#64ada7',
  fire = '#682bbb'
export const fmt = (n: number) => String(n).padStart(2, '0')
export const rep = (n: number, fn: (i: number) => string) =>
  Array.from({ length: n }, (_, i) => fn(i)).join('')
export function arc(r: number, start: number, end: number) {
  const point = (a: number) =>
    [Math.sin((a * Math.PI) / 180) * r, -Math.cos((a * Math.PI) / 180) * r]
      .map((v) => v.toFixed(2))
      .join(' ')
  return `M${point(start)}A${r} ${r} 0 ${end - start > 180 ? 1 : 0} 1 ${point(end)}`
}
const grad = (name: string, colors: string[], angle = 0) =>
  `<linearGradient id="${name}" gradientTransform="rotate(${angle} .5 .5)">${colors.map((color, i) => `<stop offset="${i / (colors.length - 1)}" stop-color="${color}"/>`).join('')}</linearGradient>`
export function opticalDefs(id: string) {
  return `<defs>
 ${grad('rim' + id, ['#394f84', '#fbfcff', '#86bfe2', '#253c74', '#c4edff', '#fbfcff', '#91a9ca', '#2d4990', '#dec2f6', '#fff', '#a9b7db', '#204688'], 43)}
 ${grad('coat' + id, ['#e0edfb', '#ffffff', '#dff8ff', '#b6cceb', '#fff', '#eddffd', '#e1ebfa'], 32)}
 ${grad('blue' + id, ['#12354c', '#036560', '#1c9088', '#8ddccb'], 35)}
 ${grad('gold' + id, ['#7627ae', '#9750da', '#c88bf1'])}
 <radialGradient id="air${id}" cx=".54" cy=".5" r=".52">
 <stop offset=".77" stop-color="#ffffff" stop-opacity=".2"/><stop offset=".93" stop-color="#93bbdf" stop-opacity=".2"/>
 <stop offset=".97" stop-color="#fff"/><stop offset="1" stop-color="#7992b8" stop-opacity=".6"/></radialGradient>
 </defs>`
}
export function optic(id: string, ratio: number, second = 0) {
  const length = ratio * 324
  return `<svg viewBox="-340 -340 680 680" class="dw-optic" aria-hidden="true">
 ${opticalDefs(id)}
 <circle r="305" fill="url(#coat${id})" opacity=".85"/><circle r="305" fill="url(#air${id})" stroke="url(#rim${id})" stroke-width="7"/>
 <circle r="272" stroke="white" stroke-width="8" fill="none"/>
 <g fill="none">
 <path d="${arc(257, -162, 162)}" stroke="#c7d5eb" stroke-width="18"/>
 <path d="${arc(257, -162, -162 + length)}" stroke="url(#blue${id})" stroke-width="18" class="dw-etch" pathLength="1"/>
 ${second ? `<path d="${arc(225, -162, -162 + second * 324)}" stroke="url(#gold${id})" stroke-width="18" class="dw-etch" pathLength="1"/>` : ''}
 <g stroke-width="1.7">${rep(109, (i) => `<path transform="rotate(${-162 + 3 * i})" d="M0 -282V${i % 6 === 0 ? -264 : -274}" stroke="${i * 3 <= length ? ink : '#769bad'}"/>`)}</g>
 <circle r="302" stroke="#fff" stroke-width="2"/>
 <circle r="232" stroke="url(#rim${id})" stroke-width="1.2"/>
 <g transform="rotate(${-162 + length})"><circle cy="-257" r="13" fill="#9f68ee" stroke="white" stroke-width="4"/><path d="M0 -285V-230" stroke="#76279f" stroke-width="2"/></g>
 </g></svg>`
}
export function feather() {
  const paths = rep(76, (i) => {
    const u = i / 76,
      v = Math.sin(u * Math.PI),
      x = 58 + 688 * u,
      y = 311 - 204 * u - 44 * Math.sin(u * 6.28)
    return `<path d="M${x} ${y}q${73 * v} ${-85 * v} ${151 * v} ${-194 * v}M${x} ${y}q${114 * v} ${36 * v} ${294 * v} ${-76 * v}"/>`
  })
  return `<svg viewBox="0 0 885 360" aria-hidden="true" class="dw-feather">
 ${opticalDefs('plume')}<g fill="none" stroke-width="1.9"><g stroke="url(#rimplume)">${paths}</g>
 <path d="M58 311 Q230 190 402 209 T746 107" stroke="url(#goldplume)" stroke-width="3"/></g></svg>`
}
export function triad() {
  return `<svg viewBox="0 0 668 760" aria-hidden="true" class="dw-triad">
 ${opticalDefs('tri')}
 <path d="M332 14V745" stroke="${fire}" stroke-dasharray="3 8" stroke-width="1.7"/>
 ${rep(
   3,
   (k) => `<g transform="translate(332 ${558 - 179 * k})">
 <g class="dw-glide" style="--i:${k}"><g transform="rotate(-9) scale(1 .425)">
 <circle cy="29" r="302" stroke="url(#rimtri)" fill="url(#coattri)" stroke-width="8"/>
 <circle r="302" fill="url(#coattri)" stroke="url(#rimtri)" stroke-width="6"/>
 <circle r="300" fill="url(#airtri)"/>
 <circle r="272" fill="none" stroke="url(#rimtri)" stroke-width="2"/>
 ${rep(144, (i) => `<path transform="rotate(${i * 2.5})" d="M0 -280V${i % 6 ? -272 : -253}" stroke="${ink}" stroke-opacity=".6" stroke-width="2"/>`)}
 <path d="${arc(223, 30 + k * 45, 252 + k * 42)}" fill="none" stroke="url(#bluetri)" stroke-width="9"/>
 <path d="${arc(223, 251 + k * 42, 304 + 40 * k)}" fill="none" stroke="url(#goldtri)" stroke-width="9"/>
 <circle r="122" fill="none" stroke="url(#rimtri)" stroke-width="4"/>
 <circle r="52" fill="url(#bluetri)"/><circle r="17" fill="#f0ddff"/>
 </g></g></g>`,
 )}</svg>`
}
