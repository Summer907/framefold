# 影片制作

九套短片都可以从源文件制作。所有命令都从项目根目录运行。先准备 Linux、Bash、C++17 编译器、Python 3.10 或更高版本，以及带 libwebp、libx264、libvpx、libopus 和 AAC 的 FFmpeg。

```sh
npm ci
python3 -m venv .cache/venv
source .cache/venv/bin/activate
python3 -m pip install numpy scipy
```

《潮汐》还需要能使用 WebGL 2 的 Chromium，可运行 `npx playwright install chromium` 安装。可以通过 `CXX`、`FFMPEG` 和 `CHROME` 分别指定编译器、FFmpeg 和浏览器的路径。

每个渲染脚本都在 `.cache/` 下保留分段，并将 MP4、WebM 和相应静帧写入 `public/`。生成后重启开发服务或重新构建。若修改了共用头文件、配色或编译选项，给脚本传入新的缓存目录即可强制重绘，例如 `bash film/dawn/render.sh .cache/second-take`。

## 曙光 · 城市初醒

56 秒底片 `public/dawn.mp4`

[相机](dawn/stage.hpp)从晶圆上方出发，沿匀滑的空间曲线飞入城市。路面的倒影使用镜像相机绘制。凤凰在倒影和天空中共用一套姿态、羽翼和飞行轨迹。临近日出，城市的路灯、窗格和羽毛逐渐染上同一束暖光。

| 时间 | 画面 |
|---|---|
| 0–6 秒 | 放映页的三行计划随三层[镜片](dawn/optics.hpp)收拢。镜头从羽纹沿晶圆的格线进入一颗晶粒。 |
| 6–17 秒 | 光点贴着布线穿过键合线，镜头压低到[街道](dawn/city.hpp)上，楼群和灯光映在街面。 |
| 17–24 秒 | 镜头朝下，倒影中露出一双翼。视线越过街道尽头，在楼宇之间找到正在振翅的[凤凰](dawn/phoenix.hpp)。 |
| 24–42 秒 | 相机升至楼顶，绕过凤凰的侧面。羽翼从冷紫转为琥珀色，太阳在远处天际线升起。 |
| 42–49 秒 | 从上空俯瞰，楼群显出折纸飞鸟的轮廓。松石绿的翼面与紫色尾羽合拢，光迹斜穿鸟身，飞向喙尖前方的四角星。 |
| 49–56 秒 | 标志回到一颗晶粒上。视野退回整片晶圆，52.75 秒起显出[署名](credit.hpp)。网页保留末帧进入致谢。 |

[配乐](dawn/score.py)用振荡器与滤波噪声合成玻璃敲击、弦乐和风声。全片 14 个四秒乐句，6/8 拍，48 kHz 立体声。封面采用八秒无声循环。

```sh
bash film/dawn/render.sh
python3 film/dawn/continuity.py
npm run build
```

[渲染脚本](dawn/render.sh)默认使用三个并行进程，按四秒分段缓存到 `.cache/dawn-film/`，输出两种 1920 × 1080、24 fps 的影片、封面循环和三张静帧。

![楼群从上方拼成折纸飞鸟](../docs/finale.jpg)

网页和城市共用[折纸飞鸟 SVG](../src/dawn/mark.svg)。[转换程序](dawn/facets.py)按绘制顺序读取三角形和色值。[城市渲染器](dawn/city.hpp)据此安排楼群。修改图形时请保持现有坐标范围，每个 `polygon` 使用三对整数坐标及六位十六进制填色。若改变喙尖或星星的位置，还要检查[凤凰的飞行路径](dawn/stage.hpp)。

网页的[开场文字](../src/dawn/pages.ts)使用[视频时钟](../src/film.ts)驱动。单独导出带短片构想的版本时，在安装项目依赖后将 `CHROME` 指向可播放 H.264 的 Chrome 或 Chromium，运行以下命令。导出时只重制开头两秒，其余视频和音轨沿用底片，成片为 `release/dawn-first-light.mp4`。

```sh
npm run portable
node film/echo/sleeve.mjs dawn
```

## 共振 · 唱片的另一面

44 秒底片 `public/echo.mp4`

