const paths = {
  theme:
    'M3 10l4.5-7 4.5 7z M4 14h7v7H4z M21 6.5a3.5 3.5 0 1 1-7 0 3.5 3.5 0 0 1 7 0Z M17.5 13l4.5 4.5-4.5 4.5-4.5-4.5z',
  menu: 'M3 3h7v7H3z M14 3h7v7h-7z M3 14h7v7H3z M14 14h7v7h-7z',
  next: 'M9 5l7 7-7 7',
  back: 'M15 5l-7 7 7 7',
  full: 'M4 9V4h5 M15 4h5v5 M20 15v5h-5 M9 20H4v-5',
  exit: 'M4 9h5V4 M15 4v5h5 M20 15h-5v5 M9 20v-5H4',
  sound: 'M3 9h4l5-4v14l-5-4H3z M15.5 8a6 6 0 0 1 0 8 M18.5 5a10 10 0 0 1 0 14',
  mute: 'M3 9h4l5-4v14l-5-4H3z M16 10l5 5m0-5l-5 5',
  close: 'M5 5l14 14M5 19L19 5',
  replay: 'M3 10a9 9 0 1 1 2 8 M3 4v6h6',
  pause: 'M8 5v14M16 5v14',
  play: 'M6 4l13 8L6 20z',
  skip: 'M5 5l11 7L5 19z M19 5v14',
}
export function icon(name: keyof typeof paths, size = 32) {
  return `<svg aria-hidden="true" width="${size}" height="${size}" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round" stroke-width="1.65"><path d="${paths[name]}"/></svg>`
}
