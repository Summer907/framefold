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

const sequence = (n: number, render: (i: number) => string) =>
  Array.from({ length: n }, (_, i) => render(i)).join('')
const label = (n: number) => String(n).padStart(2, '0')
const blue = '#92daff',
  amber = '#ffc494',
  violet = '#b9adff'
const point = (cx: number, cy: number, angle: number, r: number) => [
  cx + Math.sin(angle) * r,
  cy - Math.cos(angle) * r,
]
const star = (x: number, y: number, r = 12, color = blue) => `<g transform="translate(${x} ${y})">
 <circle r="${r * 1.4}" fill="${color}" opacity=".12"/>
 <path d="M0 -15 Q1 -1 13 0 Q1 1 0 15 Q-1 1 -13 0 Q-1 -1 0 -15" transform="scale(${r / 15})" fill="${color}"/>
 <circle fill="#fff" r="${r * 0.16}"/></g>`

// Each position represents one of the ten pages between cover and closing plan.
function progressOrbit(id: number) {
  return `<svg class="a-orbit" viewBox="0 0 1920 320" fill="none">
 ${[694, 735, 762].map((radius, i) => `<circle cx="1660" cy="-550" r="${radius}" stroke="#a1d7ff" opacity="${i === 1 ? 0.37 : 0.13}"/>`).join('')}
 ${sequence(10, (i) => {
   const [x, y] = point(1660, -550, Math.PI + 0.415 - i * 0.073, 735)
   return id === i + 1
     ? star(x, y, 17, amber)
     : `<circle cx="${x}" cy="${y}" r="3.2" fill="${i < id ? blue : '#5d769a'}"/>`
 })}
 </svg>`
}

