import mark from './mark.svg?inline'
import {
  selection,
  timeBudget,
  program,
  rendering,
  storyboard,
  outlook,
  portfolio,
  soundcheck,
  edition,
  score,
  sections,
  slides,
  trend,
} from '../content'

function mast(id: number) {
  const slide = slides[id]
  const name = id === 0 || id === slides.length - 1 ? edition.collection : sections[slide.chapter]
  const subject = id >= 4 && id <= 9 ? slide.title : edition.series
  return `<header class="w-head"><img src="${mark}" alt=""><b>${name}</b><i></i><span>${subject}</span></header>`
}
function still(name: string) {
  return `<img class="w-still" alt="" src="./wafer/${name}.png">`
}
function note(copy: string) {
  return `<footer class="w-note">${copy}</footer>`
}
function metric(value: string, unit: string, label: string) {
  return `<div class="w-stat"><strong>${value}</strong><span>${unit}</span><h3>${label}</h3></div>`
}
function table(columns: string[], rows: string[][]) {
  return `<table class="w-table"><thead><tr>${columns.map((name) => `<th>${name}</th>`).join('')}</tr></thead>
 <tbody>${rows.map((row) => `<tr class="${row.at(-1) === '未达标' ? 'w-miss' : ''}">${row.map((value) => `<td>${value}</td>`).join('')}</tr>`).join('')}</tbody></table>`
}
function cover() {
  return `${still('spectrum')}<div class="w-cover">
  <div class="w-year">${edition.year}</div>
  <h1>${edition.title.join('<br>')}</h1>
  <div class="w-person">创作者 <b>${edition.author}</b><i></i><time>${edition.date}</time></div></div>`
}

