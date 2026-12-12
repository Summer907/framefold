import mark from './mark.svg?inline'
import { chiplet, traces, tray, yieldMap } from './art'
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

const each = (n: number, f: (i: number) => string) =>
  Array.from({ length: n }, (_, i) => f(i)).join('')
const index = (n: number) => String(n + 1).padStart(2, '0')
const orange = '#c34413',
  sea = '#007575',
  ink = '#203539'
function head(id: number) {
  const intro = id === 0 || id === slides.length - 1
  const topic = id >= 4 && id <= 9
  return `<header class="ph-head"><img src="${mark}" alt=""><b>${intro ? edition.collection : sections[slides[id].chapter]}</b><i></i>
 <span>${topic ? slides[id].title : edition.series}</span></header>`
}
function still(file: string) {
  return `<img class="ph-still" alt="" src="./photon/${file}.webp">`
}
function cover() {
  return `${still('title')}<video muted playsinline loop preload="none" aria-hidden="true" poster="./photon/title.webp"><source src="./photon/flight.webm" type='video/webm; codecs="vp9"'></video>
 <div class="ph-cover">
 <div class="ph-date"><strong>${edition.year}</strong><i></i>MOTION STUDIES</div>
 <h1>${edition.title[0]}<br><span>${edition.title[1]}</span></h1>
 <div class="ph-author">创作者<b>${edition.author}</b><i></i><time>${edition.date}</time></div>
 </div>`
}
function plan() {
  return `${still('gate')}<div class="ph-plan">
 <h3>${outlook.kicker}</h3>
 <h1>${outlook.headline.join('<br>')}</h1>
 <ol>${outlook.milestones.map(([m, text]) => `<li><time>${m}</time>${text}</li>`).join('')}</ol></div>`
}
function thanks() {
  return `${still('return')}<div class="ph-thanks"><div class="ph-date">THANK YOU<i></i></div>
 <h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
function note(text: string) {
  return `<footer class="ph-note">${text}</footer>`
}
function value(n: string, unit: string, caption: string) {
  return `<div class="ph-num"><strong>${n}</strong><em>${unit}</em><h3>${caption}</h3></div>`
}
function table(cols: string[], rows: string[][]) {
  return `<table class="ph-table"><thead><tr>${cols.map((c) => `<th>${c}</th>`).join('')}</tr></thead><tbody>
 ${rows.map((row, i) => `<tr class="${row.at(-1) === '未达标' ? 'ph-miss' : ''}" style="--i:${i}">${row.map((c) => `<td>${c}</td>`).join('')}</tr>`).join('')}</tbody></table>`
}
function results() {
  const flags = score.rows.map((row) => row.at(-1) === '达标')
  return `<div class="ph-grid ph-score"><aside>
 ${value(String(flags.filter(Boolean).length), '/ ' + flags.length, score.summary[0])}
 ${tray(flags)}
 <p data-step="1">${score.summary.slice(1).join('<br>')}</p></aside>
 ${table(score.columns, score.rows)}</div>${note(score.note)}`
}
function adoption() {
  const d = trend
  const first = d.series.findIndex((n) => n >= d.target)
  const lo = Math.floor(Math.min(...d.series, d.target) / 2) * 2
  const hi = Math.ceil((Math.max(...d.series, d.target) + 1) / 2) * 2
  const x = (i: number) => 73 + (i * 1060) / (d.series.length - 1)
  const y = (v: number) => 431 - (369 * (v - lo)) / (hi - lo)
  const path = d.series.map((v, i) => `${i ? 'L' : 'M'}${x(i)},${y(v)}`).join('')
  return `<div class="ph-grid ph-trend"><section><h3>${d.legend}（%）</h3>
 <svg viewBox="0 0 1182 520" role="img" aria-label="${d.legend}">
 <defs><linearGradient id="ph-wash" x2="0" y2="1"><stop stop-color="#009397" stop-opacity=".21"/><stop offset="1" stop-color="#009397" stop-opacity=".015"/></linearGradient>
 <pattern id="ph-dots" patternUnits="userSpaceOnUse" height="9" width="9"><circle cx="1" cy="1" r="1" fill="#007575" opacity=".29"/></pattern></defs>
 ${each(6, (i) => {
   const v = lo + ((hi - lo) * i) / 5
   return `<path d="M73 ${y(v)}H1133" stroke="#c8d3cf" stroke-width="1.3"/><text x="22" y="${y(v) + 8}">${+v.toFixed(1)}</text>`
 })}
 ${['ph-wash', 'ph-dots'].map((p) => `<path class="ph-wipe" d="${path}V431H73Z" fill="url(#${p})"/>`).join('')}
 <path d="M73 ${y(d.target)}H1133" stroke="${orange}" stroke-dasharray="7 6" stroke-width="2"/>
 <text x="153" y="${y(d.target) - 15}" fill="${orange}">目标 ${d.target}%</text>
 <path d="${path}" stroke="${sea}" stroke-width="5" pathLength="1" class="ph-track" fill="none" stroke-linejoin="round"/>
 ${d.series
   .map(
     (n, i) => `<g style="--i:${i}">
 ${i === first ? `<path d="M${x(i)} ${y(n)}V431" stroke="${orange}" stroke-dasharray="3 4" stroke-width="1.5"/><rect x="${x(i) - 14}" y="${y(n) - 14}" width="28" height="28" stroke="${orange}" fill="#fbe1d2"/>` : ''}
 <rect x="${x(i) - 6}" y="${y(n) - 6}" width="12" height="12" stroke="${i === first ? orange : sea}" stroke-width="3.5" fill="${i === first ? orange : '#fff'}"/>
 <text x="${x(i)}" y="${y(n) + (n < d.target && d.target - n < 1.5 ? 46 : -24)}" class="ph-reading" fill="${i === first ? orange : ink}">${n}</text>
 <text x="${x(i)}" y="484" fill="${i === first ? orange : 'currentColor'}">${i + 1}月</text></g>`,
   )
   .join('')}
 </svg></section>
 <aside>${value('+' + (d.series.at(-1)! - d.baseline).toFixed(1), '个百分点', d.unit)}
 <section data-step="1">${d.actions.map(([m, k, p]) => `<article><time>${m} 月</time><b>${k}</b><p>${p}</p></article>`).join('')}</section></aside></div>${note(d.note)}`
}
function calendar() {
  const d = portfolio
  return `<div class="ph-grid ph-cal">
 <div class="ph-key">${d.key.map((k) => `<span>${k}</span>`).join('')}</div>
 <div class="ph-months"><b>${d.columns[0]}</b><div>${each(12, (i) => `<span>${i + 1}月</span>`)}</div><b>${d.columns[1]}</b></div>
 ${d.periods
   .map(
     (
       [start, release, end],
       i,
     ) => `<article style="--i:${i}"><b>${slides[4 + i].title}</b><div class="ph-wipe">
 ${each(12, (m) => `<i class="${m + 1 < start || m >= end ? '' : m + 1 < release ? 'ph-test' : 'ph-live'} ${m + 1 === release ? 'ph-begin' : ''}"></i>`)}
 </div><span>${d.results[i]}</span></article>`,
   )
   .join('')}</div>`
}
function schedule() {
  const d = program
  const sum = (batch: typeof d.before) => batch.reduce((s, [, n]) => s + n, 0)
  const total = sum(d.before)
  const row = (
    batch: typeof d.before,
    i: number,
  ) => `<div class="ph-lots" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>
 ${batch.map(([tag, n]) => `<div style="flex:${n}" class="${tag === d.focus ? 'ph-rush' : ''}">${tag}<small>${n} min</small></div>`).join('')}</div>`
  const routes = d.before.map(([tag, n], i) => {
    const a = sum(d.before.slice(0, i)),
      b = sum(
        d.after.slice(
          0,
          d.after.findIndex(([v]) => v === tag),
        ),
      )
    const urgent = tag === d.focus
    return each(urgent ? 9 : 5, (j) => {
      const offset = (n * (j + 1)) / (urgent ? 10 : 6)
      const from = ((a + offset) / total) * 1000,
        to = ((b + offset) / total) * 1000
      const mid = 45 + i * 40 + j * 2.5
      const sign = Math.sign(to - from)
      return `<path pathLength="1" class="ph-track" d="M${from} 0V${mid - 30}l${30 * sign} 30H${to - 30 * sign}l${30 * sign} 30V244" stroke="${urgent ? orange : '#72989c'}" stroke-width="${urgent ? 2.8 : 1.9}" opacity="${urgent ? 0.83 : 0.58}" fill="none"/>`
    })
  })
  return `<div class="ph-grid ph-program"><aside>${value(d.figure, d.unit, d.label)}<p data-step="1">${d.story}</p></aside>
 <section><h3>${d.resource}</h3><div class="ph-time">${d.axis.map((v) => `<time>${v}</time>`).join('')}</div>
 ${row(d.before, 0)}<svg data-step="1" viewBox="0 0 1000 244" aria-hidden="true">${routes.join('')}</svg>${row(d.after, 1)}
 </section></div>${note(d.note)}`
}
function power() {
  const d = rendering
  return `<div class="ph-grid ph-power"><section>${d.tests
    .map(
      ([title, a, b, unit], i) => `<article style="--i:${i}"><h3>${title}</h3>
 ${[a, b].map((v, j) => `<div><span>${d.compare[j]}</span><div><i class="ph-wipe" style="width:${(100 * v) / Math.max(a, b)}%"></i></div><b>${v} <small>${unit}</small></b></div>`).join('')}
 </article>`,
    )
    .join('')}</section>
 <aside>${value(d.number, d.unit, d.label)}
 <p data-step="1">${d.story}</p></aside></div>${note(d.note)}`
}
function archive() {
  const d = storyboard
  return `<div class="ph-grid ph-archive"><section>
 <article><span>${d.labels[0]}</span><h3>${d.question}</h3></article>
 <article><span>${d.labels[1]}</span><p>${d.answer.replace('。', '。<br>')}</p></article>
 <article data-step="1"><span>${d.labels[2]}</span><b>${d.source}</b>　${d.version}</article></section>
 <aside>${d.notes.map(([v, k, text], i) => `<article ${i ? 'data-step="1"' : ''}>${value(v, '', k)}<p>${text}</p></article>`).join('')}</aside></div>${note(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<div class="ph-grid ph-selection"><div class="ph-change">${d.label}<strong>${d.before}</strong><i></i><strong>${d.after}</strong>${d.unit}<p>${d.summary}</p></div>
 <section>${d.steps
   .map(
     ([name, text], i) => `<article style="--i:${i}" ${i === 3 ? 'data-step="1"' : ''}>
 <div><span>${index(i)}</span>${i ? `<svg viewBox="0 0 340 70" aria-hidden="true">${each(5, (j) => `<path d="M0 ${11 + j * 8} H135 l24 24 H340" fill="none" stroke="currentColor" stroke-width="2"/>`)}</svg>` : ''}</div>
 <h3>${name}</h3><p>${text.replace(/[、，]|对照后/, '$&<br>')}</p></article>`,
   )
   .join('')}</section></div>${note(d.note)}`
}
function alertPage() {
  const d = soundcheck
  const minutes = d.events.map(([stamp]) => {
    const [h, m] = stamp.split(':').map(Number)
    return 60 * h + m
  })
  const duration = minutes.at(-1)! - minutes[0]
  const positions = minutes.map((n) => ((n - minutes[0]) * 100) / duration + '%')
  return `<div class="ph-grid ph-alert"><section><h3>${d.screening}</h3>
 <div class="ph-line"><i style="--switched:${positions.at(-2)}"></i>${d.events.map(([time, title, copy], i) => `<article style="left:${positions[i]}"><time>${time}</time><b>${title}</b><p>${copy}</p></article>`).join('')}</div></section>
 <aside>${value(d.finding, '', d.label)}<p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
function hours() {
  const d = timeBudget
  const colors = [sea, '#d2612a', '#4d677c', '#cc9330']
  const rows = d.jobs.map(([name, v, h, n], i) => [
    `<i style="background:${colors[i]}"></i>${name}`,
    h + ' h',
    String(n),
    v + ' h',
  ])
  const total = d.jobs.reduce((s, [, n]) => s + n, 0)
  return `<div class="ph-grid ph-hours">
 <aside>${yieldMap(
   d.jobs.map((j) => j[1]),
   colors,
 )}</aside><section>
 ${value(total.toLocaleString('en-US'), d.unit, d.label)}${table(d.cols, rows)}
 </section></div>${note(d.note)}`
}
function goals() {
  return `<div class="ph-grid ph-goals">${outlook.goals
    .map(
      ([name, n, unit, k, p, date], i) => `<article style="--i:${i}">
 ${chiplet(i)}<h3>${name}</h3>${value(n, unit, k)}<p>${p.replace('，', '，<br>')}</p>
 <footer data-step="1">${date}</footer></article>`,
    )
    .join('')}</div>`
}
const render = [
  cover,
  results,
  adoption,
  calendar,
  schedule,
  power,
  archive,
  keyframes,
  alertPage,
  hours,
  goals,
  plan,
  thanks,
]
export function photonPage(id: number) {
  const slide = slides[id]
  const page = document.createElement('section')
  page.className = 'page photonic'
  page.dataset.page = String(id + 1)
  page.setAttribute('aria-label', slide.title)
  const heading =
    id > 0 && id < 11
      ? `${traces(id - 1)}<h2>${slide.headline || slide.title}</h2><div class="ph-rule"></div>`
      : ''
  page.innerHTML = head(id) + heading + render[id]()
  return page
}
