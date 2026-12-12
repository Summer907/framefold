import crest from './crest.svg?inline'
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
  const bookend = id === 0 || id === slides.length - 1
  const caption = bookend ? edition.collection : sections[slide.chapter]
  const subject = id >= 4 && id <= 9 ? slide.title : edition.series
  return `<header class="y-head"><img src="${crest}" alt=""><b>${caption}</b><i></i><span>${subject}</span></header>`
}
function painting(file: string) {
  return `<img class="y-scene" src="./cloud/${file}.png" alt="">`
}
function note(copy: string) {
  return `<footer class="y-note">${copy}</footer>`
}
function peak(id: number) {
  return `<div aria-hidden="true" class="y-peak" style="--peak:${id * 50}%"></div>`
}
function stat(value: string, unit: string, label: string) {
  return `<div class="y-stat"><b>${value}</b><span>${unit}</span><h3>${label}</h3></div>`
}
function table(cols: string[], rows: string[][]) {
  return `<table class="y-table"><thead><tr>${cols.map((x) => `<th>${x}</th>`).join('')}</tr></thead>
 <tbody>${rows.map((row) => `<tr class="${row.at(-1) === '未达标' ? 'below' : ''}">${row.map((c) => `<td>${c}</td>`).join('')}</tr>`).join('')}</tbody></table>`
}
function cover() {
  return `${painting('scroll')}<div class="y-intro"><div class="y-year">${edition.year}<i></i><span>手记</span></div>
 <h1>${edition.title.join('<br>')}</h1>
 <div class="y-author"><span>创作者</span><b>${edition.author}</b><i></i><time>${edition.date}</time></div></div>`
}
function results() {
  const hits = score.rows.filter((row) => row.at(-1) === '达标').length
  return `<div class="y-content y-score">
 <aside><div class="y-moon"><div>${stat(String(hits), '/ ' + score.rows.length, score.summary[0])}</div></div>
 <p data-step="1">${score.summary.slice(1).join('<br>')}</p></aside>
 ${table(score.columns, score.rows)}</div>${note(score.note)}`
}

function adoption() {
  const lo = Math.floor(Math.min(...trend.series, trend.target) / 2) * 2
  const hi = Math.ceil(Math.max(...trend.series, trend.target) / 2) * 2 + 2
  const x = (i: number) => 103 + (i * 1433) / (trend.series.length - 1)
  const y = (v: number) => 340 - ((v - lo) / (hi - lo)) * 320
  const coords = trend.series.map((v, i) => [x(i), y(v)])
  const line = coords
    .map(([cx, cy], i) => {
      if (!i) return `M${cx} ${cy}`
      const [px, py] = coords[i - 1],
        mid = (px + cx) / 2
      return `C${mid} ${py} ${mid} ${cy} ${cx} ${cy}`
    })
    .join(' ')
  const delta = trend.series.at(-1)! - trend.baseline
  const ticks = Array.from({ length: 5 }, (_, i) => lo + ((hi - lo) * i) / 4)
  return `<div class="y-content y-adoption">
 <div class="y-curve-key"><h3>${trend.legend}（%）</h3>
 <div>${trend.unit} <b>${delta.toFixed(1)}</b> 个百分点</div></div>
 <svg viewBox="0 0 1670 418" role="img" aria-label="${trend.legend}">
 <defs><linearGradient id="wash" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#479987" stop-opacity=".53"/><stop offset="1" stop-color="#89bb95" stop-opacity=".06"/></linearGradient></defs>
 ${ticks.map((t) => `<path stroke="#ccc7b6" stroke-width="1.5" d="M103 ${y(t)}H1536"/><text x="18" y="${y(t) + 8}">${+t.toFixed(1)}</text>`).join('')}
 <path d="${line} V340 H103Z" fill="url(#wash)" class="y-wash"/>
 <path d="M103 ${y(trend.target)}H1536" stroke="#a74429" stroke-width="2.6" stroke-dasharray="10 8"/>
 <text x="1603" y="${y(trend.target) + 9}" class="y-target">目标 ${trend.target}</text>
 <path class="y-path" d="${line}" fill="none" stroke="#165d4e" stroke-width="6" pathLength="1"/>
 ${coords
   .map(
     ([cx, cy], i) => `<g style="--i:${i}">
 <circle cx="${cx}" cy="${cy}" r="8.5" fill="${trend.series[i] >= trend.target ? '#ae492f' : '#165d4e'}" stroke="#fff9ef" stroke-width="3"/>
 <text x="${cx}" y="${cy + (trend.series[i] < trend.target && cy - y(trend.target) < 46 ? 48 : -23)}" class="y-value">${trend.series[i]}</text>
 <text x="${cx}" y="393">${i + 1}月</text></g>`,
   )
   .join('')}
 </svg>
 <div class="y-months" data-step="1">${trend.actions.map(([m, title, copy]) => `<div><time>${m} 月</time><b>${title}</b>${copy}</div>`).join('')}</div></div>${note(trend.note)}`
}

