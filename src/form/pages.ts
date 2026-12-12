import emblem from './emblem.svg?inline'
import { typeArt, symbol } from './graphics'
import {
  slides,
  edition,
  sections,
  score,
  trend,
  portfolio,
  program,
  rendering,
  storyboard,
  selection,
  soundcheck,
  timeBudget,
  outlook,
} from '../content'

const aside = (value: string, unit: string, label: string) =>
  `<div class="f-stat"><b>${value}</b><span>${unit}</span><h3>${label}</h3></div>`
const note = (copy: string) => `<footer class="f-source">${copy}</footer>`
function header(id: number) {
  const s = slides[id]
  const label = id === 0 || id === 12 ? edition.collection : sections[s.chapter]
  const detail = id >= 4 && id <= 9 ? s.title : edition.series
  return `<header class="f-head"><img src="${emblem}" alt=""><strong>${label}</strong><i></i><span>${detail}</span></header>`
}

function cover() {
  return `${typeArt(edition.year)}<div class="f-cover-bottom">
 <h1>${edition.title.join('')}</h1>
 <div class="f-author"><p>创作者　<b>${edition.author}</b></p><time>${edition.date}</time></div></div>`
}
function results() {
  const hits = score.rows.filter((row) => row.at(-1) === '达标').length
  return `<div class="f-score">
 <aside class="f-slab cobalt">
  <div class="f-dots">${score.rows.map((row, i) => `<i style="--i:${i}" class="${row.at(-1) === '达标' ? 'pass' : 'fail'}"></i>`).join('')}</div>
  ${aside(String(hits), '/ ' + score.rows.length, score.summary[0])}
  <p data-step="1">${score.summary.slice(1).join('')}</p>
 </aside>
 <table class="f-table"><thead><tr>${score.columns.map((x) => `<th>${x}</th>`).join('')}</tr></thead>
 <tbody>${score.rows.map((row) => `<tr class="${row.at(-1) === '未达标' ? 'alert' : ''}">${row.map((cell) => `<td>${cell}</td>`).join('')}</tr>`).join('')}</tbody></table>
 </div>${note(score.note)}`
}

function trajectory() {
  const top = Math.ceil(Math.max(...trend.series, trend.target)) + 1
  const low = Math.floor(Math.min(...trend.series, trend.target)) - 2
  const level = (value: number) => (100 * (value - low)) / (top - low)
  const interval = Math.max(1, Math.round((top - low) / 5))
  const grid = []
  for (let v = low; v < top; v += interval) {
    grid.push(`<div class="grid-rule" style="bottom:${level(v)}%"><span>${v}</span></div>`)
  }
  const end = trend.series.at(-1)!
  const increase = end - trend.baseline
  return `<div class="f-trend"><figure>
 <h3>${trend.legend} <small>（%）</small></h3>
 <div class="histogram">
   ${grid.join('')}
   <div class="target" style="bottom:${level(trend.target)}%"><span>目标 ${trend.target}%</span></div>
   ${trend.series.map((v, i) => `<div style="--i:${i};height:${level(v)}%" class="column ${v >= trend.target ? 'hit' : ''}"><b class="${v < trend.target && level(trend.target) - level(v) < 11 ? 'inside' : ''}">${v}</b><span>${i + 1}月</span></div>`).join('')}
 </div></figure>
 <aside>${aside((increase > 0 ? '+' : '') + increase.toFixed(1), '个百分点', trend.unit)}
 <div data-step="1">${trend.actions.map(([m, title, p]) => `<div class="f-month"><time>${m} 月</time><b>${title}</b><p>${p}</p></div>`).join('')}</div>
 </aside></div>${note(trend.note)}`
}
function projects() {
  const { columns, key, periods, results } = portfolio
  return `<div class="f-road">
  <div class="f-roster head"><span>${columns[0]}</span><div>${[1, 2, 3, 4].map((n) => `<b>Q${n}</b>`).join('')}</div><span>${columns[1]}</span></div>
  ${periods
    .map(
      ([a, b, c], i) => `<div class="f-roster" style="--i:${i}"><strong>${slides[4 + i].title}</strong>
  <div class="f-track"><i style="grid-column:${a}/${b}"></i><i style="grid-column:${b}/${c + 1}"></i></div>
  <span>${results[i]}</span></div>`,
    )
    .join('')}
 </div><div class="f-keys">${key.map((s) => `<span>${s}</span>`).join('')}</div>`
}

