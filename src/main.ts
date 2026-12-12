import dawnUrl from './dawn/mark.svg?inline'
import sunUrl from './sun.svg?inline'
import emblemUrl from './form/emblem.svg?inline'
import cloudUrl from './cloud/crest.svg?inline'
import waferUrl from './wafer/mark.svg?inline'
import echoUrl from './echo/mark.svg?inline'
import photonUrl from './photon/mark.svg?inline'
import starUrl from './stars/mark.svg?inline'
import silkUrl from './silk/mark.svg?inline'
import './style.css'
import './form/style.css'
import './cloud/style.css'
import './wafer/style.css'
import './silk/style.css'
import './stars/style.css'
import './photon/style.css'
import './echo/style.css'
import './dawn/style.css'
import { dawnPage } from './dawn/pages'
import { icon } from './icons'
import { page, number } from './slides'
import { formPage } from './form/pages'
import { cloudPage } from './cloud/pages'
import { waferPage } from './wafer/pages'
import { echoPage } from './echo/pages'
import { photonPage } from './photon/pages'
import { starPage } from './stars/pages'
import { silkPage } from './silk/pages'
import { slides, sections, edition } from './content'
import * as film from './film'

const pages = document.querySelector<HTMLElement>('#pages')!
const controls = document.querySelector<HTMLElement>('#controls')!
const menu = document.querySelector<HTMLElement>('#index')!
const last = slides.length - 1,
  outlook = last - 1
let current = -1
let step = 0
let steps = 0
let idle = 0
const themes = {
  dawn: { name: '曙光', mark: dawnUrl, render: dawnPage },
  echo: { name: '共振', mark: echoUrl, render: echoPage },
  photon: { name: '硅光', mark: photonUrl, render: photonPage },
  stars: { name: '群星', mark: starUrl, render: starPage },
  silk: { name: '鎏蝶', mark: silkUrl, render: silkPage },
  tide: { name: '潮汐', mark: sunUrl, render: page },
  form: { name: '构成', mark: emblemUrl, render: formPage },
  cloud: { name: '云岫', mark: cloudUrl, render: cloudPage },
  wafer: { name: '晶界', mark: waferUrl, render: waferPage },
}
const order = Object.keys(themes) as film.Theme[]
const defaultTheme: film.Theme = 'dawn'
const motion = matchMedia('(prefers-reduced-motion: reduce)')
const requested = new URLSearchParams(location.search).get('style')
let theme = order.find((key) => key === requested) ?? defaultTheme
const decks = new Map<film.Theme, HTMLElement[]>()
let deck: HTMLElement[]

function nextTheme() {
  return order[(order.indexOf(theme) + 1) % order.length]
}
function selectTheme() {
  const style = themes[theme]
  document.documentElement.dataset.theme = theme
  document.title = edition.year + ' ' + edition.title.join('') + ' · ' + style.name
  document.querySelector<HTMLLinkElement>('link[rel=icon]')!.href = style.mark
  document.querySelector<HTMLMetaElement>('meta[name=theme-color]')!.content = getComputedStyle(
    document.documentElement,
  )
    .getPropertyValue('--paper')
    .trim()
  film.selectTheme(theme)
  if (!decks.has(theme)) {
    const nodes = slides.map((_, id) => style.render(id))
    const loop = nodes[0].querySelector('video')
    if (loop && !film.hasMedia(loop.querySelector('source')?.getAttribute('src') || '')) {
      loop.remove()
    }
    decks.set(theme, nodes)
    if (theme === 'tide') film.plan().then((texture) => nodes[outlook].append(texture))
    if (theme === 'cloud' || theme === 'silk' || theme === 'echo' || theme === 'dawn') {
      const titles = nodes
        .flatMap((node) => Array.from(node.querySelectorAll('h1,h2,h3'), (el) => el.textContent))
        .join('')
      void document.fonts.load('700 64px "Noto Serif SC Variable"', titles)
    }
  }
  deck = decks.get(theme)!
}
function switchTheme() {
  if (film.isPlaying()) return
  const inMenu = !menu.hidden
  const url = new URL(location.href)
  theme = nextTheme()
  if (theme === defaultTheme) url.searchParams.delete('style')
  else url.searchParams.set('style', theme)
  history.replaceState(null, '', url)
  selectTheme()
  go(current, !!step)
  if (inMenu) toggleMenu()
  film.preload()
}
function resize() {
  document.documentElement.style.setProperty(
    '--scale',
    String(Math.min(innerWidth / 1920, innerHeight / 1080)),
  )
}
function chrome() {
  const full = !!document.fullscreenElement
  const other = themes[nextTheme()]
  controls.hidden = film.isPlaying() || !menu.hidden
  controls.innerHTML = `<div class="tools">
 <button data-action="theme" title="切换到「${other.name}」 (T)">${icon('theme', 28)}风格</button>
 <button data-action="mute" title="${film.isMuted() ? '打开声音' : '静音'} (M)">${icon(film.isMuted() ? 'mute' : 'sound')}</button>
 <button data-action="full" title="${full ? '退出全屏' : '全屏'} (F)">${icon(full ? 'exit' : 'full')}</button></div>
 <div class="folio"><button class="menu" data-action="menu" title="目录 (G)">${icon('menu', 27)}目录</button>
 <div class="count">${number(current + 1)}<span>/ ${number(slides.length)}</span></div>
 ${steps ? `<div class="steps" aria-label="第 ${step + 1} 步，共 ${steps + 1} 步"><i></i><i class="${step ? 'done' : ''}"></i></div>` : ''}</div>
 <div class="arrows">
 <button data-action="back" title="上一步 (←)" ${current ? '' : 'disabled'}>${icon('back')}</button>
 ${current === last ? `<button data-action="replay" title="重播彩蛋 (R)">${icon('replay')}</button>` : `<button data-action="next" title="下一步 (→)">${icon('next')}</button>`}</div>`
  if (!film.hasFilm()) {
    controls.querySelector('[data-action="replay"]')?.remove()
    controls.querySelector('[data-action="mute"]')?.remove()
  }
  document
    .querySelectorAll('button[title]')
    .forEach((el) => el.setAttribute('aria-label', el.getAttribute('title')!))
}
function reveal(value: number) {
  step = value
  deck[current].querySelectorAll<HTMLElement>('[data-step]').forEach((el) => {
    const pending = Number(el.dataset.step) > step
    el.classList.toggle('pending', pending)
    el.setAttribute('aria-hidden', String(pending))
  })
  chrome()
}
function syncCover() {
  const loop = pages.querySelector('video')
  if (!loop) return
  if (!menu.hidden || document.hidden || motion.matches) loop.pause()
  // Browsers without VP9 or autoplay keep the first frame as a poster.
  else void loop.play().catch(() => {})
}
motion.addEventListener('change', syncCover)