function overview() {
  const d = portfolio
  return `<div class="y-content y-index">
 ${d.periods
   .map(
     (
       [begin, live, end],
       i,
     ) => `<article style="--i:${i}"><div><h3>${slides[i + 4].title}</h3><b>${d.results[i]}</b></div>
 <section class="y-calendar">${Array.from({ length: 12 }, (_, m) => `<span class="${m + 1 < begin || m + 1 > end ? 'empty' : m + 1 < live ? 'build' : 'live'}">${m + 1}</span>`).join('')}</section></article>`,
   )
   .join('')}
 <div class="y-legend"><small>月份</small>${d.key.map((s) => `<span>${s}</span>`).join('')}</div></div>`
}
function programPage() {
  const d = program
  function row(batch: typeof d.before, i: number) {
    return `<div class="y-row" ${i ? 'data-step="1"' : ''}><h3>${d.labels[i]}</h3>
 ${batch.map(([lot, n]) => `<div style="flex:${n}" class="${lot === d.focus ? 'rush' : ''}">${lot}<small>${n} min</small></div>`).join('')}</div>`
  }
  return `<div class="y-content y-order">
 <section><h3>${d.resource}</h3><div class="y-axis">${d.axis.map((x) => `<time>${x}</time>`).join('')}</div>
 ${row(d.before, 0)}${row(d.after, 1)}</section>
 <aside>${stat(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside>
 </div>${note(d.note)}`
}
function compute() {
  const d = rendering
  return `<div class="y-content y-compute">
 <aside>${stat(d.number, d.unit, d.label)}<p data-step="1">${d.story}</p></aside>
 <section>${d.tests
   .map(
     ([title, before, after, unit], i) => `<article style="--i:${i}"><h3>${title}</h3>
 ${[before, after]
   .map(
     (
       v,
       k,
     ) => `<div><span>${d.compare[k]}</span><i style="--size:${(100 * v) / Math.max(before, after)}%"></i>
 <b>${v} <small>${unit}</small></b></div>`,
   )
   .join('')}</article>`,
   )
   .join('')}</section>
 </div>${note(d.note)}`
}
function archive() {
  const d = storyboard
  return `<div class="y-content y-archive"><section>
 <div><span>${d.labels[0]}</span><h3>${d.question}</h3></div>
 <div><span>${d.labels[1]}</span><p>${d.answer.replaceAll('。', '。<br>')}</p></div>
 <div data-step="1"><span>${d.labels[2]}</span><b>${d.source}</b>　${d.version}</div>
 </section><aside>${d.notes.map(([v, l, p], i) => `<div ${i ? 'data-step="1"' : ''}>${stat(v, '', l)}<p>${p}</p></div>`).join('')}</aside>
 </div>${note(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<div class="y-content y-chain">
 <div class="y-duration"><span>${d.label}</span><b>${d.before}</b><i></i><b>${d.after}</b>${d.unit}
 <p>${d.summary}</p></div>
 <div class="y-process">${d.steps
   .map(
     ([name, copy], i) => `<article style="--i:${i}" ${i === 3 ? 'data-step="1"' : ''}>
 <h3>${name}</h3><p>${copy.replace(/[、，]/, '$&<br>')}</p></article>`,
   )
   .join('')}</div>
 </div>${note(d.note)}`
}
function warning() {
  const d = soundcheck
  return `<div class="y-content y-warning"><section>
 <h3>${d.screening}</h3>${d.events
   .map(
     ([time, title, copy], i) => `<article style="--i:${i}">
 <time>${time}</time><i></i><b>${title}</b><p>${copy}</p></article>`,
   )
   .join('')}
 </section><aside>${stat(d.finding, '', d.label)}
 <p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
function hours() {
  const d = timeBudget,
    total = d.jobs.reduce((sum, [, value]) => sum + value, 0)
  const rows = d.jobs.map(([title, hours, saved, n], i) => [
    `<i class="y-key y-key-${i}"></i>${title}`,
    saved + ' h',
    String(n),
    hours + ' h',
  ])
  return `<div class="y-content y-hours">
 <aside>${stat(total.toLocaleString('en-US'), d.unit, d.label)}
 <div class="y-bands">${d.jobs
   .map(
     ([, h], i) => `<span style="flex:${h}"><b>${((100 * h) / total).toFixed(1)}%</b>
 <i class="y-key-${i}"></i></span>`,
   )
   .join('')}</div></aside>
 ${table(d.cols, rows)}</div>${note(d.note)}`
}
function goals() {
  return `<div class="y-content y-scrolls">${outlook.goals
    .map(
      ([name, value, unit, label, copy, when], i) => `
 <article style="--i:${i}">${peak(i)}
 <h3>${name}</h3>${stat(value, unit, label)}<p>${copy.replace('，', '，<br>')}</p>
 <footer data-step="1">${when}</footer></article>`,
    )
    .join('')}</div>`
}
function plan() {
  return `${painting('portal')}<div class="y-plan">
 <h3>${outlook.kicker}</h3><h1>${outlook.headline.join('<br>')}</h1>
 ${outlook.milestones.map(([date, copy]) => `<div><time>${date}</time><span>${copy}</span></div>`).join('')}</div>`
}
function thanks() {
  return `${painting('moon')}<div class="y-end"><h1>${edition.thanks}</h1><i></i><p>${edition.farewell}</p></div>`
}
const views = [
  cover,
  results,
  adoption,
  overview,
  programPage,
  compute,
  archive,
  keyframes,
  warning,
  hours,
  goals,
  plan,
  thanks,
]
export function cloudPage(id: number) {
  const slide = slides[id]
  const node = document.createElement('section')
  node.className = 'page landscape'
  node.dataset.page = String(id + 1)
  node.setAttribute('aria-label', slide.title)
  const heading = id > 0 && id < 11 ? `<h2>${slide.headline || slide.title}</h2>` : ''
  node.innerHTML = mast(id) + heading + views[id]()
  return node
}