// Connect the same lot across both schedules so a click shows what actually moved.
function sequence() {
  const d = program
  const colors = ['#b5aaff', '#cbd3df', '#d2f625', '#2342f9']
  const total = d.before.reduce((n, [, v]) => n + v, 0)
  const offsets = (items: typeof d.before) =>
    items.map((_, i) => (items.slice(0, i).reduce((n, [, v]) => n + v, 0) / total) * 1000)
  const starts = offsets(d.before),
    ends = offsets(d.after)
  const flows = d.before.map(([lot, time], i) => {
    const x = starts[i],
      y = ends[d.after.findIndex(([name]) => name === lot)],
      w = (time / total) * 1000
    return `<path fill="${colors[i]}" d="M${x},0 C${x},101 ${y},79 ${y},180 h${w} C${y + w},79 ${x + w},101 ${x + w},0Z"/>`
  })
  const blocks = (items: typeof d.before) =>
    items
      .map(([lot, time]) => {
        const i = d.before.findIndex(([name]) => name === lot)
        return `<span style="flex:${time};background:${colors[i]};color:${i === 3 ? 'white' : 'inherit'}">${lot}<small>${time} min</small></span>`
      })
      .join('')
  return `<div class="f-sequence"><figure><h3>${d.resource}</h3><div class="f-sort">
 <div class="f-axis">${d.axis.map((x) => `<time>${x}</time>`).join('')}</div>
 <div class="f-lots"><b>${d.labels[0]}</b>${blocks(d.before)}</div>
 <section data-step="1"><svg viewBox="0 0 1000 180" preserveAspectRatio="none">${flows.join('')}</svg>
 <div class="f-lots"><b>${d.labels[1]}</b>${blocks(d.after)}</div></section>
 </div></figure>
 <aside class="f-slab lime">${aside(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside></div>${note(d.note)}`
}
function infrastructure() {
  return `<div class="f-bench">
 <div class="f-compare">${rendering.tests
   .map(
     ([label, prev, now, unit], i) => `<article style="--i:${i}">
 <h3>${label}</h3>
 <div class="f-bars">${[prev, now].map((v, k) => `<div style="--h:${(v / Math.max(prev, now)) * 100}%"><span>${v} <small>${unit}</small></span><p>${rendering.compare[k]}</p></div>`).join('')}</div>
 </article>`,
   )
   .join('')}</div>
 <p class="f-margin" data-step="1">${symbol(2)}${rendering.story}</p>
 </div>${note(rendering.note)}`
}
function reference() {
  const d = storyboard
  return `<div class="f-reference">
 <section><div class="f-question"><span>${d.labels[0]}</span><h3>${d.question}</h3></div>
 <div class="f-answer"><span>${d.labels[1]}</span><p>${d.answer}</p></div>
 <div class="f-quote" data-step="1"><span>${d.labels[2]}</span><strong>${d.source}</strong>${d.version}</div></section>
 <aside>${d.notes.map(([v, l, p], i) => `<div ${i ? 'data-step="1"' : ''}>${aside(v, '', l)}<p>${p}</p></div>`).join('')}</aside>
 </div>${note(d.rule)}`
}
function transfer() {
  const d = selection
  return `<div class="f-transfer">
 <div class="f-minutes"><b>${d.before}</b>${symbol(2)}<b>${d.after}</b><span>${d.unit}</span>
 <div><h3>${d.label}</h3><p>${d.summary}</p></div></div>
 <div class="f-belt">${d.steps.map(([label, body], i) => `<article style="--i:${i}" ${i === 3 ? 'data-step="1"' : ''}>${symbol(i)}<h3>${label}</h3><p>${body}</p></article>`).join('')}</div></div>${note(d.note)}`
}
function alarm() {
  const d = soundcheck
  return `<div class="f-alarm">
 <div><h3>${d.screening}</h3>
 ${d.events.map(([t, label, p], i) => `<article style="--i:${i}"><time>${t}</time><i></i><b>${label}</b><p>${p}</p></article>`).join('')}</div>
 <aside class="f-slab lilac">
 ${aside(d.finding, '', d.label)}
 <p>${d.summary}</p><p data-step="1">${d.action}</p></aside>
 </div>`
}
function work() {
  const d = timeBudget
  const total = d.jobs.reduce((n, item) => n + item[1], 0)
  const colors = ['#1d38f6', '#b2a7ff', '#d2f625', '#101423']
  let value = 0
  const wedges = d.jobs.map(([, hours], i) => {
    const start = value
    value += (100 * hours) / total
    return `${colors[i]} ${start}% ${value}%`
  })
  return `<div class="f-work">
 <div class="f-disc" style="background:conic-gradient(${wedges.join(',')})">
 <div><b>${total.toLocaleString('en-US')}</b><span>${d.label}</span></div></div>
 <table class="f-table"><thead><tr>${d.cols.map((s) => `<th>${s}</th>`).join('')}</tr></thead>
 <tbody>${d.jobs.map(([title, hours, saved, n], i) => `<tr><td><i style="background:${colors[i]}"></i>${title}</td><td>${saved} h</td><td>${n}</td><td>${hours} h</td></tr>`).join('')}</tbody></table>
 </div>${note(d.note)}`
}
function ambitions() {
  return `<div class="f-goals">${outlook.goals
    .map(
      ([name, value, unit, label, body, when], i) => `<article style="--i:${i}">
 <div>${symbol(i)}<h3>${name}</h3></div>${aside(value, unit, label)}
 <p>${body}</p><footer data-step="1">${when}</footer></article>`,
    )
    .join('')}</div>`
}
function launch() {
  return `<img class="f-still" src="./form-0.png" alt=""><div class="f-launch">
 <h3>${outlook.kicker}</h3><h1>${outlook.headline.join('<br>')}</h1>
 ${outlook.milestones.map(([m, s]) => `<div><time>${m}</time><span>${s}</span></div>`).join('')}</div>`
}
function end() {
  return `<img src="./form-31.95.png" class="f-still" alt="2027"><div class="f-cover-bottom"><h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
const pages = [
  cover,
  results,
  trajectory,
  projects,
  sequence,
  infrastructure,
  reference,
  transfer,
  alarm,
  work,
  ambitions,
  launch,
  end,
]
export function formPage(id: number) {
  const slide = slides[id]
  const node = document.createElement('section')
  node.className = 'page modular'
  node.dataset.page = String(id + 1)
  node.setAttribute('aria-label', slide.title)
  node.innerHTML =
    header(id) + (id > 0 && id < 11 ? `<h2>${slide.headline || slide.title}</h2>` : '') + pages[id]()
  return node
}
