# Framefold · 光影实验

九套网页演示，九支配乐短片。打开同一份《动画创作手记》，按 `T` 就能从折纸飞鸟切到黑胶唱片、星系或水墨山谷。每套主题有 13 页，示例署名、课程、试映记录和数据均为虚构。

![九套主题按切换顺序排列](docs/themes.jpg)

## 先看演示

**[下载完整离线演示包](https://github.com/Summer907/framefold/releases/download/v1.0.0/framefold-demo.zip)** · [版本说明与校验值](https://github.com/Summer907/framefold/releases/tag/v1.0.0)

解压后用 Chrome 或 Edge 打开 `framefold/index.html`。按 `T` 切换风格，按 `R` 直接播放当前主题的短片。九支影片和五段封面动画已随包提供，无需安装开发工具。

## 在本地运行源码

建议使用 Node.js 22.12+ 或 24 和桌面版 Chrome / Edge。在项目根目录运行以下命令。

```sh
npm ci
npm run dev
```

打开终端显示的本机地址。默认主题为《曙光》。在地址末尾加上 `?style=stars#12`，可以直接进入《群星》的放映页。

| 按键 | 功能 |
| --- | --- |
| 方向键、Page Up / Page Down | 前后翻页，逐步揭示内容 |
| T | 切换主题并保持当前页码 |
| G、1–5 | 打开目录、跳到指定章节 |
| F、Home、End | 切换全屏、回到封面、跳到谢幕 |
| R、空格、M、Esc | 从头放映、暂停或继续、静音、跳过影片 |

源码包含静帧与渲染程序，影片文件单独生成。没有可播放影片时，第 12 页继续翻页即可进入第 13 页。浏览器禁用动态效果时，封面保留静帧。

## 从一支短片开始

准备好[渲染工具](film/README.md)后，以下命令可以制作《曙光》并打包离线演示。

```sh
bash film/dawn/render.sh
npm run portable
```

双击 `release/framefold/index.html` 即可放映。移动时请保留整个 `framefold` 文件夹。要通过 HTTP 提供演示，可以用 `npm run build` 生成 `dist/`，再用 `npm run preview` 本地检查。

| 主题 | 参数 | 时长 | 命令 |
| --- | --- | ---: | --- |
| 曙光 | dawn | 56 秒 | `bash film/dawn/render.sh` |
| 共振 | echo | 44 秒 | `bash film/echo/render.sh` |
| 硅光 | photon | 40 秒 | `bash film/photon/render.sh` |
| 群星 | stars | 40 秒 | `bash film/stars/render.sh` |
| 鎏蝶 | silk | 36 秒 | `bash film/silk/render.sh` |
| 潮汐 | tide | 35 秒 | `bash film/render.sh` |
| 构成 | form | 32 秒 | `bash film/form/render.sh` |
| 云岫 | cloud | 36 秒 | `bash film/cloud/render.sh` |
| 晶界 | wafer | 36 秒 | `bash film/wafer/render.sh` |

Vite 启动或构建时会检测 `public/` 下与主题同名的 MP4 和 WebM。添加影片后重启开发服务，或重新打包。封面循环为 `dawn/lens.webm`、`echo/record.webm` 和 `silk`、`stars`、`photon` 目录下的 `flight.webm`。

## 修改内容和画面

- 从 [src/content.ts](src/content.ts) 改标题、署名、图表数据和下一部短片的构想。替换文案时先保留数组长度和表格列数。部分主题的装饰文字、图形和断行写在各自的 `pages.ts` 里。
- 在 [src/main.ts](src/main.ts) 调整主题顺序与翻页行为。[src/film.ts](src/film.ts) 根据视频时间控制放映页的转场。画布按 1920 × 1080 布局，等比适配窗口。
- [折纸飞鸟](src/dawn/mark.svg)同时用于《曙光》的页眉与片尾城市。修改后重新渲染《曙光》，即可同步更新楼群的形状和配色。
- 改年份时留意《构成》《晶界》《鎏蝶》里的数字造型。网页年份不会改变已经渲染到影片中的 2027。《潮汐》把放映页烘焙到前三秒，改动后可以[单独重制片头](film/README.md#单独重制潮汐片头)。
- 读[分镜与制作说明](film/README.md)了解各段的镜头、声音及静帧衔接。[创作练习](docs/animation-prompt.md)提供了一份可供尝试的三维动画创作题目。

![曙光片尾，城市从上方看是一只追星的折纸鸟](docs/finale.jpg)

## 验证

```sh
npx playwright install chromium
npm run check:deck
```

保持 `npm run dev` 正在运行，另开终端运行检查。默认访问 `http://127.0.0.1:5173/`，可用 `URL` 指定地址。脚本逐页检查九套演示的翻页、分步展示和文字边界。九支影片都打包后，运行 `npm run check:films` 可以检查离线版的播放、暂停与结束跳转。

## 素材与授权

Framefold 的演示与渲染源码及配套文档采用 [MIT 许可证](LICENSE)。分发软件副本或其中的重要部分时，请保留版权和许可声明。

字体及 Three.js 的原始许可随附在 [public/licenses](public/licenses/)。云岫的山峰、月夜、长卷和晶界的光谱纹理为生成式图像。影片画面和配乐的制作代码位于 [film](film/)。
