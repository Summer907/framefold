import { bridge, medal, ornament } from './threads'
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
  const project = id >= 4 && id <= 9
  const brand = id === 0 || id === 12
  const chapter = brand ? edition.collection : sections[slides[id].chapter]
  return `<header class="s-mast"><img src="${mark}" alt=""><b>${chapter}</b><i></i>
    <span>${project ? slides[id].title : edition.series}</span></header>`
}
function still(image: string) {
  return `<img class="s-still" alt="" src="./silk/${image}.webp">`
}
function caption(copy: string) {
  return `<footer class="s-caption">${copy}</footer>`
}
function metric(value: string, unit: string, text: string) {
  return `<div class="s-stat"><strong>${value}</strong><em>${unit}</em><h3>${text}</h3></div>`
}
function table(headers: string[], rows: string[][]) {
  return `<table class="s-table"><thead><tr>${headers.map((h) => `<th>${h}</th>`).join('')}</tr></thead>
    <tbody>${rows
      .map(
        (row, i) => `<tr style="--n:${i}" class="${row.at(-1) === '未达标' ? 's-low' : ''}">
    ${row.map((v) => `<td>${v}</td>`).join('')}</tr>`,
      )
      .join('')}</tbody></table>`
}
function cover() {
  return `${still('title')}<video aria-hidden="true" muted playsinline loop preload="none" poster="./silk/title.webp">
  <source src="./silk/flight.webm" type='video/webm; codecs="vp9"'></video>
  <div class="s-cover">
    <div class="s-dateline"><strong>${edition.year}</strong><i></i>MOTION STUDIES</div>
    <h1>${edition.title.join('<br>')}</h1>
    <div class="s-info">创作者<b>${edition.author}</b><i></i><time>${edition.date}</time></div>
  </div>`
}
function plan() {
  return `${still('chrysalis')}<div class="s-plan"><h3>${outlook.kicker}</h3>
    <h1>${outlook.headline.join('<br>')}</h1>
    ${outlook.milestones.map(([date, copy]) => `<div><time>${date}</time>${copy}</div>`).join('')}
  </div>`
}
function thanks() {
  return `${still('bloom')}<div class="s-end"><div class="s-dateline">THANK YOU<i></i></div>
    <h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}

function results() {
  const count = score.rows.filter((r) => r.at(-1) === '达标').length
  return `<div class="s-body s-results">
    <aside><div class="s-medal">${medal(score.rows.map((row) => row.at(-1) === '达标'))}
     ${metric(String(count), '/ ' + score.rows.length, score.summary[0])}</div>
    <p data-step="1">${score.summary.slice(1).join('<br>')}</p></aside>
    ${table(score.columns, score.rows)}</div>${caption(score.note)}`
}

function adoption() {
  const d = trend
  const lo = Math.floor(Math.min(...d.series, d.target) / 2) * 2
  const hi = Math.ceil((Math.max(...d.series, d.target) + 1) / 2) * 2
  const x = (i: number) => 67 + (i * 1030) / (d.series.length - 1)
  const y = (n: number) => 402 - (362 * (n - lo)) / (hi - lo)
  const crossing = d.series.findIndex((v) => v >= d.target)
  const path = d.series.map((v, i) => `${i ? 'L' : 'M'}${x(i)},${y(v)}`).join(' ')
  return `<div class="s-body s-trend">
    <section><h3>${d.legend}（%）</h3><svg viewBox="0 0 1150 484" role="img" aria-label="${d.legend}">
    <defs><linearGradient id="s-gradient" x1="0" x2="0" y1="0" y2="1">
      <stop stop-color="#ffbf68" stop-opacity=".38"/><stop offset="1" stop-color="#dc5f32" stop-opacity="0"/>
    </linearGradient></defs>
    ${Array.from({ length: 6 }, (_, i) => {
      const v = lo + ((hi - lo) * i) / 5
      return `<path d="M67 ${y(v)}H1097" stroke="#fff0db32"/><text x="22" y="${y(v) + 9}">${+v.toFixed(1)}</text>`
    }).join('')}
    <path class="s-draw" d="${path}V402H67Z" fill="url(#s-gradient)"/>
    <path d="M67 ${y(d.target)}H1097" stroke="#e89275" stroke-width="2" stroke-dasharray="8 8"/>
    <text x="141" y="${y(d.target) - 18}" fill="#ff9b7d">目标 ${d.target}%</text>
    <path class="s-trace" d="${path}" fill="none" stroke="#ffd698" stroke-width="5" pathLength="1"/>
    ${d.series
      .map(
        (v, i) => `<g style="--n:${i}">
    ${
      i === crossing
        ? `<path d="M${x(i)} ${y(v)}V402" stroke="#ffcb7e" opacity=".53" stroke-dasharray="4 5" stroke-width="2"/>
    <circle cx="${x(i)}" cy="${y(v)}" r="17" stroke="#ffca83" fill="#f4aa4855" class="s-signal"/>`
        : ''
    }
    <circle cx="${x(i)}" cy="${y(v)}" r="7" fill="#241619" stroke="#ffda9f" stroke-width="4"/>
    <text class="s-val" x="${x(i)}" y="${y(v) + (v < d.target && y(v) - y(d.target) < 58 ? 48 : -23)}">${v}</text>
    <text x="${x(i)}" y="459" fill="${i === crossing ? '#ffda9a' : 'currentColor'}">${i + 1}月</text></g>`,
      )
      .join('')}</svg></section>
    <aside>${metric((d.series.at(-1)! - d.baseline).toFixed(1), '个百分点', d.unit)}
    <div data-step="1">${d.actions.map(([m, t, p]) => `<article><time>${m} 月</time><b>${t}</b><p>${p}</p></article>`).join('')}</div></aside>
  </div>${caption(d.note)}`
}

function calendar() {
  const d = portfolio
  const months = Array.from({ length: 12 }, (_, i) => i + 1)
  return `<div class="s-body s-calendar">
  <div class="s-key">${d.key.map((text) => `<span>${text}</span>`).join('')}</div>
  <div class="s-months"><span>${d.columns[0]}</span><div>${months.map((n) => `<span>${n}月</span>`).join('')}</div><span>${d.columns[1]}</span></div>
  ${d.periods
    .map(
      ([start, live, end], i) => `<article style="--n:${i}">
    <b>${slides[i + 4].title}</b><div class="s-track s-draw">${months.map((n) => `<i class="${n < start || n > end ? '' : n < live ? 's-pre' : 's-run'}"></i>`).join('')}</div>
    <span>${d.results[i]}</span></article>`,
    )
    .join('')}</div>`
}

function schedule() {
  const d = program
  const total = d.before.reduce((s, [, n]) => s + n, 0)
  const row = (items: typeof d.before, i: number) =>
    `<div class="s-lots" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>${items
      .map(
        ([label, n]) =>
          `<div style="flex:${n}" class="${label === d.focus ? 's-urgent' : ''}">${label}<small>${n} min</small></div>`,
      )
      .join('')}</div>`
  function left(items: typeof d.before, name: string) {
    return items
      .slice(
        0,
        items.findIndex(([key]) => name === key),
      )
      .reduce((s, [, n]) => s + n, 0)
  }
  return `<div class="s-body s-program"><section><h3>${d.resource}</h3>
  <div class="s-time">${d.axis.map((v) => `<time>${v}</time>`).join('')}</div>
  ${row(d.before, 0)}
  <svg viewBox="0 0 1000 175" aria-hidden="true" data-step="1">
  ${d.before
    .map(([label, n]) => {
      const a = left(d.before, label),
        b = left(d.after, label)
      return Array.from({ length: 24 }, (_, i) => {
        const from = (1000 * (a + ((i + 0.5) * n) / 24)) / total,
          to = (1000 * (b + ((i + 0.5) * n) / 24)) / total
        return `<path stroke="${label === d.focus ? '#ffce81' : '#ae8374'}" opacity="${label === d.focus ? 0.64 : 0.34}"
       stroke-width="2" fill="none" d="M${from} 0C${from} 97 ${to} 78 ${to} 175"/>`
      }).join('')
    })
    .join('')}</svg>${row(d.after, 1)}
  </section><aside>${metric(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside></div>${caption(d.note)}`
}

function throughput() {
  const d = rendering
  return `<div class="s-body s-through"><aside>${metric(d.number, d.unit, d.label)}
   <p data-step="1">${d.story}</p></aside><section>
   ${d.tests
     .map(
       ([title, a, b, unit], i) => `<article style="--n:${i}"><h3>${title}</h3>
    ${[a, b]
      .map(
        (
          v,
          j,
        ) => `<div><span>${d.compare[j]}</span><div><i class="s-draw" style="width:${(v * 100) / Math.max(a, b)}%"></i></div>
    <b>${v} <small>${unit}</small></b></div>`,
      )
      .join('')}</article>`,
     )
     .join('')}
    </section></div>${caption(d.note)}`
}
function archive() {
  const d = storyboard
  return `<div class="s-body s-archive"><section>
   <article><span>${d.labels[0]}</span><h3>${d.question}</h3></article>
   <article><span>${d.labels[1]}</span><p>${d.answer.replace('。', '。<br>')}</p></article>
   <article data-step="1"><span>${d.labels[2]}</span><b>${d.source}</b>　${d.version}</article>
  </section><aside>${d.notes.map(([n, t, p], i) => `<article ${i ? 'data-step="1"' : ''}>${metric(n, '', t)}<p>${p}</p></article>`).join('')}</aside></div>
  ${caption(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<div class="s-body s-selection"><div class="s-minutes">
    ${d.label}<strong>${d.before}</strong><i></i><strong>${d.after}</strong>${d.unit}<p>${d.summary}</p></div>
    <section>${d.steps
      .map(
        ([title, text], i) => `<article style="--n:${i}" ${i === 3 ? 'data-step="1"' : ''}>
    ${i ? bridge() : ''}<span>0${i + 1}</span><h3>${title}</h3><p>${text.replace(/[、，]|对照后/, '$&<br>')}</p></article>`,
      )
      .join('')}</section>
  </div>${caption(d.note)}`
}
function alertPage() {
  const d = soundcheck
  return `<div class="s-body s-soundcheck"><section><h3>${d.screening}</h3>
    ${d.events.map(([time, h, copy], i) => `<article style="--n:${i}"><time>${time}</time><i></i><b>${h}</b><p>${copy}</p></article>`).join('')}</section>
    <aside>${metric(d.finding, '', d.label)}<p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
const palette = ['#ffdb9e', '#ed9865', '#d46952', '#b3889c']
function hours() {
  const d = timeBudget
  const total = d.jobs.reduce((s, [, n]) => s + n, 0)
  const rows = d.jobs.map(([name, v, h, n], i) => [
    `<i style="color:${palette[i]}"></i>${name}`,
    h + ' h',
    String(n),
    v + ' h',
  ])
  let start = 0
  const arcs = d.jobs.map(([, v], i) => {
    const n = (v / total) * 100
    const part = `<circle cx="275" cy="275" r="229" pathLength="100" stroke="${palette[i]}" stroke-width="36"
     stroke-dasharray="${Math.max(0, n - 0.5)} 100" stroke-dashoffset="${-start}"/>`
    start += n
    return part
  })
  return `<div class="s-body s-hours"><aside><svg viewBox="0 0 550 550" fill="none" aria-hidden="true">
  <g transform="rotate(-90 275 275)">${arcs.join('')}</g>
  <circle cx="275" cy="275" r="266" stroke="#e3b680" stroke-width="10" stroke-dasharray="1 6.96"/>
  <circle cx="275" cy="275" r="199" stroke="#b48359"/></svg>
  ${metric(total.toLocaleString('en-US'), d.unit, d.label)}</aside>${table(d.cols, rows)}</div>${caption(d.note)}`
}

function goals() {
  return `<div class="s-body s-goals">${outlook.goals
    .map(
      ([name, v, unit, label, copy, when], i) => `
  <article style="--n:${i}">${ornament(i)}<h3>${name}</h3>${metric(v, unit, label)}
    <p>${copy.replace('，', '，<br>')}</p><footer data-step="1">${when}</footer></article>`,
    )
    .join('')}</div>`
}

const layouts = [
  cover,
  results,
  adoption,
  calendar,
  schedule,
  throughput,
  archive,
  keyframes,
  alertPage,
  hours,
  goals,
  plan,
  thanks,
]
export function silkPage(id: number) {
  const slide = slides[id]
  const el = document.createElement('section')
  el.className = 'page silk'
  el.dataset.page = String(id + 1)
  el.setAttribute('aria-label', slide.title)
  const heading = id > 0 && id < 11 ? `<h2>${slide.headline || slide.title}</h2>` : ''
  el.innerHTML = mast(id) + heading + layouts[id]()
  return el
}
