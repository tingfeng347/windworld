# 行灯记

从雪桥上的第一盏灯走起。你可以跟着罗盘去找下一座灯台，也可以乘缆车回看雪谷、放飞纸鹤探路，或在集市上空放飞亲手画的天灯。四境共有 12 张地图，按 **T** 就能在同一位置切换实景与 ASCII。

[**直接开玩**](https://tingfeng347.github.io/windworld/wayfarer/) · [下载离线版](https://github.com/tingfeng347/windworld/releases/download/assets-v1/wayfarer-v1-b8d1a92f6eb9.html) · [本地构建](#运行网页) · [游玩指南](游玩指南.md) · [复用示例](#复用示例) · [模型、画面与存档](#模型画面与存档) · [检查](#检查)

[<img src="preview/snow-light.webp" width="49%" alt="风雪垭口，实景">](preview/snow-light.webp)
[<img src="preview/snow-ink.webp" width="49%" alt="风雪垭口，同一帧的 ASCII 画面">](preview/snow-ink.webp)

## 运行网页

从仓库根目录构建。需要 Python 3.9+ 和接受 Clang 或 GCC 参数的 C++20 编译器。默认调用 `c++`，可用 `CXX` 指定编译器。游戏自带着色器缓存，常规构建无需下载模型或安装 Dawn。

```sh
python3 games/wayfarer/build.py
# 需要本地网址时再启动服务
python3 games/wayfarer/serve.py
```

- 双击生成的 `out/wayfarer/index.html` 就能离线玩。模型、声效、着色器和首屏雪岭都内嵌在文件里。源码目录的同名文件是构建模板。
- 预览地址为 [http://127.0.0.1:4347/](http://127.0.0.1:4347/)。预览服务只监听本机，支持 `--folder` 和 `--port`，只对游戏页面和离线脚本提供 GET、HEAD。
- 静态站点使用同一轮构建的 `index.html` 和 `worker.js`，放入独立目录。入口以 `/` 或 `/index.html` 结尾。页面使用 UTF-8，脚本使用 JavaScript 的响应类型。不要在上传过程中改写 HTML，否则离线副本的完整性检查会失败。
- HTTPS 或受支持的本机地址可以在标题点「离线」保存页面。脚本把副本和版本按目录隔离，更新后可在标题应用新版。进度、相簿独立于页面缓存。换浏览器、换地址、移动文件或清理网站数据前先导出游记。

浏览器需要启用硬件加速并支持 WebGPU 或能渲染浮点缓冲的 WebGL 2。引擎先请求 WebGPU，初次取不到设备时尝试 WebGL 2。调试时可用 `?renderer=webgl` 单独验证后者。

## 复用示例

**试玩一段完整流程。** 标题选「开始旅程」，按空格找灯台，用 G 沿路漫游，走近后按 E 点灯。按 J 打开游记，放大罗盘预览下一站，按 Esc 取消。原目标应当保留。再确认新目标，切换画风，检查路线和已点亮的灯。

| 想借用的做法 | 从这里读起 | 换一款游戏时要核对 |
| --- | --- | --- |
| 用三维道具显示任务进度 | [旅程和任务](journey.js) · [行灯拾取](lamplight.js) | 从已有进度推导显示状态，按新模型重新确定拾取位置 |
| 游戏模拟与绘制分开 | [逻辑更新](game.js) · [画面循环](runtime.js) · [图形恢复](graphics.js) | 弱设备少画一帧时，移动、碰撞和按键仍按游戏时间运行 |
| 同一机位切换画风 | [实景](real.wgsl) · [字符](world.wgsl) · [同帧对照](gallery.cjs) | 同一份相机、人物和关卡状态驱动两次绘制。对照图只改变着色方式 |
| 能取消的选点与引路 | [放大罗盘](mapreader.js) · [地图交接](folios.js) · [界面检查](folio-check.cjs) | 区分预览和已提交的目标，取消后恢复原选项与焦点 |
| 存档与离线更新 | [存档](profile.js) · [标题和存档栏](foyer.js) · [缓存](worker.js.in) | 新游戏要更换 `game.js` 的存档键、`profile.js` 的格式标识和 `worker.js.in` 的缓存前缀，避免覆盖玩家进度 |

**取出可构建的源码。** 游戏逻辑、资产和测试在本目录。几何生成复用 [mesh.hpp](../../renderer/mesh.hpp) 和 [vec.hpp](../../renderer/vec.hpp)，网页嵌入 [webgpu.js](../../web/webgpu.js)。重新编译 WebGL 2 着色器还会用到 [glsl.py](../../web/glsl.py)。在包含示例的提交上运行以下命令，解压后从 `windworld/` 运行上面的构建命令。

```sh
git archive --format=zip --prefix=windworld/ -o wayfarer-source.zip HEAD \
  games/wayfarer renderer/mesh.hpp renderer/vec.hpp web/webgpu.js web/glsl.py
```

新作品可以放在相邻的 `games/<id>/`，使用独立的 `build/<id>/` 和 `out/<id>/`。本作的四境数据、WWP2 网格格式、深度模式与六个显示入口相互配套。移植时先跑通一个场景，核对 `glstages.py`、`serve.py` 和测试中的路径，再接入其他地图。

**制作演示画册。** 安装下文的浏览器检查依赖后，在支持 WebGPU 的 Chrome 上运行 `node games/wayfarer/gallery.cjs --width 960 --out build/wayfarer/gallery`。脚本在相同机位和时刻分别渲染实景、ASCII，检查人物与镜头参数。将生成的 `画册.html` 复制到 `out/wayfarer/`，即可拖动分界线对照画风，从画册进入游戏。本文的配图取自这组画面的 `snow-light.webp` 与 `snow-ink.webp`。

## 模型、画面与存档

- [scene.cpp](./scene.cpp) 从 C++ 几何和动作代码生成四境各自的地表、里境和野外。每张图的站点、实际道路、碰撞和镜头数据随模型交付。[chart.hpp](./chart.hpp) 读取同一组地表坐标，生成四座微缩浮岛。
- [packing.js](./packing.js) 还原三维数据。构建时保留原始网格，网页中的 WWP2 格式把坐标增量的正负号移到最低位，相邻索引的差值在 −127 到 127 之间时用一个字节，其余差值单独存放。进入一张地图时才解压它的物件摆放表，之后复用这些坐标。用 [packing-check.cjs](./packing-check.cjs) 对比网页解码结果和原始网格，核对 12 份摆放表。
- [chart.js](./chart.js) 和 [chartinput.js](./chartinput.js) 管理独立星图相机、三维拾取、选点和出发。浏览总图时暂停本地探索。按 M 进入当地舆图查看道路和分层。
- [folios.js](./folios.js) 的全屏游记沿用三维地图的道路坐标。[compass.py](./compass.py) 在构建时把道路、站点、航线与可走地面放进罗盘。里境的高处向左上方投影，错开上下层站点。野外用俯视图，底纹直接读取行走网格。
- [compass.js](./compass.js) 把刻度和底图各合并成一条 SVG 路径，按存档中的步行记录更新足迹。相簿在选定地点后才计算野外路线，翻页后按当前落脚点重新计算。触摸时只预览地名，抬手后选点。[folio-check.cjs](./folio-check.cjs) 使用浏览器实际命中的元素核对地点、路形和距离。
- [mapreader.js](./mapreader.js) 在原罗盘上展开地名和地点索引，按可用尺寸避开刻度、标记和其他地名。选择地点后接回游记，收起时恢复原来的路线与焦点。宽屏索引在右侧，竖屏在下方。选择「立体舆图」会把预览的终点交给对应地区的 3D 地图。
- [ui.js](./ui.js) 读取舆图上方的标题栏、两侧工具、楼层和目的地说明的实际位置，给地名腾出空间。拖动时用引线指回原坐标。[vault.css](./vault.css) 和 [planner.css](./planner.css) 为横竖屏留出系统安全区，短屏编辑路线时把楼层切换放在罗盘旁。相机、目标和旅人都停住时复用上次排版，切层时立即失效。编辑路线和选任意路点时逐帧更新。[controller-check.cjs](./controller-check.cjs) 模拟从行囊进入罗盘，用肩键预览、取消、选定和带终点打开立体舆图。
- [runtime.js](./runtime.js) 调度图形、镜头和两种绘制方式。[graphics.js](./graphics.js) 负责设备创建和恢复。[windgl.js](./windgl.js) 走 WebGL 2。两条路径共用 WindWorld 的网格、WGSL 源码和玩家状态。
- [batches.js](./batches.js) 分别记录主镜头和水面倒影的物件顺序。镜头、投影和细节条件不变时，沿用上次的可见列表。转动时只改写发生变化的摆放槽位，把缓冲区从开头上传到最后变化的一项。水面第一次出现在画面里时才分配倒影列表。角色、风和光照仍按原来的时钟更新。[placement-check.cjs](./placement-check.cjs) 覆盖静止、同数目换物件、投影变化、远近细节、倒影和拍照。
- [packing.js](./packing.js) 按构建器生成的单段 gzip 末尾长度预分配解压输出。超过 64 MiB 的流交由浏览器收集，避免按异常长度预分配。[packing-check.cjs](./packing-check.cjs) 将全部内置压缩资源与 Node.js 解压结果逐字节核对，并检查损坏的长度字段。
- [glstages.py](./glstages.py) 生成 WebGL 2 程序时只在最终显示的六个片段入口翻转屏幕纵坐标。三维画面、星图、旅程与照片直接写入浏览器画布，省去整屏中转纹理和复制。离屏光照、反射和字符网格保持原坐标。
- WebGL 2 在动画帧里用零超时查询绘制进度。若连续三帧仍在队列中，当前图形上下文把常规提交上限收紧到两帧。等待期间继续处理按键、视角和移动。设备恢复会重建队列，同步对象不可用时仍可游玩。[pacing-check.cjs](./pacing-check.cjs) 检查正常完成、旧帧、超时和设备中断。
- [terrain.hpp](./terrain.hpp) 让实地道路的两侧接入圆形路口。吊桥、拱道和木台下方继续留空。[frusta.cjs](./frusta.cjs) 从导出的网格检测风雪垭口、入林浅滩、南部驿门的路肩高度。
- [real.wgsl](./real.wgsl) 在 WebGPU 和 WebGL 2 上都可用 8 字节记录每个可见像素的法线、视距、材质、亮度和关节。实景只对最前面的表面算一次光照，同深度的贴花保留原有顺序。低内存设备保留深度预绘。WebGL 2 还会检查整数纹理与深度附件能否配对，确认动态模型、静态地形和光照三个程序都能链接。如果检查失败，当前上下文改用深度预绘，恢复设备时重新检查。停留在纯字符画面约 2.2 秒或切到后台时释放实景专用纹理。
- [optics.wgsl](./optics.wgsl) 在宽高各半的辅助图合成雾、辉光与环境遮蔽，保留原始几何和输出尺寸。最终输出按局部反差调节锐度与抗锯齿。[world.wgsl](./world.wgsl) 的字符颜色读取一次带覆盖率的字形图，按屏幕上的字宽选择笔画。
- 自由取景停稳 220 毫秒后逐帧合成四个子像素样本。快门可完成尚未发出的样本。构图和对焦没变时复用已合成的照片，切换画风、改尺寸、离开或隐藏页面时释放。内存受限或输出超过 650 万像素时只取单帧。普通行走时按 X 始终取单帧。
- [opening.css](./opening.css) 和 [index.html](./index.html) 先显示小尺寸雪景、标题和行灯。画布排在雪景前，让 WebKit 在接收余下页面时也能播放动画。游玩界面的样式跟在高清雪景后面。首段应保持在 64 KiB 以内。
- 五组开场图位于 `app/dawn-*.webp` 与 `app/snow-*.webp`。它们来自实景精细档在时钟起点的同组机位，宽高比分别对应 975 × 2110、1008 × 1440、1300 × 1300、1920 × 1080 和 2112 × 960。改动雪岭起点或镜头时，两组图需要同步更新。第一帧三维镜头采用已加载图片的比例，按网页居中裁切的范围调整焦距。淡入结束后镜头再适应窗口。开启系统减少动态效果时，标题场景保持静止。
- [foyer.js](./foyer.js) 使用独立的雪岭标题场景，启动时不覆写玩家存档。[profile.js](./profile.js) 校验位置和进度。[offline.js](./offline.js) 与 [worker.js.in](./worker.js.in) 只负责网页副本。
- [build.py](./build.py) 会校验场景、网格与着色器版本。一般构建使用仓库中的 WebGL 2 派生文件。更改 WGSL 后，先运行一次构建生成调色板，再用支持 GLSL 输出的 Tint 更新派生文件。若第一次构建提示着色器过期，生成后重新构建即可。

```sh
WINDFILM_TINT=/path/to/tint python3 games/wayfarer/glstages.py
python3 games/wayfarer/build.py
```

## 检查

CPU 检查需要 Node.js。浏览器检查使用独立的 Playwright 上下文，需要 `playwright-core` 和对应浏览器。默认使用 Chrome，跨引擎脚本还可指定 Playwright WebKit 和 Firefox。以下命令从仓库根目录执行。

```sh
node games/wayfarer/check.cjs --all
node games/wayfarer/placement-check.cjs
node games/wayfarer/verify.cjs --chart
node games/wayfarer/verify.cjs --gamepad
node games/wayfarer/verify.cjs --all-sites
node games/wayfarer/print-check.cjs out/wayfarer/index.html chrome build/wayfarer/prints
node games/wayfarer/bench.cjs --file out/wayfarer/index.html --serial --frames 36 --runs 2 --out build/wayfarer/serial.json
node games/wayfarer/bench.cjs --file out/wayfarer/index.html --ms 2400 --out build/wayfarer/live.json
node games/wayfarer/bench.cjs --file out/wayfarer/index.html --renderer gl --channel firefox --serial --frames 36 --runs 2 --out build/wayfarer/gl.json
node games/wayfarer/transition-check.cjs out/wayfarer/index.html chrome build/wayfarer/returns.json
node games/wayfarer/transition-check.cjs out/wayfarer/index.html chrome build/wayfarer/returns-small.json small
node games/wayfarer/folio-check.cjs out/wayfarer/index.html chrome build/wayfarer/folios-chrome
node games/wayfarer/platform-check.cjs --channel chrome --renderer gl --touch
node games/wayfarer/platform-check.cjs --channel webkit --touch
node games/wayfarer/platform-check.cjs --channel firefox
node games/wayfarer/surface-check.cjs out/wayfarer/index.html chrome build/wayfarer/surface-chrome
node games/wayfarer/surface-check.cjs out/wayfarer/index.html firefox build/wayfarer/surface-firefox
node games/wayfarer/opening-check.cjs out/wayfarer/index.html build/wayfarer/intro chrome
node games/wayfarer/opening-check.cjs out/wayfarer/index.html build/wayfarer/stall chrome --stall
node games/wayfarer/offline-check.cjs out/wayfarer build/wayfarer/cache chrome
```

`--all-sites` 包含星图和手柄专项并逐站留图。需要保留各次检查的独立报告时，给 `verify.cjs` 或 `platform-check.cjs` 传不同的 `--out` 目录。建议串行跑图形检查。首屏检查把网页分三段传输，核对高清图到达前的动态雪景、减少动效时的重绘、五组图的宽高比、游戏脚本到达前的标题、继续旅程时的按钮和工具栏。离线检查接受第 4 个参数指定上一版网页所在目录，可以测试旧存档升级。

取景检查校验实际下载的 PNG、构图尺寸、取景时钟和临时纹理。性能检查的 `--serial` 模式每帧等待图形队列完成。可用 `--against 旧版.html` 在同一进程交替测两个版本，核对结束机位、帧数与分辨率。不带 `--serial` 时统计实际游戏循环每秒提交的次数，显示器实际刷新情况需要单独测量。

`bench.cjs` 的 `--channel` 支持 chrome、webkit、firefox。`--renderer gl` 强制 WebGL 2，`--renderer gpu` 要求 WebGPU。WebGL 2 的逐帧时间包括等待同步对象的轮询开销。报告中的 `path` 区分可见表面、深度预绘和字符模式。只有 WebGPU 支持 `--gpu` 时间戳分析。

`surface-check.cjs` 用独立浏览器上下文依次模拟低内存、触屏、整数纹理分配失败、附件不兼容以及三个着色程序分别无法链接。记录调整画质、窗口和画风后的纹理释放情况，检测设备恢复后的人物位置和进度。测试不会改动玩家的浏览器配置。

往返检查覆盖四境的里境和野外。首进与折返分开统计，计时从切图开始，分别记到地图准备结束和首帧图形队列完成。WebGL 2 需在浏览器事件循环中轮询同步对象，时间包含轮询延迟。可将 `chrome` 换成 `webkit`、`firefox` 或强制用 WebGL 2 的 `gl`。末尾的 `small` 模拟 2 GB 设备内存提示。报告内存不超过 4 GB 的设备，以及没有报告内存的粗指针设备都跳过上一张地图的复用。切到后台会释放备用地图。

触屏和标准手柄检查采用模拟输入。跨引擎结果只代表报告中列出的系统、引擎和设备条件，真机触感、功耗和帧率需要分别评估。