function mast(id: number) {
  const topic = id >= 4 && id <= 9
  const intro = id === 0 || id === 12
  return `<header class="a-mast"><img src="${mark}" alt=""><b>${intro ? edition.collection : sections[slides[id].chapter]}</b><i></i>
 ${topic ? slides[id].title : edition.series}</header>`
}
function still(image: string) {
  return `<img class="a-still" src="./stars/${image}.webp" alt="">`
}
function cover() {
  return `${still('title')}<video aria-hidden="true" muted playsinline loop preload="none" poster="./stars/title.webp"><source src="./stars/flight.webm" type='video/webm; codecs="vp9"'></video>
 <div class="a-cover">
 <div class="a-date"><strong>${edition.year}<svg viewBox="0 0 162 72" aria-hidden="true"><ellipse cx="81" cy="36" rx="84" ry="13" transform="rotate(-21 81 36)" fill="none" stroke="currentColor" stroke-width="1.4"/>${star(142, 5, 7, amber)}</svg></strong>
 <span>MOTION<br>STUDIES</span></div>
 <h1><span>${edition.title[0]}</span><br>${edition.title[1]}</h1>
 <div class="a-author">创作者<b>${edition.author}</b><i></i><time>${edition.date}</time></div></div>`
}
function plan() {
  return `${still('dawn')}<div class="a-plan"><h3>${outlook.kicker}</h3><h1>${outlook.headline.join('<br>')}</h1></div>
 <ol class="a-dates">${outlook.milestones.map(([date, text]) => `<li><time>${date}</time>${text}</li>`).join('')}</ol>`
}
function thanks() {
  return `${still('return')}<div class="a-thanks"><span>THANK YOU</span><h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
function note(copy: string) {
  return `<footer class="a-note">${copy}</footer>`
}
function metric(n: string, unit: string, copy: string) {
  return `<div class="a-value"><strong>${n}</strong><em>${unit}</em><h3>${copy}</h3></div>`
}
// The tick marks share the same angular coordinate system as the data.
function dial(n: number, r: number, weight: number) {
  return sequence(n, (i) => {
    const theta = (i * 2 * Math.PI) / n
    return `<path d="M${point(0, 0, theta, r)} L${point(0, 0, theta, r - (i % weight ? 6 : 17))}" stroke="currentColor" opacity="${i % weight ? 0.36 : 0.81}" stroke-width="2"/>`
  })
}
function results() {
  const d = score,
    n = d.rows.length
  const hit = d.rows.filter((row) => row.at(-1) === '达标').length
  return `<div class="a-panel a-results">
 <section><div class="a-dial"><svg viewBox="-230 -230 460 460" aria-hidden="true">
 ${dial(n * 24, 217, 6)}
 <circle r="153" stroke="#8bcaff33" fill="none"/>
 ${sequence(n, (i) => {
   const color = d.rows[i].at(-1) === '达标' ? blue : amber
   const [x, y] = point(0, 0, (Math.PI * 2 * (i + 0.5)) / n, 183)
   return `<circle r="183" fill="none" pathLength="${n}" stroke="${color}" stroke-width="5" stroke-dasharray=".954 ${n}" transform="rotate(${-90 + ((i + 0.023) * 360) / n})"/>${star(x, y, 20, color)}`
 })}
 </svg>${metric(String(hit), '/ ' + n, d.summary[0])}</div>
 <p data-step="1">${d.summary.slice(1).join('<br>')}</p></section>
 <table><thead><tr>${d.columns.map((t) => `<th>${t}</th>`).join('')}</tr></thead>
 <tbody>${d.rows.map((row, i) => `<tr style="--n:${i}" class="${row.at(-1) === '未达标' ? 'a-low' : ''}">${row.map((v) => `<td>${v}</td>`).join('')}</tr>`).join('')}</tbody></table></div>${note(d.note)}`
}
function adoption() {
  const d = trend
  const lo = Math.floor(Math.min(...d.series, d.target) / 2) * 2
  const hi = Math.ceil((Math.max(...d.series, d.target) + 1) / 2) * 2
  const x = (i: number) => 77 + (i * 1510) / (d.series.length - 1)
  const y = (v: number) => 324 - (274 * (v - lo)) / (hi - lo)
  const path = d.series.map((v, i) => `${i ? 'L' : 'M'}${x(i)},${y(v)}`).join('')
  const first = d.series.findIndex((v) => v >= d.target)
  return `<div class="a-panel a-trend">
 <div><h3>${d.legend}（%）</h3><b>${d.unit} <strong>+${(d.series.at(-1)! - d.baseline).toFixed(1)}</strong> 个百分点</b></div>
 <svg viewBox="0 0 1688 400" role="img" aria-label="${d.legend}">
 <defs><linearGradient id="orbital-sea" x2="0" y2="1"><stop stop-color="#51baff" stop-opacity=".36"/><stop offset="1" stop-color="#556fff" stop-opacity=".02"/></linearGradient></defs>
 ${sequence(6, (i) => {
   const v = lo + ((hi - lo) * i) / 5
   return `<path d="M77 ${y(v)}H1587" stroke="#b4ddff36"/><text x="24" y="${y(v) + 8}">${+v.toFixed(1)}</text>`
 })}
 <path d="${path}V324H77Z" fill="url(#orbital-sea)"/>
 <path d="M77 ${y(d.target)}H1587" stroke="${amber}" stroke-dasharray="7 9" stroke-width="2"/>
 <text x="164" y="${y(d.target) - 16}" fill="${amber}">目标 ${d.target}%</text>
 <path d="${path}" class="a-trace" fill="none" stroke="${blue}" stroke-width="4.5" pathLength="1"/>
 ${d.series
   .map(
     (
       v,
       i,
     ) => `<g style="--n:${i}">${i === first ? `<path d="M${x(i)} ${y(v)}V324" stroke="${amber}" stroke-dasharray="3 5"/>${star(x(i), y(v), 22, amber)}` : `<circle cx="${x(i)}" cy="${y(v)}" r="6.7" fill="#10224a" stroke="${blue}" stroke-width="4"/>`}
 <text class="a-data" x="${x(i)}" y="${y(v) + (v < d.target && d.target - v < 2 ? 42 : -23)}">${v}</text>
 <text x="${x(i)}" y="378" fill="${i === first ? amber : 'currentColor'}">${i + 1}月</text></g>`,
   )
   .join('')}
 </svg>
 <div class="a-actions" data-step="1">${d.actions.map(([m, b, p]) => `<article><time>${m} 月</time><b>${b}</b>${p}</article>`).join('')}</div></div>${note(d.note)}`
}
function calendar() {
  const d = portfolio
  return `<div class="a-panel a-calendar"><div class="a-key">${d.key.map((t) => `<span>${t}</span>`).join('')}</div>
 <div class="a-months"><b>${d.columns[0]}</b><section>${sequence(12, (i) => `<span>${label(i + 1)}</span>`)}</section><b>${d.columns[1]}</b></div>
 ${d.periods
   .map(
     ([s, go, end], i) => `<article style="--n:${i}">
 <b>${slides[i + 4].title}</b><section>
 ${sequence(12, (j) => `<i class="${j + 1 < s || j >= end ? '' : j + 1 < go ? 'a-build' : 'a-run'}${j + 1 === go ? ' a-start' : ''}"></i>`)}
 </section><span>${d.results[i]}</span></article>`,
   )
   .join('')}</div>`
}
function schedule() {
  const d = program
  const length = (items: typeof d.before) => items.reduce((acc, item) => acc + item[1], 0)
  const total = length(d.before)
  const row = (
    items: typeof d.before,
    i: number,
  ) => `<div class="a-lots" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>
 ${items.map(([key, n]) => `<div style="flex:${n}" class="${key === d.focus ? 'a-rush' : ''}">${key}<small>${n} min</small></div>`).join('')}</div>`
  const paths = d.before.map(([key, n], i) => {
    const left = (length(d.before.slice(0, i)) / total) * 1000
    const right =
      (length(
        d.after.slice(
          0,
          d.after.findIndex(([k]) => k === key),
        ),
      ) /
        total) *
      1000
    const w = (n / total) * 1000,
      color = key === d.focus ? amber : blue
    return `<path d="M${left} 0 C${left} 127 ${right} 83 ${right} 210h${w}C${right + w} 83 ${left + w} 127 ${left + w} 0Z" fill="${color}" fill-opacity="${key === d.focus ? 0.29 : 0.076}" stroke="${color}" stroke-opacity=".6"/>`
  })
  return `<div class="a-panel a-program"><section><h3>${d.resource}</h3>
 <div class="a-time">${d.axis.map((v) => `<time>${v}</time>`).join('')}</div>
 ${row(d.before, 0)}<svg viewBox="0 0 1000 210" aria-hidden="true" data-step="1">${paths.join('')}</svg>${row(d.after, 1)}</section>
 <aside>${metric(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside></div>${note(d.note)}`
}
function throughput() {
  const d = rendering
  return `<div class="a-panel a-power"><aside>${metric(d.number, d.unit, d.label)}<p data-step="1">${d.story}</p></aside>
 <section>${d.tests
   .map(
     ([title, a, b, unit], i) => `<article style="--n:${i}"><h3>${title}</h3>
 ${[a, b].map((v, j) => `<div><span>${d.compare[j]}</span><div><i style="width:${(v / Math.max(a, b)) * 100}%"></i></div><b>${v} <small>${unit}</small></b></div>`).join('')}</article>`,
   )
   .join('')}</section></div>${note(d.note)}`
}

function archive() {
  const d = storyboard
  return `<div class="a-panel a-archive"><section>
 <article><span>${d.labels[0]}</span><h3>${d.question}</h3></article>
 <article><span>${d.labels[1]}</span><p>${d.answer.replace('。', '。<br>')}</p></article>
 <article data-step="1"><span>${d.labels[2]}</span><b>${d.source}</b>　${d.version}</article></section>
 <aside>${d.notes.map(([n, label, p], i) => `<article ${i ? 'data-step="1"' : ''}>${metric(n, '', label)}<p>${p}</p></article>`).join('')}</aside></div>${note(d.rule)}`
}
function keyframes() {
  const d = selection
  const points = [
    [177, 114],
    [598, 58],
    [1019, 100],
    [1440, 40],
  ]
  return `<div class="a-panel a-keyframes"><div class="a-change">${d.label}<strong>${d.before}</strong><i></i><strong>${d.after}</strong>${d.unit}<p>${d.summary}</p></div>
 <section><svg viewBox="0 0 1688 155" aria-hidden="true">
 <path d="M${points.slice(0, 3).join(' L')}" stroke="${blue}" pathLength="1" fill="none" stroke-width="2" class="a-trace"/>
 <path data-step="1" d="M${points[2]}L${points[3]}" stroke="${amber}" stroke-width="2"/>
 ${points.map(([x, y], i) => `<g ${i === 3 ? 'data-step="1"' : ''}>${star(x, y, 28, i === 3 ? amber : blue)}</g>`).join('')}</svg>
 ${d.steps.map(([title, p], i) => `<article style="--n:${i}" ${i === 3 ? 'data-step="1"' : ''}><h3><small>${label(i + 1)}</small>${title}</h3><p>${p.replace(/[、，]|对照后/, '$&<br>')}</p></article>`).join('')}</section>
 </div>${note(d.note)}`
}
function alertPage() {
  const d = soundcheck
  const minutes = d.events.map(([stamp]) => {
    const [h, m] = stamp.split(':').map(Number)
    return h * 60 + m
  })
  const end = minutes.at(-1)!,
    start = minutes[0]
  const ticks = minutes.map((minute) => point(0, 0, (minute * Math.PI) / 30, 198))
  return `<div class="a-panel a-soundcheck"><div class="a-dial">
 <svg viewBox="-266 -266 532 532" aria-hidden="true">${dial(60, 240, 5)}
 <circle r="198" stroke="#c1e0ff57" stroke-width="2" fill="none"/>
 <path d="M${ticks[0]} A198 198 0 ${end - start > 30 ? 1 : 0} 1 ${ticks.at(-1)}" stroke="${blue}" stroke-width="5" class="a-trace" fill="none" pathLength="1"/>
 ${ticks.map(([x, y], i) => star(x, y, 21, i === 0 ? amber : blue)).join('')}
 </svg>${metric(String(end - start), '分钟', '试音用时')}</div>
 <section><h3>${d.screening}</h3>
 ${d.events.map(([time, b, p], i) => `<article style="--n:${i}"><time>${time}</time><b>${b}</b><p>${p}</p></article>`).join('')}</section>
 <aside>${metric(d.finding, '', d.label)}<p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
function hours() {
  const d = timeBudget,
    total = d.jobs.reduce((s, [, v]) => s + v, 0)
  const colors = [blue, violet, amber, '#ed99d8']
  return `<div class="a-panel a-hours">
 <section>${metric(total.toLocaleString('en-US'), d.unit, d.label)}
 <div>${d.jobs.map(([name, n], i) => `<i style="flex:${n};color:${colors[i]}" title="${name}"></i>`).join('')}</div></section>
 <table><thead><tr>${d.cols.map((c) => `<th>${c}</th>`).join('')}</tr></thead>
 <tbody>${d.jobs.map(([name, n, h, v], i) => `<tr style="--n:${i};--color:${colors[i]}"><td><i></i>${name}</td><td>${h} h</td><td>${v}</td><td>${n} h</td></tr>`).join('')}</tbody></table></div>${note(d.note)}`
}
function planet(id: number) {
  const colors = [blue, amber, violet]
  const color = colors[id]
  const orbits = sequence(
    id + 1,
    (i) =>
      `<ellipse rx="${122 - 17 * i}" ry="${28 + 8 * i}" transform="rotate(${-23 + i * 27})" stroke="${color}" stroke-width="1.6" opacity=".73"/>`,
  )
  return `<svg viewBox="-140 -94 280 188" fill="none" aria-hidden="true">
 <defs><radialGradient id="a-planet-${id}" cx=".8" cy=".87" r=".92">
 <stop stop-color="#061029"/><stop offset=".55" stop-color="#0a1424"/><stop offset=".96" stop-color="${color}"/><stop offset="1" stop-color="#fbffff"/></radialGradient></defs>
 <circle r="64" fill="url(#a-planet-${id})"/>${orbits}${star(85, -63, 15, color)}${star(-102, 54, 8, color)}</svg>`
}
function goals() {
  return `<div class="a-panel a-goals">${outlook.goals
    .map(
      (
        [name, v, unit, copy, p, date],
        i,
      ) => `<article style="--n:${i}">${planet(i)}<h3>${name}</h3>${metric(v, unit, copy)}
 <p>${p.replace('，', '，<br>')}</p><footer data-step="1">${date}</footer></article>`,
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
export function starPage(id: number) {
  const slide = slides[id]
  const page = document.createElement('section')
  page.className = 'page cosmos'
  page.dataset.page = String(id + 1)
  page.setAttribute('aria-label', slide.title)
  const heading =
    id > 0 && id < 11
      ? `<div class="a-sky" aria-hidden="true" style="--turn:${(id - 5) * 3}deg">${progressOrbit(id)}</div>
 <h2>${slide.headline || slide.title}</h2>`
      : ''
  page.innerHTML = mast(id) + heading + layouts[id]()
  return page
}