[相机](echo/space.hpp)沿一条连续路径运动。唱片表面、拾音臂、金属环、芯片和伞状生物都位于同一组三维坐标中。相机的高度、倾角、朝向和飞行速度随时间变化。唱片中心的十一瓣图案先出现在封面上，最后从水母的伞盖中显现。

| 时间 | 视觉与声音 |
|---|---|
| 0–4 秒 | [B 面封套](../src/echo/pages.ts)滑开，[唱臂](echo/groove.hpp)转向晶圆。针尖触及时响起唱针的摩擦声，接着是电钢琴的主题。 |
| 4–10 秒 | 镜头绕过唱头，贴近环形刻槽。一个光点拖着细长的光带飞向[芯片城市](echo/district.hpp)，两侧的晶粒沿各自的垂线升起。 |
| 10–20 秒 | 镜头随弯道倾斜，光点穿过旋转的金属环。两排立柱随节拍升降，刻槽向晶圆中心弯去。 |
| 20–26 秒 | 光点沿斜线上升，越过键合线，在处理器中央停下。低音淡出，发光的脉络从光点周围展开。 |
| 26–38 秒 | [水母](echo/medusa.hpp)的伞盖径向收缩，波动传向口腕和触须。相机绕过它的侧面，周围的小水母陆续浮出城市。 |
| 38–44 秒 | 俯瞰伞盖时，伞缘的起伏逐渐与唱片上的花纹重合。镜头继续后退。41.2 秒起，[署名](credit.hpp)写入影片左下角，末帧延续到网页致谢。 |

[配乐](echo/music.py)为 120 BPM、22 小节、48 kHz 立体声。调频合成模拟电钢琴的簧片，振荡器和滤波噪声合成低音、鼓、合唱、纸张与落针声。全片没有调用外部音视频素材。

```sh
bash film/echo/render.sh
npm run build
```

[渲染脚本](echo/render.sh)按帧号把一条长镜头分成 11 个可续算的文件，默认并行数 `JOBS=3`，缓存路径为 `.cache/echo-film/`。它生成 1080p MP4、1080p WebM、8 秒静音循环和三张静帧，帧率均为 24 fps。

### 带封套的独立成片

网页把可编辑的短片构想叠在底片上。直接打开 `public/echo.mp4` 时可以看到完整唱片和唱臂。若要把网页封套的滑出也保存在成片中，请先安装项目依赖，并将 `CHROME` 指向可播放 H.264 的 Chromium 或 Chrome。

```sh
npm run portable
node film/echo/sleeve.mjs
```

[导出脚本](echo/sleeve.mjs)从本地演示逐帧取得开场两秒，保留剩余画面和完整原始音轨，生成 `release/echo-sleeve.mp4`。

## 硅光 · 铜羽

40 秒成片 `public/photon.mp4`

玻璃盖板下的硅元素符号是镜头的入口。影片结束时，镜头从同一位置退回，原来的 Si 变成一枚凤凰纹章，与网页左上角的标志呼应。

| 时间 | 镜头与实现 |
|---|---|
| 0–5 秒 | [封装](photon/chip.hpp)呈现玻璃边缘、金属触点和多层布线。镜头靠近 [Si 的刻纹](photon/mask.hpp)，从 i 上方的一点穿入。 |
| 5–12 秒 | [晶格](photon/crystal.hpp)按金刚石型结构排列，亮点沿四面体键传播。焦面前后掠过虚化的原子。 |
| 12–20 秒 | [光刻](photon/exposure.hpp)从晶粒纹理拉远至完整晶圆，光束在表面扫出一圈光纹。光束与色彩是艺术化表现。 |
| 20–36 秒 | [铜羽](photon/phoenix.hpp)从晶圆上升起，翅膀从肩部依次展开肘、腕和飞羽。每根羽轴与羽枝按三维曲线绘制，镜头推近后退回全景。 |
| 36–40 秒 | 凤凰收成芯片中心的金色刻纹。36.8 秒起，[共用字形](credit.hpp)将 `MADE BY GPT-6.3 ASTRA` 直接绘入浅色画面。影片末帧同时作为第 13 页的底图。 |

