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
import { arc, cold, feather, fire, fmt, ink, optic, opticalDefs, rep, sky, triad } from './optics'
import dawn from './mark.svg?inline'

const logo = () => `<span class="dw-logo"><img alt="" src="${dawn}"></span>`
const note = (s: string) => `<footer class="dw-note">${s}</footer>`
const image = (name: string) => `<img alt="" class="dw-still" src="./dawn/${name}.webp">`
const headline = (i: number) => `<h2>${slides[i].headline ?? slides[i].title}</h2>`
const series = ['#0d525d', '#11827e', '#4ac0ad', '#9056ce']

function cover() {
  return `${image('title')}
 <video muted playsinline loop preload="none" aria-hidden="true" poster="./dawn/title.webp"><source src="./dawn/lens.webm" type='video/webm; codecs="vp9"'></video>
 <div class="dw-hero">
 <div class="dw-sign">${logo()}<i></i><span>曙光</span><small>FIRST LIGHT</small></div>
 <div class="dw-title"><div class="dw-year">${edition.year}<i></i><span>MOTION STUDIES</span></div>
 <h1>${edition.title[0]}<br>${edition.title[1]}</h1></div>
 <div class="dw-present"><strong>${edition.collection}　/　${edition.series}</strong><span>创作者　${edition.author}</span><time>${edition.date}</time></div>
 </div>`
}
function plan() {
  return `${image('gate')}<div class="dw-intro">
 <div class="dw-label"><img src="${dawn}" alt="">${sections[3]}<i></i>${outlook.kicker}</div>
 <h1>${outlook.headline.join('<br>')}</h1></div>
 <div class="dw-plan">${outlook.milestones.map(([month, line], i) => `<div class="dw-plate" style="--i:${i}"><time>${month}</time><span>${line}</span><i></i></div>`).join('')}</div>`
}
function thanks() {
  return `${image('return')}<div class="dw-thank">
 ${logo()}<h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
function results() {
  const achieved = score.rows.filter((v) => v.at(-1) === '达标').length
  return `${headline(1)}
 <div class="dw-gauge">${optic('score', achieved / score.rows.length)}
 <div><strong>${achieved}</strong><em>/ ${score.rows.length}</em><h3>${score.summary[0]}</h3></div></div>
 <div class="dw-eval"><table>
 <thead><tr>${score.columns.map((x) => `<th>${x}</th>`).join('')}</tr></thead>
 <tbody>${score.rows.map((row, i) => `<tr style="--i:${i}" class="${row[4] === '达标' ? '' : 'dw-min'}">${row.map((x) => `<td>${x}</td>`).join('')}</tr>`).join('')}</tbody></table>
 <p class="dw-signal" data-step="1">${score.summary.slice(1).join('')}</p></div>
 ${note(score.note)}`
}
function curve() {
  const d = trend
  const x = (i: number) => 72 + 143 * i,
    y = (v: number) => 428 - (v - 89) * 45
  const cross = d.series.findIndex((v) => v >= d.target)
  const points = d.series.map((v, i) => `${x(i)} ${y(v)}`)
  const y0 = y(d.target)
  return `${headline(2)}<div class="dw-net">${d.unit}<strong>+${(d.series.at(-1)! - d.baseline).toFixed(1)}</strong>个百分点</div>
 <div class="dw-graph">
 <svg viewBox="0 0 1712 514" role="img" aria-label="${d.legend}，单位为百分比">
 ${opticalDefs('trend')}
 <path d="M0 440H1712" stroke="#7896bf"/>
 <path d="M0 ${y0}H1712" stroke="${fire}" stroke-dasharray="5 7" stroke-width="2"/>
 <text x="3" y="${y0 - 17}" fill="${fire}" font-size="27">目标 ${d.target}%</text>
 ${d.series
   .map(
     (v, i) => `<g transform="translate(${x(i)} 0)" text-anchor="middle">
 <g class="dw-grow" style="--i:${i}">
 <rect x="-39" y="${y(v) + 5}" width="78" height="${434 - y(v)}" fill="url(#${i === cross ? 'gold' : 'blue'}trend)" opacity=".10"/>
 ${rep(16, (j) => `<path d="M${j * 5 - 37} 439V${y(v) + 9 + j * 0.65}" stroke="${i === cross ? fire : sky}" stroke-width="1.8" opacity="${0.13 + 0.48 * Math.pow(Math.cos(j * 0.29), 2)}"/>`)}</g>
 <text y="488" fill="${ink}" font-size="29">${i + 1}月</text>
 <text y="${y(v) - 27}" class="dw-point" font-size="34" font-weight="650" fill="${i === cross ? fire : ink}">${v.toFixed(1)}%</text></g>`,
   )
   .join('')}
 <path d="M${points.join(' L')}" fill="none" stroke="url(#bluetrend)" stroke-width="5" class="dw-etch" pathLength="1"/>
 ${d.series.map((v, i) => `<circle cx="${x(i)}" cy="${y(v)}" r="${i === cross ? 13 : 8}" fill="${i === cross ? fire : ink}" stroke="white" stroke-width="4"/>`).join('')}
 </svg>
 <div class="dw-actions" data-step="1">${d.actions.map(([month, title, body]) => `<p><time>${month} 月</time><b>${title}</b>${body}</p>`).join('')}</div></div>${note(d.note)}`
}
function projects() {
  const { key, columns, periods, results } = portfolio
  return `${headline(3)}
 <div class="dw-key"><i></i>${key[0]}<i></i>${key[1]}</div>
 <div class="dw-gantt">
 <div class="dw-ticks"><span>${columns[0]}</span><div>${rep(12, (i) => `<span>${i + 1}月</span>`)}</div><span>${columns[1]}</span></div>
 ${periods
   .map(
     ([a, b, c], i) => `<article style="--i:${i}"><h3>${slides[i + 4].title}</h3>
 <div><i style="left:${((a - 1) / 12) * 100}%;width:${((b - a) / 12) * 100}%"></i><i style="left:${((b - 1) / 12) * 100}%;width:${((c - b + 1) / 12) * 100}%"></i></div>
 <strong>${results[i]}</strong></article>`,
   )
   .join('')}
 </div>`
}
function schedule() {
  const d = program
  const sum = (rows: typeof d.before) => rows.reduce((a, [, b]) => a + b, 0)
  const width = (v: number) => (1480 * v) / sum(d.before)
  const band = (
    rows: typeof d.before,
    i: number,
  ) => `<div class="dw-band" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>
 <div>${rows.map(([name, n]) => `<div style="width:${width(n)}px" class="${name === d.focus ? 'dw-urgent' : ''}">${name}<small>${n} min</small></div>`).join('')}</div></div>`
  const flow = d.before
    .map(([name, n], i) => {
      const a = width(sum(d.before.slice(0, i))),
        b = width(
          sum(
            d.after.slice(
              0,
              d.after.findIndex(([v]) => v === name),
            ),
          ),
        )
      const lit = name === d.focus
      return `<g fill="none" stroke="url(#${lit ? 'gold' : 'blue'}lot)" opacity="${lit ? 0.85 : 0.24}">${rep(
        50,
        (j) => {
          const h = ((j + 0.5) * width(n)) / 50
          return `<path d="M${a + h} 0 C${a + h} 134 ${b + h} 34 ${b + h} 174" stroke-width="${lit ? 3.8 : 1.65}"/>`
        },
      )}</g>`
    })
    .join('')
  return `${headline(4)}
 <div class="dw-queue"><h3>${d.resource}</h3><div class="dw-axis">${d.axis.map((v) => `<time>${v}</time>`).join('')}</div>
 ${band(d.before, 0)}<svg viewBox="0 0 1480 174" aria-hidden="true" data-step="1">${opticalDefs('lot')}${flow}</svg>
 ${band(d.after, 1)}<p data-step="1" class="dw-signal">${d.story}</p></div>${note(d.note)}`
}
function performance() {
  const d = rendering
  return `<div class="dw-power"><h2>先画近景，<br>预览帧率提高到</h2>
 <div class="dw-magnify"><strong>${d.number}</strong><em>${d.unit}</em></div>
 <p data-step="1">${d.story.replace('。', '。<br>')}</p></div>
 <div class="dw-beams">${d.tests
   .map(
     ([title, a, b, unit], i) => `<article style="--i:${i}"><h3>${title}</h3>
 ${[a, b].map((n, k) => `<div><span>${d.compare[k]}</span><div><i style="width:${(100 * n) / Math.max(a, b)}%"></i></div><b>${n} <small>${unit}</small></b></div>`).join('')}
 </article>`,
   )
   .join('')}</div>${note(d.note)}`
}
function reading() {
  const d = storyboard
  return `${headline(6)}
 <div class="dw-sheet"><div class="dw-leaf">
 <div>${d.labels[0]}</div><h3>${d.question}</h3><div>${d.labels[1]}</div>
 <p>${d.answer.replace('。', '。<br>')}</p>
 <section data-step="1"><span>${d.labels[2]}</span><b>${d.source}</b><small>${d.version}</small></section>
 </div></div>
 <div class="dw-refs">${d.notes.map(([n, l, s], i) => `<article ${i ? 'data-step="1"' : ''}><strong>${n}</strong><h3>${l}</h3><p>${s}</p></article>`).join('')}</div>
 ${note(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<section class="dw-keyframes"><h2>挑选关键帧</h2><p>${d.label}，${d.summary}</p>
 <ol>${d.steps.map(([step, detail], i) => `<li ${i === 3 ? 'data-step="1"' : ''}><time>${fmt(i + 1)}</time><h3>${step}</h3><span>${detail}</span></li>`).join('')}</ol></section>
 <div class="dw-clock">${optic('hour', d.before / 60, d.after / 60)}<div>
 <div><b>${d.before}</b><em>→</em><b>${d.after}</b></div><h3>${d.unit} / 场</h3>
 </div></div>${note(d.note)}`
}
function warning() {
  const d = soundcheck
  const ratio = parseFloat(d.finding) / 100
  return `${headline(8)}
 <div class="dw-log"><h3>${d.screening}</h3>
 ${d.events.map(([stamp, name, line], i) => `<article style="--i:${i}"><time>${stamp}</time><i></i><b>${name}</b><span>${line}</span></article>`).join('')}</div>
 <div class="dw-warn"><svg viewBox="-342 -258 684 384" aria-hidden="true">
 ${opticalDefs('alarm')}
 ${rep(61, (i) => `<path transform="rotate(${-103 + (206 * i) / 60})" d="M0 -247V${i % 5 ? -237 : -220}" stroke="${i / 60 <= ratio ? ink : cold}" stroke-width="2"/>`)}
 <path d="${arc(212, -103, 103)}" fill="none" stroke="url(#rimalarm)" stroke-width="6"/>
 <path class="dw-etch" pathLength="1" d="${arc(212, -103, -103 + 206 * ratio)}" fill="none" stroke="url(#goldalarm)" stroke-width="9"/>
 </svg><strong>${d.finding}</strong><h3>${d.label}</h3><p>${d.summary}</p>
 <p class="dw-signal" data-step="1">${d.action}</p></div>`
}
function hours() {
  const d = timeBudget,
    total = d.jobs.reduce((a, [, b]) => a + b, 0)
  return `${headline(9)}
 <section class="dw-hours"><div class="dw-spectrum">
 ${d.jobs.map(([title, num], i) => `<div style="flex:${num};--tone:${series[i]}"><span>${title}</span><b>${((num / total) * 100).toFixed(1)}%</b><i></i></div>`).join('')}</div>
 <table><thead><tr>${d.cols.map((c) => `<th>${c}</th>`).join('')}</tr></thead>
 <tbody>${d.jobs.map(([name, n, s, count], i) => `<tr style="--i:${i}"><td><i style="background:${series[i]}"></i>${name}</td><td>${s} h</td><td>${count}</td><td>${n} h</td></tr>`).join('')}</tbody></table></section>
 ${note(d.note)}`
}
function outlookPage() {
  return `${headline(10)}
 ${triad()}<div class="dw-targets">${outlook.goals
   .map(
     ([name, n, u, label, detail, date], i) => `<article style="--i:${i}">
 <div><b>${n}<small>${u}</small></b><span>${label}</span></div>
 <div><h3>${name}</h3><p>${detail}</p><time data-step="1">${date}</time></div></article>`,
   )
   .join('')}</div>`
}
function header(i: number) {
  const slide = slides[i]
  return `<div class="dw-label"><img src="${dawn}" alt=""><span>${sections[slide.chapter]}</span>${i >= 4 && i <= 9 ? `<i></i>${slide.title}` : ''}</div>
 <div class="dw-running" aria-hidden="true"><span>FIRST LIGHT</span><i></i> ${fmt(i + 1)}</div>`
}
const pages = [
  cover,
  results,
  curve,
  projects,
  schedule,
  performance,
  reading,
  keyframes,
  warning,
  hours,
  outlookPage,
  plan,
  thanks,
]
export function dawnPage(id: number) {
  const el = document.createElement('section')
  const inside = id > 0 && id < 11
  el.className = 'page daybreak' + (inside ? ' dw-inside' : '')
  el.dataset.page = String(id + 1)
  el.setAttribute('aria-label', slides[id].title)
  el.innerHTML = (inside ? header(id) + (id === 5 || id === 6 ? feather() : '') : '') + pages[id]()
  return el
}