function go(id: number, complete = false) {
  if (id < 0 || id > last) return
  const fromMovie = film.isPlaying()
  if (fromMovie) film.stop()
  menu.hidden = true
  const prev = current
  current = id
  const node = deck[id]
  steps = node.querySelector('[data-step]') ? 1 : 0
  node.classList.remove('enter')
  pages.querySelector('video')?.pause()
  pages.replaceChildren(node)
  syncCover()
  reveal(complete ? steps : 0)
  if (id !== prev) {
    if (!motion.matches) {
      node.getBoundingClientRect()
      node.classList.add('enter')
      if (id === outlook && theme !== 'echo' && theme !== 'dawn')
        node.animate([{ opacity: 0.2 }, { opacity: 1 }], { duration: 460 })
      if (fromMovie && id === last && theme === 'tide')
        node.animate([{ opacity: 0 }, { opacity: 1 }], { duration: 800 })
    }
  }
  history.replaceState(null, '', '#' + (id + 1) + (step ? '.' + step : ''))
}
function move(dir: number) {
  if (film.isPlaying()) {
    go(dir > 0 ? last : outlook, true)
    return
  }
  if (dir > 0 && current === outlook) {
    replay()
    return
  }
  const next = step + dir
  if (next >= 0 && next <= steps) {
    reveal(next)
    history.replaceState(null, '', '#' + (current + 1) + (step ? '.' + step : ''))
  } else go(current + dir, dir < 0)
}
function replay() {
  if (!film.hasFilm()) {
    if (current === outlook) go(last)
    return
  }
  if (!menu.hidden) menu.hidden = true
  if (current !== outlook) go(outlook, true)
  film.start(() => go(last))
  chrome()
}
function toggleMenu() {
  if (film.isPlaying()) go(outlook, true)
  menu.hidden = !menu.hidden
  syncCover()
  if (!menu.hidden) {
    menu.innerHTML = `<div class="index-title"><img alt="" src="${themes[theme].mark}">演示目录
   <button data-action="menu" title="关闭 (Esc)">${icon('close', 39)}</button></div>
   <div class="contents">${sections
     .map((s, i) => {
       const first = slides.findIndex((slide) => slide.chapter === i)
       return `<div class="chapter"><button data-page="${first}">${s}</button>
      <div>${slides.map((slide, id) => (slide.chapter === i ? `<button data-page="${id}" ${current === id ? 'aria-current="page"' : ''}><span>${number(id + 1)}</span>${slide.title}</button>` : '')).join('')}</div></div>`
     })
     .join('')}</div>
   <div class="legend-keys"><span>← →　逐步翻页</span><span>G　目录</span><span>F　全屏</span>
   <span>T　风格</span><span>M　声音</span><span>空格　播放 / 暂停</span><span>R　重播</span><span>Esc　关闭 / 跳过</span></div>`
    if (!film.hasFilm()) {
      const legend = menu.querySelector('.legend-keys')!
      legend.innerHTML =
        '<span>← →　逐步翻页</span><span>G　目录</span><span>F　全屏</span><span>T　风格</span><span>当前主题使用静帧</span>'
    }
    menu.querySelector<HTMLButtonElement>('[aria-current]')?.focus()
  }
  chrome()
}
async function fullscreen() {
  try {
    if (document.fullscreenElement) await document.exitFullscreen()
    else await document.documentElement.requestFullscreen()
  } catch {
    controls.querySelector<HTMLButtonElement>('[data-action=full]')!.title = '请按 F11 全屏'
  }
}
function act(action: string) {
  switch (action) {
    case 'theme':
      switchTheme()
      break
    case 'menu':
      toggleMenu()
      break
    case 'next':
      move(1)
      break
    case 'back':
      move(-1)
      break
    case 'mute':
      film.mute()
      chrome()
      break
    case 'full':
      void fullscreen()
      break
    case 'pause':
      film.pause()
      break
    case 'skip':
      go(last)
      break
    case 'replay':
      replay()
      break
  }
}
document.addEventListener('click', (e) => {
  const btn = (e.target as Element).closest('button')
  if (btn) {
    if (btn.dataset.page) go(Number(btn.dataset.page))
    else if (btn.dataset.action) act(btn.dataset.action)
  } else if (!menu.hidden) return
  else if (film.isPlaying()) film.revealTransport()
  else if ((e.target as Element).closest('#pages')) move(1)
})
document.addEventListener('keydown', (e) => {
  if (e.altKey || e.ctrlKey || e.metaKey) return
  const k = e.key.toLowerCase()
  if (k === 't' && !e.repeat) {
    e.preventDefault()
    switchTheme()
    return
  }
  if (k === 'tab') return
  if ((k === 'enter' || k === ' ') && document.activeElement?.matches('button:focus-visible'))
    return
  if (!menu.hidden) {
    if (k === 'escape' || k === 'g') {
      e.preventDefault()
      toggleMenu()
    }
    if (['arrowup', 'arrowleft', 'arrowdown', 'arrowright'].includes(k)) {
      e.preventDefault()
      const list = Array.from(menu.querySelectorAll<HTMLButtonElement>('.chapter div button'))
      const offset = ['arrowup', 'arrowleft'].includes(k) ? -1 : 1
      list[
        (list.indexOf(document.activeElement as HTMLButtonElement) + offset + list.length) %
          list.length
      ].focus()
    }
    return
  }
  if (e.repeat) return
  if (['arrowright', 'arrowdown', 'pagedown', 'enter', ' '].includes(k)) {
    if (k === ' ' && film.isPlaying()) film.pause()
    else move(1)
  } else if (['arrowleft', 'arrowup', 'pageup', 'backspace'].includes(k)) move(-1)
  else if (k === 'home') go(0)
  else if (k === 'end') go(last)
  else if (k === 'escape' && film.isPlaying()) go(last)
  else if (k === 'r') replay()
  else if (k === 'f') act('full')
  else if (k === 'm') act('mute')
  else if (k === 'g') toggleMenu()
  else if (/^[1-5]$/.test(k)) go(slides.findIndex((s) => s.chapter === +k - 1))
  else return
  e.preventDefault()
})
function wake() {
  document.body.classList.remove('idle')
  film.revealTransport()
  window.clearTimeout(idle)
  idle = window.setTimeout(() => {
    if (menu.hidden) document.body.classList.add('idle')
  }, 2500)
}
window.addEventListener('pointermove', wake)
window.addEventListener('resize', resize)
document.addEventListener('fullscreenchange', () => {
  chrome()
  resize()
  wake()
})
document.addEventListener('visibilitychange', () => {
  syncCover()
  if (
    document.hidden &&
    film.isPlaying() &&
    !document.querySelector<HTMLVideoElement>('#tide')!.paused
  )
    film.pause()
})
function restore() {
  const [id, step] = location.hash.slice(1).split('.').map(Number)
  go(Number.isInteger(id) && id > 0 && id <= deck.length ? id - 1 : 0, !!step)
}
window.addEventListener('hashchange', restore)
selectTheme()
resize()
restore()
wake()
window.setTimeout(() => {
  // Ask for just the font subsets used by the edition, ahead of the next page.
  const copy = deck.map((node) => node.textContent).join('')
  void document.fonts.load('500 30px "Noto Sans SC Variable"', copy)
  film.preload()
}, 550)
