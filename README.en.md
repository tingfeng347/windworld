<p align="center">
  <a href="assets/windfilm.svg"><img src="assets/windfilm.gif" width="220" alt="WindWorld"></a>
</p>

<p align="center"><a href="README.md">中文</a> · English</p>

<p align="center"><strong>WindWorld · A 3D creation framework for AI agents</strong><br>
  Build 3D worlds in code for interactive web pages, games, 4K films and 360° panoramas.
</p>

<p align="center">
  <a href="https://github.com/tingfeng347/windworld/actions/workflows/check.yml"><img src="https://github.com/tingfeng347/windworld/actions/workflows/check.yml/badge.svg?branch=main" alt="Build and test"></a>
  <a href="CMakeLists.txt"><img src="https://img.shields.io/badge/C%2B%2B-20-00599c?style=flat" alt="C++20"></a>
  <a href="renderer/dawn.cmake"><img src="https://img.shields.io/badge/WebGPU-Dawn-6277df?style=flat" alt="WebGPU · Dawn"></a>
</p>

<p align="center"><a href="https://tingfeng347.github.io/windworld/WindFilm.webm">Watch reel · 16s</a> · <a href="https://tingfeng347.github.io/windworld/transit.html">Try Transit · 245 KB</a> · <a href="https://github.com/tingfeng347/windworld/releases/tag/assets-v1">Offline demos · v4</a></p>

<table>
  <tr>
    <td width="33.33%" valign="top">
      <a href="films/last-jump/"><strong>The Last Jump</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/last-jump.html"><img src="films/last-jump/cover.jpg" width="100%" alt="The Last Jump"></a><br>
      <a href="https://tingfeng347.github.io/windworld/last-jump.html"><strong>Launch 3D demo</strong> · 2.26 MB</a>
    </td>
    <td width="33.33%" valign="top">
      <a href="films/before-rain/"><strong>Before the Rain Stops</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/before-rain.html"><img src="assets/before-rain.jpg" width="100%" alt="Before the Rain Stops"></a><br>
      <a href="https://tingfeng347.github.io/windworld/before-rain.html"><strong>Launch 3D demo</strong> · 23.53 MB</a>
    </td>
    <td width="33.33%" valign="top">
      <a href="twins/chaochi/"><strong>Chaochi · Hong Kong Tides</strong></a><br>
      <a href="https://tingfeng347.github.io/windworld/chaochi.html?site=tai_o&amp;view=walk&amp;archive=1055"><img src="assets/chaochi.jpg" width="100%" alt="Chaochi, a view of the tide gauge from Tai O pier"></a><br>
      <a href="https://tingfeng347.github.io/windworld/chaochi.html?site=tai_o&amp;view=walk&amp;archive=1055"><strong>Launch 3D demo</strong> · 36.23 MB</a>
    </td>
  </tr>
</table>

<p align="center">
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><strong>Wayfarer · 行灯记 · A 3D exploration game</strong></a><br>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><img src="games/wayfarer/preview/snow-light.webp" width="49%" alt="A traveler on a snowy bridge under the northern lights"></a>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><img src="games/wayfarer/preview/snow-ink.webp" width="49%" alt="The same bridge, traveler and lanterns rendered in ASCII"></a><br>
  Cross a snowy ridge, explore a forest and a desert city, then sail to the floating islands. Solve puzzles and light 40 lanterns across four regions. Press <kbd>T</kbd> to see the same bridge drawn in moving ASCII characters.<br>
  <a href="https://tingfeng347.github.io/windworld/wayfarer/"><strong>Play in browser</strong></a> · <a href="https://github.com/tingfeng347/windworld/releases/download/assets-v1/wayfarer-v1-b8d1a92f6eb9.html">Download for offline play · 22.38 MB</a> · <a href="games/wayfarer/">Source</a> · <a href="games/wayfarer/游玩指南.md">Player guide (Chinese)</a> · <a href="games/wayfarer/README.md#复用示例">Reuse notes (Chinese)</a>
</p>

<p align="center">
  <strong>3D character showcase · The clerk</strong><br>
  <a href="assets/clerk-turnaround.jpg"><img src="assets/clerk-turnaround.jpg" width="100%" alt="Four full-length views of a female clerk in a pale blue-gray tunic with an asymmetric front, dark indigo trousers and black cloth shoes"></a><br>
  Blender renders of the same 3D model in color, shown from the front, at 45°, in profile and from the back.
</p>

## Quick start

Install Python 3.9+, CMake 3.22+ and a C++20 compiler.

```sh
git clone https://github.com/tingfeng347/windworld.git
cd windworld
python3 render.py web last-jump
```

Open `out/last-jump/web/index.html` to explore the scene. Video export also requires FFmpeg and ffprobe.

[**Play Wayfarer online**](https://tingfeng347.github.io/windworld/wayfarer/) or build it locally. Run `python3 games/wayfarer/build.py` with a C++20 compiler that accepts Clang or GCC flags. Open `out/wayfarer/index.html` offline and select **开始旅程**. Move with WASD, drag to look around and press E near a lantern. The game uses WebGPU or WebGL 2 and has a Chinese interface.

[Chaochi](docs/chaochi.md) replays observations from seven Hong Kong tide stations. Run `python3 render.py twin chaochi` to cache the map and build `out/chaochi/index.html`. Use `--offline` for subsequent builds. [Unity source and setup](twins/chaochi/unity/README.md) · [GLB and Blender](twins/chaochi/exchange/README.md)

## Create with an agent

Open the repository in an agent that supports project skills and try this prompt.

> Use `$windworld` to start an eight-second film from the Transit template. Skim over a planet’s rings as the sun emerges from behind the planet. Show me just three stills from the beginning, middle and end.

| Project skill | When to use it |
| --- | --- |
| [`$windworld`](.agents/skills/windworld/SKILL.md) | Scenes, animation, color references and interactive pages |
| [`$windworld-character`](.agents/skills/windworld-character/SKILL.md) | Detailed modeling for a specified character on request |
| [`$windworld-360`](.agents/skills/windworld-360/SKILL.md) | Panoramic stills, 360° video and offline previews |
| [`$windworld-twin`](.agents/skills/windworld-twin/SKILL.md) | Observation-based 3D twins, historical replay and data provenance |
| [`$windworld-game`](.agents/skills/windworld-game/SKILL.md) | Playable web and desktop games, level design, controls and real-time rendering |

## Documentation

[Creation guide](docs/guide.en.md) · [Characters](docs/character-modeling.md) · [Web interaction](web/README.md) · [Repository layout](docs/repository-layout.md)