function results() {
  const n = score.rows.filter((row) => row.at(-1) === '达标').length
  return `<div class="w-body w-score">
  <aside>${metric(String(n), '/ ' + score.rows.length, score.summary[0])}
  <div class="w-probes">${score.rows.map((row) => `<i class="${row.at(-1) === '达标' ? '' : 'w-fault'}"></i>`).join('')}</div>
  <p data-step="1">${score.summary.slice(1).join('<br>')}</p></aside>
  ${table(score.columns, score.rows)}</div>${note(score.note)}`
}
function adoption() {
  const d = trend
  const delta = d.series.at(-1)! - d.baseline
  const lo = Math.floor(Math.min(...d.series, d.target) / 2) * 2
  const hi = Math.ceil((Math.max(...d.series, d.target) + 1) / 2) * 2
  const x = (i: number) => 95 + (1408 * i) / (d.series.length - 1)
  const y = (n: number) => 341 - (295 * (n - lo)) / (hi - lo)
  const line = d.series.map((v, i) => `${i ? 'L' : 'M'}${x(i)},${y(v)}`).join(' ')
  const ticks = Array.from({ length: 6 }, (_, i) => lo + ((hi - lo) * i) / 5)
  return `<div class="w-body w-trend">
  <div class="w-summary"><h3>${d.legend}（%）</h3><div>${d.unit}<b>${delta.toFixed(1)}</b>个百分点</div></div>
  <svg viewBox="0 0 1712 410" role="img" aria-label="${d.legend}">
  <defs><linearGradient id="w-light" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#a88ffa" stop-opacity=".54"/><stop offset=".73" stop-color="#6fcefa" stop-opacity=".18"/><stop offset="1" stop-color="#a5e2ff" stop-opacity="0"/></linearGradient>
  <pattern id="w-dies" width="21" height="15" patternUnits="userSpaceOnUse"><path d="M21 0H0V15" stroke="white" stroke-width="2.4" fill="none"/></pattern></defs>
  ${ticks.map((v) => `<path d="M95 ${y(v)}H1503" stroke="#c5c6d8" stroke-width="1.4"/><text x="21" y="${y(v) + 9}">${+v.toFixed(1)}</text>`).join('')}
  <g class="w-wipe">${['w-light', 'w-dies'].map((fill) => `<path fill="url(#${fill})" d="${line}V341H95Z"/>`).join('')}</g>
  <path d="M95 ${y(d.target)}H1510" stroke="#ac5505" stroke-width="2.5" stroke-dasharray="9 8"/>
  <text class="w-target" x="1607" y="${y(d.target) + 10}">目标 ${d.target}%</text>
  <path class="w-trace" pathLength="1" d="${line}" stroke="#5931cd" stroke-width="6" fill="none"/>
  ${d.series
    .map(
      (
        v,
        i,
      ) => `<g class="w-node" style="--i:${i}"><rect x="${x(i) - 9}" y="${y(v) - 9}" width="18" height="18" fill="${v >= d.target ? '#5928c3' : '#162443'}" stroke="white" stroke-width="3"/><text class="w-value" x="${x(i)}" y="${y(v) + (v < d.target && y(v) - y(d.target) < 55 ? 46 : -22)}">${v}</text>
  <text x="${x(i)}" y="390">${i + 1}月</text></g>`,
    )
    .join('')}
  </svg>
  <div class="w-points" data-step="1">${d.actions.map(([m, h, p]) => `<div><time>${m} 月</time><b>${h}</b>${p}</div>`).join('')}</div>
  </div>${note(d.note)}`
}
function portfolioPage() {
  const d = portfolio
  const months = Array.from({ length: 12 }, (_, i) => i + 1)
  return `<div class="w-body w-matrix"><div class="w-caption">${d.key.map((text) => `<span>${text}</span>`).join('')}</div>
  <div class="w-cols"><span>${d.columns[0]}</span><div>${months.map((n) => `<span>${n}月</span>`).join('')}</div><span>${d.columns[1]}</span></div>
  ${d.periods.map(([from, live, end], i) => `<article style="--i:${i}"><b>${slides[i + 4].title}</b><div class="w-wipe">${months.map((n) => `<i class="${n < from || n > end ? '' : n < live ? 'w-build' : 'w-run'}"></i>`).join('')}</div><span>${d.results[i]}</span></article>`).join('')}</div>`
}
function programPage() {
  const d = program
  const total = d.before.reduce((s, [, n]) => s + n, 0)
  function center(row: typeof d.before, name: string) {
    const index = row.findIndex(([label]) => label === name)
    const start = row.slice(0, index).reduce((sum, [, n]) => sum + n, 0)
    return ((start + row[index][1] / 2) * 1000) / total
  }
  function order(row: typeof d.before, i: number) {
    return `<div class="w-order" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>${row.map(([label, n]) => `<div style="flex:${n}" class="${label === d.focus ? 'w-urgent' : ''}">${label}<small>${n} min</small></div>`).join('')}</div>`
  }
  return `<div class="w-body w-program"><section>
  <h3>${d.resource}</h3>
  <div class="w-axis">${d.axis.map((t) => `<time>${t}</time>`).join('')}</div>${order(d.before, 0)}
  <svg data-step="1" viewBox="0 0 1000 142" aria-hidden="true">
  ${d.before
    .map(([name], i) => {
      const a = center(d.before, name),
        b = center(d.after, name),
        level = 35 + i * 23
      const bend = Math.sign(b - a) * Math.min(23, Math.abs(b - a) / 2)
      return `<path pathLength="1" stroke="${name === d.focus ? '#5a29d0' : '#8396b6'}" stroke-width="${name === d.focus ? 6 : 3}" fill="none" d="M${a} 0V${level - 22}l${bend} 22H${b - bend}l${bend} 22V142"/>`
    })
    .join('')}
  </svg>${order(d.after, 1)}</section>
  <aside>${metric(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside></div>${note(d.note)}`
}
function previewPage() {
  const d = rendering
  return `<div class="w-body w-charts">
  <aside>${metric(d.number, d.unit, d.label)}<p data-step="1">${d.story}</p></aside>
  <section>${d.tests
    .map(
      ([title, a, b, unit], i) => `<article style="--i:${i}"><h3>${title}</h3>
  ${[a, b].map((n, k) => `<div><span>${d.compare[k]}</span><div><i class="w-wipe" style="width:${(100 * n) / Math.max(a, b)}%"></i></div><b>${n} <small>${unit}</small></b></div>`).join('')}</article>`,
    )
    .join('')}</section>
  </div>${note(d.note)}`
}
function archive() {
  const d = storyboard
  return `<div class="w-body w-source"><section>
  <article><span>${d.labels[0]}</span><h3>${d.question}</h3></article>
  <article><span>${d.labels[1]}</span><p>${d.answer.replace('。', '。<br>')}</p></article>
  <article data-step="1"><span>${d.labels[2]}</span><div><b>${d.source}</b>　${d.version}</div></article>
  </section><aside>${d.notes.map(([v, l, copy], i) => `<div ${i ? 'data-step="1"' : ''}>${metric(v, '', l)}<p>${copy}</p></div>`).join('')}</aside>
  </div>${note(d.rule)}`
}
function process() {
  const d = selection
  return `<div class="w-body w-process">
  <div class="w-speed">${d.label}<b>${d.before}</b><i></i><b>${d.after}</b>${d.unit}<p>${d.summary}</p></div>
  <section>${d.steps.map(([title, copy], i) => `<article style="--i:${i}" ${i === 3 ? 'data-step="1"' : ''}><div class="w-contact"><i></i></div><h3>${title}</h3><p>${copy.replace(/[、，]/, '$&<br>')}</p></article>`).join('')}</section>
  </div>${note(d.note)}`
}
function warning() {
  const d = soundcheck
  return `<div class="w-body w-soundcheck"><section><h3>${d.screening}</h3>
  ${d.events.map(([time, h, copy], i) => `<article style="--i:${i}"><time>${time}</time><i></i><b>${h}</b><p>${copy}</p></article>`).join('')}</section>
  <aside>${metric(d.finding, '', d.label)}<p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
function hours() {
  const d = timeBudget
  const total = d.jobs.reduce((s, [, n]) => s + n, 0)
  const rows = d.jobs.map(([name, v, h, n], i) => [
    `<i class="w-tag w-color-${i}"></i>${name}`,
    h + ' h',
    String(n),
    v + ' h',
  ])
  let start = 0
  const sectors = d.jobs.map(([, v], i) => {
    const n = (v / total) * 100
    const segment = `<circle class="w-color-${i}" r="228" cx="270" cy="270" pathLength="100" stroke="currentColor" stroke-dasharray="${Math.max(0, n - 0.55)} 100" stroke-dashoffset="${-start}"/>`
    start += n
    return segment
  })
  return `<div class="w-body w-hours"><aside><svg viewBox="0 0 540 540" fill="none" aria-hidden="true">
  <g stroke-width="66" transform="rotate(-90 270 270)">${sectors.join('')}</g>
  <circle cx="270" cy="270" r="269" stroke="#5a627b" stroke-dasharray="1 7.45" stroke-width="4"/></svg>
  ${metric(total.toLocaleString('en-US'), d.unit, d.label)}</aside>${table(d.cols, rows)}</div>${note(d.note)}`
}
function goals() {
  return `<div class="w-body w-goals">${outlook.goals
    .map(
      (
        [name, value, unit, label, copy, when],
        i,
      ) => `<article style="--i:${i}"><h3>${name}</h3>${metric(value, unit, label)}
  <p>${copy.replace('，', '，<br>')}</p><footer data-step="1">${when}</footer></article>`,
    )
    .join('')}</div>`
}
function plan() {
  return `${still('portal')}<div class="w-plan">
  <h3>${outlook.kicker}</h3><h1>${outlook.headline.join('<br>')}</h1>
  ${outlook.milestones.map(([m, copy]) => `<div><time>${m}</time>${copy}</div>`).join('')}</div>`
}
function thanks() {
  return `${still('package')}<div class="w-end"><h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
const pages = [
  cover,
  results,
  adoption,
  portfolioPage,
  programPage,
  previewPage,
  archive,
  process,
  warning,
  hours,
  goals,
  plan,
  thanks,
]
export function waferPage(id: number) {
  const slide = slides[id]
  const node = document.createElement('section')
  node.className = 'page silicon'
  node.dataset.page = String(id + 1)
  node.setAttribute('aria-label', slide.title)
  const heading =
    id > 0 && id < 11 ? `<h2>${slide.headline || slide.title}</h2><div class="w-rule"></div>` : ''
  node.innerHTML = mast(id) + heading + pages[id]()
  return node
}
