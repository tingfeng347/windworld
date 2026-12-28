# 保留基版的分镜重拍

在仓库根目录用 Python 3.9+ 和已有 FFmpeg 工具链运行。此流程输出独立的 H.264 看片版，不会改写常规母版或续渲缓存。每个版本保留所有分镜的独立副本，先检查磁盘余量。

在本地保存 `delivery.json`，只保留实际需要的画幅。

```json
{
  "flat": [1920, 1080],
  "sphere": [2048, 1024],
  "samples": 2,
  "shots": {"0": 4},
  "assets": []
}
```

- flat 用指定视口重新渲染透视画面，先检查画幅改变后新增的上下区域。sphere 使用 high 六面投影和严格 2∶1 封装。两个版本共用时间轴、采样计划和混音。平台定制画幅另行验证。
- samples 是每帧默认采样数，shots 的键是零起始帧号，只能填 0 和影片声明的切点。镜头必须能独立恢复状态。没有内切点的影片只能整段重拍。
- assets 列出默认源码指纹和模型清单之外的资源，例如相对作品目录的烘焙纹理路径。避免遗漏外部输入。只在同一机器和渲染环境中比较。不要在导出期间修改输入。

```sh
python3 -m renderer.delivery last-jump delivery.json v1
python3 -m renderer.delivery last-jump delivery.json v2 --base v1 --retake 0
```

在 `out/last-jump/editions/v2/` 检查 manifest.json、flat/feature.mp4 和 sphere/feature.mp4。两个画幅都通过帧时刻、编码、音画起点与时长检查和全片解码后，才会出现新版本目录。清单记录来源指纹、混音、字幕、资源摘要及每段最初的版本。未选镜头会复制并核对 SHA-256。已有版本拒绝覆盖。若资源或代码变动，默认中止；人工确认影响范围后可追加 `--keep-unselected`，明确沿用未选的旧镜头。跨镜光照、相机、材质或全局状态改变时优先重建整版。分段摘要不能证明新旧镜头的视觉衔接。

## 运动与音轨复查

可选工具依赖 NumPy 和 OpenCV，不影响基础导出。针对有 BT.709 标记和帧数信息的成片执行 `python3 -m renderer.pulses out/last-jump/editions/v2/flat/feature.mp4`，有内切点时追加 `--cuts` 和实际切点列表。只对同镜内三帧做双向跟踪。查看同目录 pulses.csv 的 tracked 和 p95，优先复核至少有 64 个可靠点的峰值，按 x、y 回放局部。低纹理画面的低分不代表没有闪烁。

追加 `--mix` 和原混音文件路径，生成 alignment.json。以 48 kHz 双声道每三秒检查零偏移相关性和强声道偏移，搜索范围 ±4096 个采样点。正值表示成片较晚。比较长度不足、低能量窗口（null）、周期性内容和单声道静音需要人工复核。结果不包含播放设备延迟。重跑会更新同名报告。
