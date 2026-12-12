// Thread drawings for the charts. All paths are in the slide's coordinate space.
function weave(count: number, stroke: (u: number) => string) {
  return Array.from({ length: count }, (_, i) => stroke(i / (count - 1))).join('')
}

export function medal(results: boolean[]) {
  const angle = 360 / results.length
  const rings = results.map((pass, i) => {
    const petal = weave(33, (u) => {
      const r = 44 + 25 * u
      return `<path transform="rotate(${(u - 0.5) * angle * 0.72})" d="M0 -141 Q${-r} -167 0 -215 Q${r} -166 0 -141"/>`
    })
    return `<g transform="rotate(${angle * i})" stroke="${pass ? '#ffd38e' : '#ee9577'}">
      <g opacity="${pass ? '.38' : '.09'}">${petal}</g>
      <circle cy="-178" r="5" fill="${pass ? '#ffdaa2' : 'none'}" stroke-width="2"/>
    </g>`
  })
  return `<svg viewBox="-220 -220 440 440" fill="none" aria-hidden="true">
    <circle r="134" stroke="#efb97b77"/>${rings.join('')}</svg>`
}

export function bridge() {
  return `<svg viewBox="0 0 324 64" fill="none" aria-hidden="true">
    ${weave(
      19,
      (u) => `<path d="M0 32C110 ${-36 + 136 * u} 214 ${100 - 136 * u} 324 32"
    stroke="#ffc276" stroke-width="1.2" opacity="${0.19 + Math.abs(u - 0.5) * 0.66}"/>`,
    )}
  </svg>`
}

// Each outline is a fan of ellipses tangent to a common, smaller circle.
export function ornament(index: number) {
  const count = [32, 24, 32][index]
  const ry = [26, 28, 22][index],
    rx = [16, 10, 12][index]
  return `<svg class="s-ornament" viewBox="-62 -62 124 124" fill="none" stroke="#ffd69e" aria-hidden="true">
    ${weave(count + 1, (u) => {
      const tilt = [34, 0, -44][index]
      const group = 0.5 + 0.5 * Math.cos(u * 8 * Math.PI)
      const shift = index === 1 ? 23 + 6 * group : 25
      return `<ellipse rx="${rx}" ry="${ry}" transform="rotate(${360 * u}) translate(0 -${shift}) rotate(${tilt})"
      stroke-width="1.2" opacity="${0.34 + 0.43 * group}"/>`
    })}
    <path d="M-7 0Q0 0 0-10Q0 0 7 0Q0 0 0 10Q0 0 -7 0" fill="#ffe6ba"/>
  </svg>`
}
