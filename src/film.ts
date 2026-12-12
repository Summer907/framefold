import { icon } from './icons'
import { makeOutlook, openingKey } from './outlook'
import { bakedKey } from './baked'
import type { Paper } from './fold'

declare const __LOCAL_MEDIA__: string[]
const available = new Set(__LOCAL_MEDIA__)
export function hasMedia(file: string) {
  return available.has(file.replace(/^\.\//, ''))
}
export function hasFilm() {
  return !!path
}

const video = document.querySelector<HTMLVideoElement>('#tide')!
const stage = document.querySelector<HTMLElement>('#cinema')!
const curtain = document.querySelector<HTMLElement>('#curtain')!
const bar = document.querySelector<HTMLElement>('#transport')!
const canDecodeMP4 = !!video.canPlayType('video/mp4; codecs="avc1.640029, mp4a.40.2"')
export type Theme =
  | 'tide'
  | 'form'
  | 'cloud'
  | 'wafer'
  | 'silk'
  | 'stars'
  | 'photon'
  | 'echo'
  | 'dawn'
const customOpening = openingKey() !== bakedKey
const warmed = new Map<Theme, string>()
let loading: AbortController | undefined
let theme: Theme
let path: string
let offset: number
let paper: Paper | undefined
let completed: () => void
let session = 0
let timer = 0
let hideTimer = 0
let pendingPlay = 0
let frameRequest = 0
let outlook: ReturnType<typeof makeOutlook> | undefined
export function plan() {
  return (outlook ??= makeOutlook())
}
export function selectTheme(next: Theme) {
  loading?.abort()
  loading = undefined
  theme = next
  const mp4 = theme + '.mp4'
  const webm = theme + '.webm'
  path =
    canDecodeMP4 && hasMedia(mp4)
      ? './' + mp4
      : hasMedia(webm) && video.canPlayType('video/webm; codecs="vp9, opus"')
        ? './' + webm
        : ''
  offset = theme === 'tide' && customOpening ? 3 : 0
  video.style.transform = ''
  video.removeAttribute('src')
  video.load()
}
export function isPlaying() {
  return !stage.hidden
}
export function isMuted() {
  return video.muted
}
export function mute() {
  video.muted = !video.muted
  updateTransport()
}
function updateTransport() {
  const paused = video.paused
  bar.innerHTML = `<div class="play-tools">
   <button data-action="pause" title="${paused ? '继续' : '暂停'} (Space)">${icon(paused ? 'play' : 'pause')}</button>
   <button data-action="mute" title="${isMuted() ? '打开声音' : '静音'} (M)">${icon(isMuted() ? 'mute' : 'sound')}</button>
   <button data-action="replay" title="重播 (R)">${icon('replay')}</button>
   <button data-action="skip" title="跳过 (Esc)">${icon('skip')}</button>
 </div>`
}
export function revealTransport() {
  if (!isPlaying()) return
  bar.classList.add('visible')
  window.clearTimeout(hideTimer)
  hideTimer = window.setTimeout(() => {
    if (!video.paused) bar.classList.remove('visible')
  }, 1900)
}
function fallback(image: HTMLCanvasElement): Paper {
  const clone = document.createElement('canvas')
  clone.width = image.width
  clone.height = image.height
  clone.getContext('2d')!.drawImage(image, 0, 0)
  return {
    element: clone,
    draw(t) {
      clone.style.clipPath = `circle(${Math.max(0, 1 - t * 1.9) * 110}% at 71% 48%)`
      clone.style.transform = `perspective(1500px) rotateX(${t * 96}deg) rotateZ(${t * 26}deg) scale(${1 + t * 1.3})`
      clone.style.opacity = String(Math.max(0, 1 - t * 2.1))
    },
  }
}
export function preload() {
  if (!hasFilm() || loading) return
  const controller = new AbortController()
  const { signal } = controller
  if (offset && !paper) prepareFold(signal)
  if (location.protocol === 'file:') {
    // A local video can seek directly. Local fetch() is blocked in Chromium.
    if (!isPlaying() && !video.src) video.src = path
    return
  }
  const cached = warmed.get(theme)
  if (cached) {
    if (!isPlaying() && video.src !== cached) video.src = cached
    return
  }
  loading = controller
  // A completed Blob prevents the browser's media preload limit from truncating the warm-up.
  fetch(path, { signal })
    .then((r) => {
      if (!r.ok) throw Error('Video missing')
      return r.blob()
    })
    .then((blob) => {
      if (signal.aborted) return
      const warmURL = URL.createObjectURL(blob)
      warmed.set(theme, warmURL)
      if (!isPlaying()) video.src = warmURL
    })
    .catch(() => {
      if (!signal.aborted && !isPlaying()) video.src = path
    })
    .finally(() => {
      if (!signal.aborted) loading = undefined
    })
}
function prepareFold(signal: AbortSignal) {
  Promise.all([plan(), import('./fold')]).then(([image, { fold }]) => {
    if (signal.aborted || isPlaying() || paper) return
    try {
      paper = fold(image)
      paper.element.addEventListener('webglcontextlost', () => {
        paper = fallback(image)
      })
    } catch {
      paper = fallback(image)
    }
  })
}
function render() {
  if (curtain.hidden) return
  const now = Math.max(0, video.currentTime - offset)
  const progress = Math.min(1, now / 3.35)
  if (theme === 'dawn') {
    // The plate annotations travel with their own lens. Use the film's
    // clock for everything so a buffer stall also freezes the typography.
    const phase = (delay: number, duration: number) => {
      const u = Math.max(0, Math.min(1, (now - delay) / duration))
      return u * u * (3 - 2 * u)
    }
    const heading = curtain.querySelector<HTMLElement>('.dw-intro')
    const progress = phase(0.06, 1.1)
    if (heading) {
      heading.style.opacity = String(1 - progress)
      heading.style.transform = `translateY(${-65 * progress}px)`
    }
    curtain.querySelectorAll<HTMLElement>('.dw-plate').forEach((line, i) => {
      const elapsed = phase(0.16 + 0.15 * i, 1.26)
      line.style.transform = `translate3d(${945 * elapsed}px, ${(10 - 102 * i) * elapsed}px,0) scale(${1 - 0.82 * elapsed},${1 - 0.96 * elapsed})`
      line.style.opacity = String(1 - elapsed ** 3)
    })
    curtain.hidden = now >= 1.8
  } else if (theme === 'echo') {
    // The B-side sleeve slides away on the media clock. A pause or a
    // buffering event freezes the sleeve and stylus in the same positions.
    const t = Math.min(1, now / 1.78)
    const pull = t * t * (2.62 - 1.62 * t)
    curtain.style.transform = `perspective(2500px) translate3d(${-1440 * pull}px, ${110 * pull * pull - 50 * Math.sin(t * Math.PI)}px, ${110 * Math.sin(t * Math.PI)}px) rotate(${-13 * pull}deg) rotateY(${13 * Math.sin(t * Math.PI)}deg)`
    curtain.hidden = t === 1
  } else if (theme !== 'tide') {
    // The plan stays editable, with the text release locked to the film's clock.
    const slow = theme === 'cloud' || theme === 'silk' || theme === 'stars' || theme === 'photon'
    const t = Math.min(1, now / (slow ? 1.12 : 0.64))
    curtain.style.opacity = String((1 - t) ** 2)
    curtain.style.transform = `translateX(${(slow ? -86 : -200) * t * t}px)`
    curtain.hidden = t === 1
  } else if (progress < 0.91) {
    paper?.draw(progress)
    curtain.style.opacity = String(Math.min(1, (0.91 - progress) * 9))
    video.style.transform = `scale(${1 + 0.17 * (1 - progress) ** 2})`
  } else if (!curtain.hidden) {
    curtain.hidden = true
    video.style.transform = ''
  }
  if (!video.paused && isPlaying() && !curtain.hidden) frameRequest = requestAnimationFrame(render)
}
function handleStall() {
  window.clearTimeout(timer)
  if (!isPlaying()) return
  const id = session
  timer = window.setTimeout(() => {
    if (session === id && isPlaying() && !video.paused && video.readyState < 3) completed()
  }, 6000)
}
video.addEventListener('waiting', handleStall)
video.addEventListener('playing', () => {
  clearTimeout(timer)
  cancelAnimationFrame(frameRequest)
  curtain
    .querySelector(
      '.f-still, .y-scene, .w-still, .s-still, .a-still, .ph-still, .ec-still, .dw-still',
    )
    ?.remove()
  render()
  updateTransport()
})
video.addEventListener('ended', () => {
  if (isPlaying()) completed()
})
video.addEventListener('error', () => {
  if (isPlaying()) completed()
})
function play() {
  const id = ++pendingPlay
  video.play().catch((error) => {
    if (id !== pendingPlay || !isPlaying() || error.name === 'AbortError') return
    if (!video.muted) {
      video.muted = true
      play()
    } else completed()
  })
}
export function start(onFinish: () => void) {
  stop()
  completed = onFinish
  const warmURL = warmed.get(theme)
  if (warmURL && video.src !== warmURL) video.src = warmURL
  if (!video.src) video.src = path
  if (video.error) video.load()
  video.currentTime = offset
  // Match the mixes to approximately -18 LUFS during playback.
  video.volume = {
    tide: 0.76,
    form: 0.76,
    cloud: 0.57,
    wafer: 0.65,
    silk: 0.51,
    stars: 0.5,
    photon: 0.5,
    echo: 0.56,
    dawn: 0.62,
  }[theme]
  stage.hidden = false
  bar.classList.remove('visible')
  curtain.hidden = theme === 'tide' && !offset
  curtain.style.opacity = '1'
  curtain.style.transform = ''
  if (theme !== 'tide') {
    const copy = document.querySelector<HTMLElement>('#pages .page')!.cloneNode(true) as HTMLElement
    copy.classList.remove('enter')
    copy.classList.add('release')
    curtain.replaceChildren(copy)
  } else if (!offset) {
    video.style.transform = ''
  } else if (paper) {
    curtain.replaceChildren(paper.element)
    paper.draw(0)
  } else {
    const id = session
    plan().then((image) => {
      if (id !== session || !isPlaying() || paper) return
      paper = fallback(image)
      curtain.replaceChildren(paper.element)
    })
  }
  updateTransport()
  play()
  handleStall()
}
export function pause() {
  if (!isPlaying()) return
  if (video.paused) play()
  else {
    pendingPlay++
    video.pause()
  }
  updateTransport()
  revealTransport()
}
export function stop() {
  session++
  pendingPlay++
  window.clearTimeout(timer)
  window.clearTimeout(hideTimer)
  cancelAnimationFrame(frameRequest)
  video.pause()
  stage.hidden = true
  curtain.replaceChildren()
}
