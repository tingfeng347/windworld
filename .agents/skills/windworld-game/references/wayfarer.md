# 《行灯记》案例

这是 WindWorld 的浏览器探索游戏。玩家从雪岭出发，沿地标找灯，在旅途中解谜、留影、重访地点。实景与 ASCII 显示同一段旅程。这里以 `feat/wayfarer-dual-rendering` 的 `14723fd` 为查阅基准，具体改动以当前源码为准。

先在目标仓库查 `games/wayfarer/README.md` 和 `games/wayfarer/游玩指南.md`。若游戏不在当前分支，用 `git worktree list` 找包含它的工作树，或用 `git show 14723fd:games/wayfarer/journey.js` 等只读查阅。本案例可以独立参考，主线未必附带游戏源码。不要为查看示例切换用户正在工作的分支。以下源文件相对 `games/wayfarer/`。

## 从一次选择追到结果

**让进度成为可操作的物件。** 看见远处的灯台，靠近按 E 点灯，回到旅程页能从手中的行灯看见进度，选择宝石可重访或引路。`journey.js` 的 `journeyTally` 和 `faceMask` 从已有游记推导状态，`nextStop` 保留已选的未完成目标，再按路径代价推荐。`lamplight.js` 的 `lampSeats` 从模型求拾取位置。改布局后实点物件，再用旧档验证无需重做任务。换成维修游戏时，可以让机器上复亮的线路同时指向下一个故障，保留进度与行动的联系。

**让谜题的答案在世界里可见。** 景盘转到一半可以离开，回来仍能继续。`oriel.js` 的 `ringTurn` 修改环位，`ringSnap` 辅助对齐，`glassStep` 等逻辑和动画都到位后结算，`changeLight` 让玩家再次切换解锁的天色。用 `oriel.wgsl` 查两种画风的接缝提示。测试拖动中断、部分进度重载、最后一环、重复进入和退出后的站位。

**试选不改变原路线。** J 打开游记，放大罗盘后先预览目的地。Esc 收起应保留原目标和焦点，确认才提交，打开立体舆图应带入候选点。`compass.py` 从场景生成图，`mapreader.js` 的 `addCompassReader` 区分原选项和当前预览，`folios.js` 的 `locateOnAtlas` 完成交接。测试触摸滑出取消、转屏后立即选点，以及上下层重叠的位置。可借给装备试穿、技能瞄准和关卡选择。

## 从现象找实现

| 要改什么 | 先读哪里 | 复核重点 |
| --- | --- | --- |
| 地形或捷径 | `scene.cpp`、`terrain.hpp`、`chart.hpp`、`game.js` | 道路、路口与地图同源。实际走到边缘，核对坡面、桥上桥下、镜头遮挡与原存档落脚点 |
| 输入、暂停与时间 | `runtime.js` 的 `frame`、`game.js` 的 `tick`、`controller.js`、`touch.js` | 本作限制帧间隔并拆成小步。旅程页转灯有独立更新，人物应停在原处。后台返回无粘键，恢复设备不重复注册回调 |
| 画风与实时性能 | `runtime.js` 的 `presentWorld`、`world.wgsl`、`real.wgsl`、`batches.js`、`windgl.js` | T 切画风，V 调画质或字符密度。固定位置检查轮廓、交互提示和倒影。测试相同数量但身份变化的实例、转向积压及后台释放 |
| 实景摄影 | `photography.js`、`runtime.js` 的 `schedulePrint`、`refinePrint`、`clearPrint` | B 取景，X 拍照。适用设备上静止 220 毫秒后渐进合成四个样本。转向、调焦或尺寸变化后不能混入旧画面，检查低内存单帧与实际下载文件 |
| 存档与恢复 | `profile.js` 的 `saveLocal`、`savedFooting`、`validProfile`，以及 `graphics.js`、`offline.js` | 标题和切图不覆盖进度。先写备用照片再提交主档，失败可回退。分别模拟无效位置、容量耗尽、切图时设备丢失、旧版离线副本升级 |

## 在有源码的工作树中复现

从对应仓库根目录执行。只打开或验收已有版本时，先核对目标文件的哈希和所属版本，跳过重建。源码内的 `index.html` 是模板。不同工作树的 `out/` 可以不同，不能凭同名认定最新。

构建使用 Python 3.9+ 和 C++20 编译器。CPU 检查使用具备 `DecompressionStream` 的 Node.js。

```sh
python3 games/wayfarer/build.py
node games/wayfarer/check.cjs --all
```

- 构建将网格等中间结果写入 `build/wayfarer/`，并替换 `out/wayfarer/index.html` 和配套 `worker.js`。改 WGSL 后，若提示派生文件过期，确认最新 `build/wayfarer/palette.wgsl` 已生成，设置 `WINDFILM_TINT` 指向能输出 GLSL 的 Tint，执行 `python3 games/wayfarer/glstages.py` 再构建。检查生成差异。
- `check.cjs --all` 固定读取该工作树的产物，包含压缩流、实例和帧队列测试。`pacing-check.cjs` 只导出函数，直接执行不会运行断言。只查队列可运行 `node -e "require('./games/wayfarer/pacing-check.cjs')()"`。
- 单文件离线打开，或用 `python3 games/wayfarer/serve.py --folder out/wayfarer --port 4347` 服务于 `http://127.0.0.1:4347/`。已有服务时先核对内容，不要抢占端口。切换入口前提醒需要保留进度的玩家导出游记。用 `?renderer=webgl` 单测兼容路径。
- `build.py` 还嵌入仓库的 `web/webgpu.js`。游戏的 `coverage`、`equal`、`less-equal` 由这一文件和专用 `windgl.js` 配套实现。移植前对照当前两端支持，单拷贝游戏目录可能漏掉依赖。六个显示入口的坐标翻转和 WWP2 网格格式也属于这个实现。

浏览器专项需要 `playwright-core` 和对应浏览器。按改动选用下列命令，串行运行图形测试，保留不同版本的报告。验证其他交付目录时显式替换路径。

```sh
node games/wayfarer/verify.cjs --file out/wayfarer/index.html --journey --out build/wayfarer/journey
node games/wayfarer/folio-check.cjs out/wayfarer/index.html chrome build/wayfarer/folios
node games/wayfarer/platform-check.cjs --channel chrome --renderer gl --touch
node games/wayfarer/bench.cjs --file out/wayfarer/index.html --renderer gl --scenes 0 --modes balanced --serial --frames 36 --runs 2 --out build/wayfarer/serial.json
node games/wayfarer/bench.cjs --file out/wayfarer/index.html --renderer gl --scenes 0 --modes balanced --ms 2400 --out build/wayfarer/live.json
```

`verify.cjs` 也可按需选 `--chart`、`--gamepad`、`--fields` 或 `--recovery`。触控和手柄模拟不能代表真机。性能示例只测一张图的一个档位。先核对画面，再扩展到目标路径和设备。`--serial` 每帧等待队列完成，可追加 `--against` 和旧版文件路径交替测量。普通模式统计真实循环的提交节奏。切到 `--renderer gpu` 后重新测量，不能沿用 GL 结论。