[配乐](photon/music.py)采用 96 BPM、16 小节、48 kHz 立体声。振荡器和滤波噪声合成金属敲击、低鼓、弦乐和笛声。画面由 [C++ 主程序](photon/lightwell.cpp)和[共用绘制程序](silk/light.hpp)在 CPU 上离线渲染。

```sh
bash film/photon/render.sh
npm run build
```

[渲染脚本](photon/render.sh)每 96 帧保存一个分段，默认使用 `.cache/photon-film/` 缓存十个分段和 8 秒的无声循环。`JOBS` 控制并行数，默认值为 3。脚本输出 24 fps 的 1080p MP4、900p WebM 以及封面循环和三张 WebP 静帧。

## 群星 · 视差

40 秒成片 `public/stars.mp4`

```sh
bash film/stars/render.sh
npm run build
```

[制作脚本](stars/render.sh) 将 960 帧分十段渲染，输出 1080p MP4、900p WebM、8 秒静音循环及三个 WebP 静帧。缓存位于 `.cache/stars-film/`，`JOBS` 控制并行任务数，默认值为 3。两种编码均为 24 fps、48 kHz 双声道。

| 时间 | 画面与声音 |
|---|---|
| 0–8 秒 | 短片构想淡出，亮星越过大气层。亮点从左侧掠出，镜头穿过碎冰。 |
| 8–16 秒 | 一颗带环行星和两颗近卫星进入视野。前景卫星遮住星光，低音下行半音。 |
| 16–24 秒 | 暗面与光子环对齐，镜头沿发亮的吸积盘旋转，低频脉冲逐渐密集。 |
| 24–32 秒 | 星点拉出轨迹。穿越后，视野从恒星和尘埃扩展到旋臂。 |
| 32–40 秒 | 镜头拉远，回到封面的旋涡星系，乐句落回 D 大调，冷色署名渐显。 |

[纹理程序](stars/atlas.hpp) 生成尘埃、星云、行星云带和等离子体。[行星段](stars/orbit.hpp) 通过球面和平面求交处理遮挡与环影。[黑洞段](stars/gravity.hpp) 用艺术化的薄透镜近似表现上下弧光。[主程序](stars/voyage.cpp) 投影倾斜的星系盘及 58.5 万颗立体星点，与「鎏蝶」共用[浮点光栅器](silk/light.hpp)。[配乐](stars/music.py) 用叠加合成、调频、滤波噪声与卷积混响生成 120 BPM 的立体声音轨。全部纹理、场景和声音均由本地代码生成。

「群星」从 36.64 秒、「鎏蝶」从 32.8 秒开始淡入 [MADE BY GPT-6.3 ASTRA](credit.hpp)。文字由共用笔画字形直接画在每帧的 RGB 缓冲区内，随末帧一起进入致谢页。

## 鎏蝶 · 夜曲

36 秒成片 `public/silk.mp4`

```sh
bash film/silk/render.sh
npm run build
```

[制作脚本](silk/render.sh) 生成 `public/silk.mp4`（1080p）、`public/silk.webm`（900p）和 `public/silk/`（8 秒静音循环、封面及影片首尾静帧）。影片为 24 fps，配乐为 48 kHz 双声道。程序不使用外部模型、纹理或音频采样。网页把最后一页展望叠在影片首帧上，文字随影片时钟退出，结尾停在同一只蝴蝶与花蕊上。

| 时间 | 画面与声音 |
|---|---|
| 0–6 秒 | 光茧从右侧移到中央，两束反向旋转的丝线松开，低音脉冲与拨弦引出羽化。 |
| 6–12 秒 | 镜头从翅面上的眼斑拉远。前后翅由分段三次贝塞尔曲线塑形，翼尖延迟弯曲，金线沿翅脉聚光。 |
| 12–23 秒 | 镜头跟随蝴蝶进入蓝色花田。花茎、花瓣和悬浮种子随距离改变视差，掠过声跟随振翅。 |
| 23–31 秒 | 五轮花瓣由外向内展开，1,240 只小蝶和光点从花心散开，随后沿数字轮廓聚拢。 |
| 31–36 秒 | 蝶群向镜头飞来，主蝶飞回右侧，和声回落，暖金色署名渐显，接入致谢。 |

