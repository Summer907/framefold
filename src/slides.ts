import sunUrl from './sun.svg?inline'
import { paint } from './art'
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
} from './content'

export function number(n: number) {
  return String(n).padStart(2, '0')
}
const line = (text: string) => `<p class="note">${text}</p>`
const show = (n: number) => `data-step="${n}"`
function metric(value: string, unit: string, label: string) {
  return `<div class="metric"><b>${value}</b><em>${unit}</em><h3>${label}</h3></div>`
}
function mast(id: number) {
  const { chapter, title } = slides[id]
  const project = id >= 4 && id <= 9
  return `<header class="mast"><img src="${sunUrl}" alt="">${id === 0 || id === 12 ? edition.collection : sections[chapter]}<i class="divider"></i><small>${project ? title : id === 0 || id === 12 ? edition.series : edition.year + '  ·  ' + edition.collection}</small></header>`
}
function cover() {
  return `<div class="cover-copy"><div class="year">${edition.year}<span>MOTION STUDIES</span></div>
 <h1>${edition.title.join('<br>')}</h1><div class="byline">创作者<strong>${edition.author}</strong><i></i><time>${edition.date}</time></div></div>`
}
function results() {
  const total = score.rows.length,
    hit = score.rows.filter((c) => c.at(-1) === '达标').length
  return `<div class="split score">
  <aside><div class="fraction">${hit}<span>/ ${total}</span></div><h3>${score.summary[0]}</h3>
  <p ${show(1)}>${score.summary.slice(1).join('<br>')}</p></aside>
  <table><thead><tr>${score.columns.map((c) => `<th>${c}</th>`).join('')}</tr></thead>
  <tbody>${score.rows.map((row) => `<tr class="${row[4] === '未达标' ? 'miss' : ''}">${row.map((c) => `<td>${c}</td>`).join('')}</tr>`).join('')}</tbody></table>
 </div>${line(score.note)}`
}
function curve() {
  const left = 86,
    bottom = 465,
    right = 1080
  const x = (i: number) => left + ((right - left) * i) / (trend.series.length - 1)
  let floor = Math.floor(Math.min(trend.target, ...trend.series) / 2) * 2
  const top = Math.ceil(Math.max(trend.target, ...trend.series) / 2) * 2
  if (top - floor < 8) floor = top - 8
  const ticks = Array.from({ length: 6 }, (_, i) => +(floor + ((top - floor) * i) / 5).toFixed(1))
  const y = (n: number) => bottom - ((n - floor) * 400) / (top - floor)
  const path = trend.series.map((n, i) => `${i ? 'L' : 'M'}${x(i)} ${y(n)}`).join(' ')
  const end = trend.series.at(-1)!
  const crossing = trend.series.findIndex((v) => v >= trend.target)
  const graph = `<svg class="curve" viewBox="0 0 1150 530" role="img" aria-label="${trend.legend}，${trend.series.join('、')}%">
 <defs><linearGradient id="wash" x1="0" y1="0" x2="0" y2="1"><stop stop-color="#fc5929" stop-opacity=".21"/><stop offset="1" stop-color="#fc5929" stop-opacity="0"/></linearGradient></defs>
 ${ticks.map((n) => `<path d="M${left} ${y(n)}H${right}" stroke="#d2d0c9"/><text x="0" y="${y(n) + 8}">${n}%</text>`).join('')}
 <path fill="url(#wash)" d="${path}V${bottom}H${left}Z"/>
 <path d="M${left} ${y(trend.target)}H${right}" stroke="#505852" stroke-width="2" stroke-dasharray="9 8"/>
 <text x="${left + 4}" y="${y(trend.target) - 13}">目标 ${trend.target}%</text>
 <path class="draw" pathLength="1" d="${path}" stroke="var(--red)" stroke-width="6" stroke-linejoin="round" fill="none"/>
 ${trend.series
   .map(
     (
       v,
       i,
     ) => `<circle cx="${x(i)}" cy="${y(v)}" r="${i === crossing || i === 11 ? 9 : 6}" fill="#fbf9f4" stroke="var(--red)" stroke-width="4"/>
 <text x="${x(i)}" y="514" text-anchor="middle">${i + 1}月</text>${[0, crossing, 11].includes(i) ? `<text x="${x(i)}" y="${y(v) - 27}" class="value" text-anchor="middle">${v}%</text>` : ''}`,
   )
   .join('')}
 </svg>`
  return `<div class="split trend"><figure><h3>${trend.legend}</h3>${graph}</figure><aside>
 ${metric((end - trend.baseline).toFixed(1), '个百分点', trend.unit)}
 <div ${show(1)}>${trend.actions.map((a) => `<div class="action"><em>${a[0]} 月</em><div><b>${a[1]}</b><p>${a[2]}</p></div></div>`).join('')}</div></aside></div>${line(trend.note)}`
}
function overview() {
  const { key, periods, columns, results } = portfolio
  return `<div class="timeline">
 <div class="tlrow tlhead"><span>${columns[0]}</span><div>${[1, 2, 3, 4].map((i) => `<span>Q${i}</span>`).join('')}</div><span>${columns[1]}</span></div>
 ${periods
   .map(
     ([a, b, c], i) => `<div class="tlrow"><b>${slides[4 + i].title}</b>
 <div class="months" style="--delay:${i * 75}ms"><span style="grid-column:${a}/${b}"></span><span style="grid-column:${b}/${c + 1}"></span></div><span>${results[i]}</span></div>`,
   )
   .join('')}
 </div><div class="legend">${key.map((k) => `<span>${k}</span>`).join('')}</div>`
}
function schedule() {
  const d = program
  return `<div class="split schedule"><figure><h3>${d.resource}</h3>
 <div class="jobs">
 ${[d.before, d.after]
   .map(
     (items, k) => `<div class="job" ${k ? show(1) : ''}><b>${d.labels[k]}</b>
 <div>${items.map(([id, len]) => `<span style="flex:${len}" class="${d.focus === id ? 'rush' : ''}">${id}<small>${len} min</small></span>`).join('')}</div></div>`,
   )
   .join('')}
 <div class="axis">${d.axis.map((i) => `<span>${i}</span>`).join('')}</div></div>
 </figure><aside>${metric(d.figure, d.unit, d.label)}<p ${show(1)}>${d.story}</p></aside></div>${line(d.note)}`
}
function service() {
  const d = rendering
  return `<div class="split service"><aside>${metric(d.number, d.unit, d.label)}<p>${d.story}</p></aside>
 <figure><div class="legend">${d.compare.map((t) => `<span>${t}</span>`).join('')}</div>
 ${d.tests
   .map(
     ([name, prev, now, unit], i) => `<div class="bench" ${i === 2 ? show(1) : ''}><b>${name}</b>
 <div>${[prev, now].map((n) => `<div><i style="width:${(n / Math.max(prev, now)) * 74}%"></i>${n} ${unit}</div>`).join('')}</div></div>`,
   )
   .join('')}
 </figure></div>${line(d.note)}`
}
function qa() {
  const d = storyboard
  return `<div class="split qa"><article>
 <small>${d.labels[0]}</small><h3>${d.question}</h3>
 <div><small>${d.labels[1]}</small><p>${d.answer}</p>
 <div class="quote" ${show(1)}><small>${d.labels[2]}</small><strong>${d.source}</strong><span>${d.version}</span></div></div></article>
 <aside>${d.notes.map(([n, label, p], i) => `<div ${i ? show(1) : ''}>${metric(n, '', label)}<p>${p}</p></div>`).join('')}</aside></div>${line(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<div class="split selection"><aside>
 <h3>${d.label}</h3><div class="reduction">${d.before}<span>→</span><b>${d.after}</b><em>${d.unit}</em></div><p>${d.summary}</p></aside>
 <article>${d.steps.map(([key, body], i) => `<div ${i === 3 ? show(1) : ''}><em>${number(i + 1)}</em><b>${key}</b><p>${body}</p></div>`).join('')}</article></div>${line(d.note)}`
}
function warning() {
  const d = soundcheck
  return `<div class="soundcheck"><h3>${d.screening}</h3><div class="events">
 ${d.events.map(([t, label, p]) => `<div><time>${t}</time><i></i><b>${label}</b><p>${p}</p></div>`).join('')}</div>
 <div class="finding">${metric(d.finding, '', d.label)}<p>${d.summary}</p><p ${show(1)}>${d.action}</p></div></div>`
}
function hours() {
  const d = timeBudget
  const total = d.jobs.reduce((n, job) => n + job[1], 0)
  return `<div class="split hours"><aside>${metric(total.toLocaleString('en-US'), d.unit, d.label)}
 <div class="stack">${d.jobs.map(([, n]) => `<i style="flex:${n}"><small>${((n / total) * 100).toFixed(1)}%</small></i>`).join('')}</div></aside>
 <table><thead><tr>${d.cols.map((c) => `<th>${c}</th>`).join('')}</tr></thead><tbody>
 ${d.jobs.map(([name, n, h, count]) => `<tr><td><i></i>${name}</td><td>${h} h</td><td>${count}</td><td>${n} h</td></tr>`).join('')}</tbody></table></div>${line(d.note)}`
}
function goals() {
  return `<div class="goals">${outlook.goals.map(([name, value, unit, label, body, when], i) => `<article style="--delay:${i * 130}ms"><h3>${name}</h3>${metric(value, unit, label)}<p>${body}</p><footer ${show(1)}>${when}</footer></article>`).join('')}</div>`
}
function thanks() {
  return `<div class="cover-copy thanks"><div class="year"><span>THANK YOU</span></div><h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
const views = [
  cover,
  results,
  curve,
  overview,
  schedule,
  service,
  qa,
  keyframes,
  warning,
  hours,
  goals,
  () => '',
  thanks,
]
export function page(id: number) {
  const slide = slides[id]
  const section = document.createElement('section')
  section.className = 'page'
  section.dataset.page = String(id + 1)
  section.setAttribute('aria-label', slide.title)
  if (id === 11) return section
  const content = id > 0 && id < 11
  section.innerHTML =
    mast(id) + (content ? `<h2>${slide.headline || slide.title}</h2>` : '') + views[id]()
  if (id === 0 || id === 12) {
    const art = paint(id ? 'thanks' : 'cover')
    art.className = 'art'
    section.prepend(art)
  }
  return section
}
