// Curves are defined in the same 1920 × 1080 space as the typography.
// Each pair encloses a band of interpolated ink contours.
const paper = '#f9f8f4'
type Brush = CanvasRenderingContext2D
type Curve = number[]
function trace(ctx: Brush, curve: Curve) {
  ctx.beginPath()
  ctx.moveTo(curve[0], curve[1])
  for (let i = 2; i < curve.length; i += 6) {
    ctx.bezierCurveTo(curve[i], curve[i + 1], curve[i + 2], curve[i + 3], curve[i + 4], curve[i + 5])
  }
}

function band(
  ctx: Brush,
  edge: Curve,
  base: Curve,
  lines: number,
  color: string,
  width: number,
  opaque = true,
) {
  if (opaque) {
    trace(ctx, edge)
    ctx.lineTo(2040, 1200)
    ctx.lineTo(edge[0], 1200)
    ctx.fillStyle = paper
    ctx.fill()
  }
  const ink = ctx.createLinearGradient(edge[0], 0, 1930, 0)
  ink.addColorStop(0, color + '00')
  ink.addColorStop(0.17, color + '95')
  ink.addColorStop(0.48, color)
  ink.addColorStop(1, color)
  ctx.strokeStyle = ink
  for (let i = 0; i < lines; i++) {
    const t = i / lines
    const path = edge.map((x, k) => x + (base[k] - x) * t)
    trace(ctx, path)
    ctx.lineWidth = width * (0.83 + 0.17 * Math.sin(t * 15) + 0.12 * Math.cos(t * 7))
    ctx.stroke()
  }
}

function sun(ctx: Brush, x: number, y: number, r: number) {
  ctx.save()
  ctx.beginPath()
  ctx.arc(x, y, r, 0, 2 * Math.PI)
  ctx.clip()
  const g = ctx.createLinearGradient(x, y - r, x, y + r)
  g.addColorStop(0, '#f3421d')
  g.addColorStop(0.65, '#fc5829')
  g.addColorStop(1, '#ff8850')
  ctx.fillStyle = g
  ctx.fillRect(x - r, y - r, 2 * r, 2 * r)
  ctx.restore()
}

function gulls(ctx: Brush, x: number, y: number, scale: number) {
  ctx.save()
  ctx.translate(x, y)
  ctx.scale(scale, scale)
  ctx.fillStyle = '#292925'
  for (const [u, v, k, angle] of [
    [0, 0, 1, -0.24],
    [46, -38, 0.69, 0.21],
    [116, -24, 0.53, -0.13],
    [96, 29, 0.42, -0.3],
    [151, -59, 0.34, -0.25],
  ]) {
    ctx.save()
    ctx.translate(u, v)
    ctx.rotate(angle)
    ctx.scale(k, k)
    trace(
      ctx,
      [
        -20, -6, -7, -5, -6, -3, 0, 1, 6, -5, 14, -7, 23, -6, 11, -4, 8, -2, 1, 5, -7, 3, -8, -3, -20,
        -6,
      ],
    )
    ctx.fill()
    ctx.restore()
  }
  ctx.restore()
}

function landscape(ctx: Brush) {
  sun(ctx, 1390, 343, 158)
  // Far shore
  band(
    ctx,
    [740, 885, 1170, 713, 1230, 447, 1575, 430, 1830, 418, 1780, 260, 2040, 218],
    [740, 905, 1150, 798, 1280, 676, 1510, 636, 1740, 596, 1840, 575, 2040, 650],
    59,
    '#efa07d',
    1.06,
  )
  band(
    ctx,
    [790, 795, 1230, 665, 1160, 375, 1512, 482, 1740, 551, 1850, 495, 2050, 364],
    [790, 820, 1060, 800, 1272, 768, 1540, 725, 1795, 684, 1885, 595, 2050, 640],
    63,
    '#fc7546',
    1.25,
  )
  // The folded crest is drawn twice, along two contrasting directions.
  band(
    ctx,
    [
      210, 1150, 858, 852, 1000, 723, 1310, 598, 1568, 494, 1590, 188, 1778, 247, 1905, 287, 1903, 462,
      2060, 429,
    ],
    [
      210, 1175, 851, 923, 1100, 782, 1360, 840, 1700, 916, 1830, 812, 1802, 607, 1780, 476, 1860, 626,
      2060, 714,
    ],
    144,
    '#e94623',
    1.46,
  )
  band(
    ctx,
    [
      210, 1150, 840, 860, 1190, 814, 1400, 495, 1532, 295, 1710, 130, 1850, 323, 1915, 412, 1920, 514,
      2050, 490,
    ],
    [
      210, 1175, 915, 930, 1224, 945, 1490, 722, 1677, 564, 1598, 287, 1808, 385, 1940, 447, 1945, 651,
      2050, 607,
    ],
    91,
    '#f94c21',
    1.46,
    false,
  )
  band(
    ctx,
    [
      275, 1120, 705, 940, 800, 697, 1161, 656, 1400, 628, 1455, 829, 1706, 612, 1917, 429, 1990, 512,
      2050, 621,
    ],
    [
      275, 1160, 623, 1058, 886, 965, 1072, 931, 1466, 858, 1522, 1179, 1840, 832, 1957, 705, 2017, 865,
      2050, 902,
    ],
    96,
    '#ff6838',
    1.23,
  )
  band(
    ctx,
    [
      240, 1134, 626, 988, 826, 764, 1107, 764, 1462, 764, 1514, 1034, 1795, 695, 1908, 557, 1999, 553,
      2050, 530,
    ],
    [
      240, 1190, 567, 1150, 877, 1138, 1211, 981, 1536, 829, 1655, 1271, 1900, 1043, 1996, 951, 1999,
      947, 2050, 960,
    ],
    104,
    '#d43822',
    1.38,
  )
  band(
    ctx,
    [605, 1093, 941, 1019, 1064, 842, 1298, 826, 1633, 803, 1719, 1018, 2060, 788],
    [605, 1188, 1048, 1118, 1139, 1165, 1406, 1088, 1597, 1033, 1757, 1261, 2060, 1220],
    86,
    '#f75023',
    1.52,
  )
  gulls(ctx, 1095, 411, 1.14)
}
const cache = new Map<string, HTMLCanvasElement>()
export function paint(kind: 'cover' | 'thanks' | 'ripple') {
  const canvas = document.createElement('canvas')
  const scale = 1.5
  canvas.width = 1920 * scale
  canvas.height = 1080 * scale
  const ctx = canvas.getContext('2d')!
  const key = kind === 'thanks' ? 'cover' : kind
  const src = cache.get(key)
  if (src) {
    ctx.drawImage(src, 0, 0)
    return canvas
  }
  ctx.scale(scale, scale)
  if (key === 'cover') landscape(ctx)
  if (key === 'ripple') {
    for (let i = 0; i < 105; i++) {
      ctx.beginPath()
      const t = i / 105
      ctx.ellipse(1368, 535 + 112 * t, 238 + 312 * t, 236 + 27 * t, -0.2 - 0.32 * t, 0, 2 * Math.PI)
      ctx.strokeStyle = 'rgba(233,69,34,' + (0.99 - 0.74 * t) + ')'
      ctx.lineWidth = 1.5
      ctx.stroke()
    }
    sun(ctx, 1368, 521, 130)
  }
  cache.set(key, canvas)
  return canvas
}