[镜头时间轴](silk/nocturne.cpp) 调度[翅面与躯干](silk/butterfly.hpp)、[茧和花田](silk/garden.hpp)及[蝶群字形](silk/swarm.hpp)。[浮点光栅器](silk/light.hpp) 累加丝线和散焦光斑，通过八层图像金字塔扩散亮部，快速运动采用两次时间采样。[配乐程序](silk/music.py) 用非谐波泛音、轻微失谐的弦乐声部和滤波噪声编写 80 BPM 的乐曲，并合成左右声道的混响。

更改 `JOBS` 可以调整并行度。中断后重跑脚本会复用 `.cache/silk-film/` 中仍有效的四秒分段。单独修改配乐无需重绘。以下命令可在首次构建后单独检查 26.7 秒的画面。宽度应为 512 至 7680 之间的 16 的倍数，另可传入起始帧和结束帧（不含）输出 RGB24 序列。

```sh
.cache/silk-film/nocturne 1280 26.7 | ffmpeg -f rawvideo -pixel_format rgb24 -video_size 1280x720 -i pipe:0 -frames:v 1 /tmp/silk.png
```

## 晶界 · 光刻与互连

```sh
bash film/wafer/render.sh
npm run build
```

[渲染脚本](wafer/render.sh) 以每秒 24 帧制作九个四秒分段，可复用 `.cache/wafer-film` 中的进度。成片输出到 `public/wafer.mp4` 和 `public/wafer.webm`。首尾帧同步保存为 `public/wafer/portal.png`、`public/wafer/package.png`。第 12 页文字随播放时钟退出，第 13 页的致谢语在网页中显示。

| 时间 | 画面与实现 |
|---|---|
| 0–8 秒 | 光带扫过放映页晶圆，晶粒由内向外抬升，镜头向中心推进。 |
| 8–16 秒 | 芯片分层悬浮，镜头绕过金属触点进入层间。 |
| 16–26 秒 | 镜头沿光轨穿行电路峡谷，在转弯后翻滚一周。 |
| 26–36 秒 | 晶粒拼成 2027，聚拢成一枚芯片，光线回到封面的冷白色。 |

[crystal.cpp](wafer/crystal.cpp) 复用 [studio.hpp](form/studio.hpp) 的投影和深度缓冲，程序生成两套芯片纹理与多级细节，计算变色反射、发光走线和光晕。封装与电路结构经过艺术化处理。修改年份时，`glyphs` 的四行各代表一个 6 × 9 点阵数字，按行从左上向右下排列。[music.py](wafer/music.py) 将 120 BPM 的玻璃音色、低鼓、和弦与转场合成为 48 kHz 双声道音乐。

## 云岫 · 纸鹤入画

```sh
bash film/cloud/render.sh
npm run build
```

[渲染脚本](cloud/render.sh) 按 1920 × 1080、每秒 24 帧计算九个四秒分段，输出 `public/cloud.mp4`、`public/cloud.webm` 和 `public/cloud/portal.png`。脚本从 `.cache/cloud-film` 复用已完成的分段。更换编译参数时可指定新的缓存目录，命令为 `bash film/cloud/render.sh .cache/cloud-film-v2`。

| 时间 | 画面与实现 |
|---|---|
| 0–2 秒 | 以首帧作为放映页圆窗背景，网页文字跟随影片时钟退出。金色窗沿向画外展开，纸鹤斜穿近景。 |
| 2–13 秒 | 山峰画稿按纵深排列，摄影机随山谷转弯和抬升。云雾遮挡远峰，纸鹤的翅尖随翼根错相摆动。 |
| 13–25 秒 | 纸鹤由白变金，镜头跟随鹤群翻转，星尘与金色细线在三维空间汇成螺旋。 |
| 25–36 秒 | 镜头从月面拉远，水上倒影随风变化。鹤群远去，网页在同一幅月夜画上显出致谢。 |

[valley.cpp](cloud/valley.cpp) 复用 [studio.hpp](form/studio.hpp) 的三角形光栅化、深度缓冲和坐标变换。[music.py](cloud/music.py) 用五声音阶、拨弦、气声、低鼓和立体声混响生成 48 kHz 配乐。放映页和致谢页的文字独立于影片。

