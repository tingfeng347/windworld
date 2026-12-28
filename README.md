<p align="center">
  <a href="assets/windfilm.svg"><img src="assets/windfilm.gif" width="220" alt="WindWorld"></a>
</p>

<p align="center">中文 · <a href="README.en.md">English</a></p>

<p align="center"><strong>WindWorld · 面向 AI Agent 的三维创作框架</strong><br>
  用代码构建三维世界，制作交互式网页、探索游戏、4K 视频和 360° 全景。
</p>

<p align="center">
  <a href="https://github.com/tingfeng347/windworld/actions/workflows/check.yml"><img src="https://github.com/tingfeng347/windworld/actions/workflows/check.yml/badge.svg?branch=main" alt="Build and test"></a>
  <a href="CMakeLists.txt"><img src="https://img.shields.io/badge/C%2B%2B-20-00599c?style=flat" alt="C++20"></a>
  <a href="renderer/dawn.cmake"><img src="https://img.shields.io/badge/WebGPU-Dawn-6277df?style=flat" alt="WebGPU · Dawn"></a>
</p>

<p align="center"><a href="https://tingfeng347.github.io/windworld/WindFilm.webm">观看混剪 · 16 秒</a> · <a href="https://tingfeng347.github.io/windworld/transit.html">体验 Transit · 245 KB</a> · <a href="https://github.com/tingfeng347/windworld/releases/tag/assets-v1">离线下载 · v4</a></p>

<table>
  <tr>
    <td width="33.33%" valign="top">
      <a href="films/last-jump/"><strong>最后一次跃迁</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/last-jump.html"><img src="films/last-jump/cover.jpg" width="100%" alt="最后一次跃迁"></a><br>
      <a href="https://tingfeng347.github.io/windworld/last-jump.html"><strong>在线体验 3D</strong> · 2.26 MB</a>
    </td>
    <td width="33.33%" valign="top">
      <a href="films/before-rain/"><strong>雨停之前</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/before-rain.html"><img src="assets/before-rain.jpg" width="100%" alt="雨停之前"></a><br>
      <a href="https://tingfeng347.github.io/windworld/before-rain.html"><strong>在线体验 3D</strong> · 23.53 MB</a>
    </td>
    <td width="33.33%" valign="top">
      <a href="twins/chaochi/"><strong>潮尺 · 香港七站</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/chaochi.html?site=tai_o&amp;view=walk&amp;archive=1055"><img src="assets/chaochi.jpg" width="100%" alt="潮尺，大澳栈桥和水尺的三维画面"></a><br>
      <a href="https://tingfeng347.github.io/windworld/chaochi.html?site=tai_o&amp;view=walk&amp;archive=1055"><strong>在线体验 3D</strong> · 36.23 MB</a>
    </td>
  </tr>
</table>

<p align="center">
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><strong>行灯记 · 双画风 3D 探索游戏</strong></a><br>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><img src="games/wayfarer/preview/snow-light.webp" width="49%" alt="星落雪岭实景，旅人走向极光下的村庄"></a>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><img src="games/wayfarer/preview/snow-ink.webp" width="49%" alt="同一机位的 ASCII 雪岭，旅人和灯火由字符绘成"></a><br>
  从星落雪岭出发，穿过灯芯古森与日轮古城，乘风抵达云帆群岛。沿途拼合景盘，点亮四境的 40 盏灯。按 <kbd>T</kbd>，同一座雪桥就会变成一幅会动的字符画。<br>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><strong>直接开玩</strong></a> · <a href="https://github.com/tingfeng347/windworld/releases/download/assets-v1/wayfarer-v1-b8d1a92f6eb9.html">下载离线版 · 22.38 MB</a> · <a href="games/wayfarer/游玩指南.md">游玩指南</a> · <a href="games/wayfarer/">游戏源码</a> · <a href="games/wayfarer/README.md#复用示例">复用示例</a>
</p>

<p align="center">
  <strong>3D 人物建模演示 · 女职员</strong><br>
  <a href="assets/clerk-turnaround.jpg"><img src="assets/clerk-turnaround.jpg" width="100%" alt="女职员彩色 3D 模型全身四视图，身穿浅灰蓝斜襟上衣、深靛长裤和黑布鞋"></a><br>
  同一个彩色模型在 Blender 中渲染，从左到右为正面、45° 斜侧面、正侧面和背面。
</p>

## 快速开始

准备 Python 3.9+、CMake 3.22+ 和 C++20 编译器。

```sh
git clone https://github.com/tingfeng347/windworld.git
cd windworld
python3 render.py web last-jump
```

打开 `out/last-jump/web/index.html` 即可体验。视频导出还需要 FFmpeg 和 ffprobe。

[**在线试玩《行灯记》**](https://tingfeng347.github.io/windworld/wayfarer/)，或从仓库根目录运行 `python3 games/wayfarer/build.py`，双击生成的 `out/wayfarer/index.html` 即可离线游玩。选「开始旅程」，用 WASD 行走，拖动环视，靠近灯台按 E 点灯。

[《潮尺》](docs/chaochi.md)可回看香港七站潮位，并通过本机服务接收新观测。运行 `python render.py twin chaochi` 缓存地图并生成 `out/chaochi/index.html`，之后可加 `--offline` 离线构建。[Unity 源码与构建](twins/chaochi/unity/README.md) · [GLB 与 Blender](twins/chaochi/exchange/README.md)

## 用 Agent 创作

用支持项目技能的 Agent 打开仓库，试试这条提示词。

> 用 `$windworld` 从 Transit 模板新建一部 8 秒短片。相机掠过行星环，太阳从行星背后露出来。先给我开头、中间和结尾的三张静帧。

| 项目技能 | 什么时候用 |
| --- | --- |
| [`$windworld`](.agents/skills/windworld/SKILL.md) | 场景、动画、彩色定妆与交互网页 |
| [`$windworld-character`](.agents/skills/windworld-character/SKILL.md) | 按明确要求精细建模指定角色 |
| [`$windworld-360`](.agents/skills/windworld-360/SKILL.md) | 全景静帧、视频与离线环视预览 |
| [`$windworld-twin`](.agents/skills/windworld-twin/SKILL.md) | 观测型三维数字孪生、历史回看与数据溯源 |
| [`$windworld-game`](.agents/skills/windworld-game/SKILL.md) | 可玩的网页与桌面游戏、关卡与操控、实时渲染优化 |

## 文档

[创作指南](docs/guide.md) · [人物建模](docs/character-modeling.md) · [网页交互](web/README.md) · [项目结构](docs/repository-layout.md)
