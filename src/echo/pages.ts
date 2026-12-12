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
import {
  arc,
  blue,
  cream,
  each,
  pad,
  persimmon,
  pressing,
  rosette,
  sleeveArt,
  sound,
  teal,
} from './print'
const inks = [teal, persimmon, blue, '#ae6e15', '#715585', '#346296']
const asset = (name: string) => `<img alt="" class="ec-still" src="./echo/${name}.webp">`
const note = (copy: string) => `<footer class="ec-note">${copy}</footer>`
const title = (i: number) => `<h2>${slides[i].headline || slides[i].title}</h2>`
function stamp(side: string) {
  return `<div class="ec-stamp"><img src="${mark}" alt=""><strong>共振</strong><span>RESONANCE</span><i></i><b>SIDE　${side}</b></div>`
}
function cover() {
  return `${asset('title')}<video muted playsinline loop preload="none" aria-hidden="true" poster="./echo/title.webp"><source src="./echo/record.webm" type='video/webm; codecs="vp9"'></video>
 <div class="ec-case ec-face">${sleeveArt()}${stamp('A')}
 <h1>${edition.title[0]}<br><span>${edition.title[1]}</span></h1>
 <div class="ec-year">${edition.year}<small>MOTION<br>STUDIES</small></div>
 <div class="ec-credits"><b>${edition.collection}　/　${edition.series}</b><span>创作者　${edition.author}</span><time>${edition.date}</time></div>
 </div>`
}
function plan() {
  return `${asset('gate')}<div class="ec-case ec-flip">${stamp('B')}
 <div class="ec-half">${rosette(cream, 21, 1.2)}</div>
 <div class="ec-action">${sections[3]}　/　${outlook.kicker}</div>
 <h1>${outlook.headline.join('<br>')}</h1>
 <ol>${outlook.milestones.map(([m, text]) => `<li><time>${m}</time><span>${text}</span></li>`).join('')}</ol>
 <div class="ec-track">${sound(blue, 21)}<b>33 ⅓</b>　STEREO</div>
 </div>`
}
function thanks() {
  return `${asset('return')}<div class="ec-out">${stamp('B')}<h1>${edition.thanks}</h1><p>${edition.farewell}</p></div>`
}
function scorecard() {
  const d = score
  const fields = [1, 2, 4]
  return `<div class="ec-results"><div><strong>${d.rows.filter((row) => row.at(-1) === '达标').length}</strong><span>/ ${d.rows.length}</span></div>
 <section>${title(1)}<p data-step="1">${d.summary.slice(1).join('')}</p></section></div>
 <div class="ec-score">${d.rows
   .map(([name, ...detail], i) => {
     const row = d.rows[i]
     return `<article class="${detail.at(-1) === '达标' ? '' : 'low'}" style="--i:${i}">
 <h3>${name}</h3><strong>${row[3]}</strong>
 ${fields.map((f) => `<div><span>${d.columns[f]}</span><b>${row[f]}</b></div>`).join('')}
 </article>`
   })
   .join('')}</div>${note(d.note)}`
}
function trendPage() {
  const d = trend
  const lo = Math.floor(Math.min(...d.series) - 1)
  const hi = Math.ceil(Math.max(...d.series) + 1)
  const y = (v: number) => 422 - ((v - lo) * 365) / (hi - lo)
  const x = (i: number) => 92 + 136 * i
  const first = d.series.findIndex((v) => v >= d.target)
  return `<div class="ec-trend">${title(2)}
 <div class="ec-trend-stats">${d.unit}<b>+${(d.series.at(-1)! - d.baseline).toFixed(1)}</b>个百分点</div>
 <svg viewBox="0 0 1680 505" role="img" aria-label="${d.legend}，单位为百分比">
 <path d="M31 ${y(d.target)} H1649" stroke="${persimmon}" stroke-width="2" stroke-dasharray="6 5"/>
 <path d="M31 423H1649" stroke="${blue}" stroke-width="2"/>
 ${d.series
   .map((v, i) => {
     const k = i === first ? persimmon : v >= d.target ? teal : blue
     return `<g text-anchor="middle" fill="${k}" transform="translate(${x(i)} 0)">
 <g class="ec-signal" style="--i:${i}">${each(15, (j) => {
   const h = (422 - y(v)) * (1 - Math.pow(Math.abs(j - 7) / 7, 2) * 0.41)
   return `<rect x="${-44 + 6 * j}" y="${422 - h}" height="${h}" width="4.5" rx="2.2"/>`
 })}</g>
 <text y="${y(v) - 18}" stroke="#f8f2e6" stroke-width="10" paint-order="stroke" font-size="32" font-weight="640">${v}</text><text y="469" font-size="25">${i + 1}月</text>
 </g>`
   })
   .join('')}
 <text x="32" y="${y(d.target) - 15}" font-size="25" fill="${persimmon}">目标 ${d.target}%</text></svg>
 <section data-step="1">${d.actions.map(([m, b, text]) => `<div><time>${m} 月</time><b>${b}</b>${text}</div>`).join('')}</section>
 </div>${note(d.note)}`
}
function projects() {
  const d = portfolio
  return `<div class="ec-portfolio">
 <svg viewBox="-414 -417 828 834" role="img" aria-label="创作进度，按月份顺时针排列">
 <circle r="362" stroke="${blue}" stroke-width="1.7" fill="none"/>
 <circle r="100" fill="${blue}"/><circle r="76" stroke="${cream}" stroke-width="1.8" fill="none"/>
 <circle r="15" fill="${cream}"/>
 ${each(
   12,
   (i) => `<g transform="rotate(${i * 30})">
 <path d="M0 -361V-118" stroke="${blue}" opacity=".25"/>
 <g transform="rotate(15) translate(0 -385) rotate(${-i * 30 - 15})"><text text-anchor="middle" y="8" fill="${blue}" font-size="26">${i + 1}月</text></g>
 </g>`,
 )}
 ${d.periods
   .map(([start, launch, end], i) => {
     const r = 332 - i * 39,
       a = (start - 1) * 30 + 1,
       b = (launch - 1) * 30,
       c = end * 30 - 1
     return `<g fill="none" stroke="${inks[i]}" stroke-width="23"><circle r="${r}" opacity=".082"/>
 <path d="${arc(r, a, b - 1)}" stroke-dasharray="3 4"/>
 <path d="${arc(r, b + 1, c)}" class="ec-cut" style="--i:${i}" pathLength="1"/></g>`
   })
   .join('')}
 </svg>
 <section><h2>六组练习，<br>从分镜到放映</h2>
 <div class="ec-key"><i></i>${d.key[0]}<i></i>${d.key[1]}</div>
 ${d.results.map((item, i) => `<article style="--color:${inks[i]}"><b>${pad(i + 1)}</b>${slides[i + 4].title}<span>${item}</span></article>`).join('')}</section></div>`
}
function order() {
  const d = program
  const total = (lots: typeof d.before) => lots.reduce((s, [, n]) => s + n, 0)
  const width = (n: number) => (n * 1510) / total(d.before)
  const band = (
    lots: typeof d.after,
    i: number,
  ) => `<div class="ec-band" ${i ? 'data-step="1"' : ''}><b>${d.labels[i]}</b>
 ${lots.map(([name, n]) => `<div class="${name === d.focus ? 'urgent' : ''}" style="flex:${n}">${name} <time>${n} min</time></div>`).join('')}</div>`
  const tracks = d.before.map(([name, n], i) => {
    const a = width(total(d.before.slice(0, i))),
      b = width(
        total(
          d.after.slice(
            0,
            d.after.findIndex(([v]) => v === name),
          ),
        ),
      )
    const main = name === d.focus
    return `<g fill="none" stroke="${main ? persimmon : teal}" opacity="${main ? 0.91 : 0.44}">${each(
      37,
      (j) => {
        const u = (width(n) * (j + 1)) / 38
        return `<path d="M${a + u} 0C${a + u} 132 ${b + u} 88 ${b + u} 220" stroke-width="${main ? 4 : 2.6}"/>`
      },
    )}</g>`
  })
  return `<div class="ec-schedule"><section><h2>调换课序，<br>运镜提前了 <em>${d.figure}</em> 分钟</h2><p data-step="1">${d.story}</p></section>
 <div class="ec-queue"><h3>${d.resource}</h3><div class="ec-time">${d.axis.map((v) => `<time>${v}</time>`).join('')}</div>
 ${band(d.before, 0)}
 <svg data-step="1" viewBox="0 0 1510 220" aria-hidden="true">${tracks.join('')}</svg>
 ${band(d.after, 1)}</div></div>${note(d.note)}`
}
function meters() {
  const d = rendering
  return `<div class="ec-infer"><div class="ec-vu"><h2>先画近景，<br>预览帧率提高到 <em>${d.number} 倍</em></h2>
 <p data-step="1">${d.story}</p></div>
 <section>${d.tests
   .map(([name, from, to, unit], i) => {
     const stop = Math.max(from, to) * 1.13
     return `<article><h3>${name}</h3><svg viewBox="-245 -43 490 241" aria-hidden="true">
 <g transform="translate(0 194)">
 ${each(49, (j) => `<path transform="rotate(${(j - 24) * 2.85})" d="M0 -216V${j % 6 ? -200 : -188}" stroke="${j > 40 ? persimmon : blue}" stroke-width="${j % 6 ? 2.9 : 5}"/>`)}
 <path d="${arc(178, -68.4, 68.4)}" fill="none" stroke="${blue}" opacity=".28" stroke-width="2"/>
 ${[from, to].map((n, k) => `<path class="ec-pointer" style="--i:${i};--end:${(n / stop - 0.5) * 136.8}deg" fill="${k ? persimmon : blue}" d="M-6 0L0 -208 6 0Z"/>`).join('')}
 <circle r="21" fill="${blue}"/><circle r="8" fill="${cream}"/></g></svg>
 <div>${[from, to].map((v, k) => `<p>${d.compare[k]}<b>${v}</b> ${unit}</p>`).join('')}</div></article>`
   })
   .join('')}</section></div>${note(d.note)}`
}
function reading() {
  const d = storyboard
  return `<div class="ec-reader"><div class="ec-interview">
 ${title(6)}
 <article><span>${d.labels[0]}</span><h3>${d.question}</h3></article>
 <article><span>${d.labels[1]}</span><p>${d.answer.replace('。', '。<br>')}</p></article>
 <article data-step="1"><span>${d.labels[2]}</span><p>${d.source}　${d.version}</p></article>
 </div><aside>${rosette(teal, 15, 1.1)}
 ${d.notes.map(([v, label, copy], i) => `<article ${i ? 'data-step="1"' : ''}><strong>${v}</strong><h3>${label}</h3><p>${copy}</p></article>`).join('')}</aside></div>${note(d.rule)}`
}
function keyframes() {
  const d = selection
  return `<div class="ec-transfer"><section><h2>挑选关键帧</h2>
 <div class="ec-duration"><b>${d.before}</b>${sound(persimmon, 19)}<b>${d.after}</b><span>${d.unit}</span></div>
 <p>${d.label}，${d.summary}</p>
 </section>
 <ol>${d.steps.map(([step, detail], i) => `<li ${i === 3 ? 'data-step="1"' : ''}><span>${pad(i + 1)}</span><h3>${step}</h3><p>${detail}</p></li>`).join('')}</ol></div>${note(d.note)}`
}
function limit() {
  const d = soundcheck
  const stamps = d.events.map(([stamp]) => {
    const [h, m] = stamp.split(':').map(Number)
    return h * 60 + m
  })
  const early = stamps.at(-1)! - stamps[0]
  const limitAngle = -101 + 202 * (parseFloat(d.finding) / 100)
  return `<div class="ec-soundcheck"><div><h2>开场前<br><em>${early} 分钟</em> 试音</h2>
 <section><h3>${d.screening}</h3>
 ${d.events.map(([stamp, name, copy]) => `<article><time>${stamp}</time><b>${name}</b>${copy}</article>`).join('')}</section></div>
 <aside>
 <svg viewBox="-325 -300 650 376" aria-hidden="true" fill="none">
 ${each(
   13,
   (j) => `<path d="${arc(224 + j * 5, -101, limitAngle)}" stroke="${teal}" stroke-width="3"/>
 <path d="${arc(224 + j * 5, limitAngle, 101)}" stroke="${persimmon}" stroke-width="3"/>`,
 )}
 ${each(51, (i) => `<path d="M0 -297V-308" transform="rotate(${(i * 202) / 50 - 101})" stroke="${blue}" stroke-width="2"/>`)}
 <g transform="rotate(${limitAngle})"><circle cy="-254" r="14" stroke="${cream}" stroke-width="6" fill="${blue}"/></g>
 </svg><strong>${d.finding}</strong><h3>${d.label}</h3>
 <p>${d.summary}</p><p data-step="1">${d.action}</p></aside></div>`
}
function hours() {
  const d = timeBudget
  const total = d.jobs.reduce((s, [, n]) => s + n, 0)
  return `<div class="ec-hours"><h2>一部短片，<br>四个环节共用</h2>
 <div class="ec-total">${total.toLocaleString('en-US')}<span>${d.unit}</span></div>
 <div class="ec-mix">${d.jobs.map(([, n], i) => `<div style="flex:${n};--dye:${inks[i]}">${((100 * n) / total).toFixed(1)}%</div>`).join('')}</div>
 <table><thead><tr>${d.cols.map((col) => `<th>${col}</th>`).join('')}</tr></thead>
 <tbody>${d.jobs.map(([task, n, s, count], i) => `<tr style="--dye:${inks[i]}"><td><i></i>${task}</td><td>${s} h</td><td>${count}</td><td>${n} h</td></tr>`).join('')}</tbody></table>
 </div>${note(d.note)}`
}
function goals() {
  return `<div class="ec-goals">${title(10)}
 <section>${outlook.goals
   .map(
     (
       [name, n, u, label, detail, date],
       i,
     ) => `<article style="--i:${i};--dye:${[persimmon, teal, blue][i]}">
 <div>${pressing(i)}</div><h3>${name}</h3>
 <p>${detail}</p><span data-step="1">${date}</span>
 <div class="ec-target"><b>${n}<small>${u}</small></b>${label}</div></article>`,
   )
   .join('')}</section></div>`
}
const tracks = [
  cover,
  scorecard,
  trendPage,
  projects,
  order,
  meters,
  reading,
  keyframes,
  limit,
  hours,
  goals,
  plan,
  thanks,
]
function margin(i: number) {
  const slide = slides[i]
  return `<header class="ec-bar"><img src="${mark}" alt=""><b>共振</b>
 <span>${sections[slide.chapter]}</span>${i >= 4 && i <= 9 ? `<span>${slide.title}</span>` : ''}</header>
 <div class="ec-spine" aria-hidden="true">RESONANCE <i></i> ${edition.year}　/　${pad(i)}</div>`
}
export function echoPage(i: number) {
  const node = document.createElement('section')
  const inside = i > 0 && i < 11
  node.className = 'page resonance' + (inside ? ' ec-inside' : '')
  node.setAttribute('aria-label', slides[i].title)
  node.dataset.page = String(i + 1)
  node.innerHTML = (inside ? margin(i) : '') + tracks[i]()
  return node
}