替换画稿时保持 [peaks.png](../public/cloud/peaks.png) 为 2172 × 724 的横排三峰透明图集，[moon.png](../public/cloud/moon.png) 为 1672 × 941 的月夜画面，或同步调整渲染器中的采样坐标和纹理尺寸。封面、内页引用 [scroll.png](../public/cloud/scroll.png)。

## 构成 · 机械装置

```sh
bash film/form/render.sh
npm run build
```

脚本在 `.cache/form-film` 内缓存八个四秒分段。它以 2304 × 1296、每秒 24 帧栅格化几何场景，合成 48 kHz 立体声配乐，输出 `form.mp4`、`form.webm` 及首尾静帧 `form-0.png` 和 `form-31.95.png`。中途退出后可以重新运行。可用 `CXX` 和 `FFMPEG` 指定工具路径。

| 时间 | 画面与实现 |
|---|---|
| 0–8 秒 | 页面文字跟随影片时钟淡出。平面圆盘分解成五层转环，镜头穿行其间。 |
| 8–16 秒 | 连续转动的板片和珠链构成螺旋。 |
| 16–24 秒 | 轨道装置展开，金属球和圆弧在深色空间公转。 |
| 24–32 秒 | 构件重组为 2027，静帧接管画面，网页显出致谢语。 |

[machine.cpp](form/machine.cpp) 控制镜头、几何体和运动，[studio.hpp](form/studio.hpp) 计算投影、遮挡和光照，[music.py](form/music.py) 生成节奏与旋律。放映页文案和致谢语由网页排版，编辑时无需重新渲染。

## 单独重制潮汐片头

在项目根目录执行。准备 Node.js、Playwright 的 Chromium、带 libx264 / libvpx / libopus 的 FFmpeg、Python 3 和 NumPy、SciPy。已有 Chrome 可通过环境变量 `CHROME` 指向浏览器可执行文件。Linux 的 Chromium 还需相应桌面运行库和可用的 WebGL 2 或 SwiftShader。

```sh
npm ci
npx playwright install chromium
python3 -m venv .cache/venv
source .cache/venv/bin/activate
python3 -m pip install numpy scipy
mkdir -p .cache/film
ffmpeg -y -ss 3 -i public/tide.mp4 -map 0:v -c copy .cache/film/ocean.mp4
node film/opening.mjs .cache/film
bash film/compose.sh .cache/film
npm run build
```

片头占 72 帧，余下 768 帧以关键帧开头。合成脚本会写入两个影片和 `src/baked.ts`。该文件保存第 12 页文案的签名，避免改稿后播放旧标题。若只改动了图形、位置或字体，也应执行本流程以同步首帧。

## 潮汐 · 从零渲染

准备上述依赖和 C++ 编译器，运行 `bash film/render.sh`。默认中间文件在 `.cache/film`。脚本可复用已完成的 4 秒分段，修改 `film/ocean.cpp` 后重新生成各段。可用 `CXX` 和 `FFMPEG` 指定工具路径。渲染完成后执行 `npm run build`。

| 时间 | 画面与实现 |
|---|---|
| 0–3 秒 | `entry.html` 调用正式放映页的绘制函数。Three.js 与 GLSL 将整页分成 46 条纸带，预渲染透明图层并与海面合成。 |
| 3–12 秒 | 摄影机沿三维曲面前进，从海上越过浪峰下潜，鱼群掠过。 |
| 12–23 秒 | 镜头拉远，显出一头由数十万个曲面采样点构成的鲸。背鳍、胸鳍和尾鳍随游姿变化。 |
| 23–35 秒 | 粒子离开曲面，镜头滚转再浮出海面，逐渐回到纸色。网页接手致谢页。 |

`ocean.cpp` 以秒为时间基准，计算粒子运动和投影，对线性光强缓冲做两级光晕与色调映射。`score.py` 合成 48 kHz 双声道配乐。`compose.sh` 将影片封装为 H.264 / AAC 和 VP9 / Opus 两种格式。
