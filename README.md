# ios-core-lib

iOS UI 逆向笔记与 C11 实现。按构建、机型和未滑动虚拟地址定位，覆盖 9 个镜像的 56 段指令区间。只还原可定位的计算、分支和写入顺序。函数名沿用运行时元数据或标注推断，C 类型与接口由本项目定义。

[符号索引](symbols.jsonl) · [动效与参数](docs/motion.md) · [查询约定](AGENTS.md) · [分支测试](tests/check.c) · [设计沿革](docs/design.md)

| 构建 | 源码 | 关键路径 |
| --- | --- | --- |
| 27.3 · 24C69 | [Duo](ios/27/duo.h) | 双卡、Wi-Fi、电池、卫星、Swift 布局与间距分支 |
| 18.6.2 · 22G100 | [音量](ios/18/volume.h) | 五态门控、双通道弹簧、像素取整、越界形变 |
| | [多任务](ios/18/deck.h) | 深度、指数偏移、逆映射、中心缩放 |
| | [主屏指示条](ios/18/home.h) · [Dock](ios/18/dock.h) | 显隐、样式转场、横纵轴布局、SE 分支 |
| | [灵动岛](ios/18/island.h) | 阶段位、延迟、三向弹跳、参数槽 |
| | [媒体](ios/18/media.h) · [状态栏](ios/18/status.h) | 拖动回调、刷新门控、百分比与颜色优先级 |
| 12.4.1 · 16G102 | [中央 HUD](ios/12/hud.h) | 浮点写入、16 段阈值、显示时间 |
| 10.3.3 · 14G60 | [信号圆点](ios/10/signal.h) | 信号强度与格数切换、增量刷新 |

```sh
python ref.py volume
python ref.py 0x22731af60 --source --json
python ref.py 'depthForIndex:' --build 22G100 --unit
python ref.py duo.arc --build 24C69 --unit > arc.h
python -B verify.py
```

查询和 `verify.py --index-only` 仅依赖 Python 3.9+。完整验证另需 C11 编译器，`CC` 可指定 GCC、Clang 或 Zig 的可执行文件。移植时保留浮点精度、调用顺序和跳过写入的语义。宿主负责坐标单位、渲染、手势和动画时钟。

27.2 · 24B91020 仅作两段布局的结构对照。样本版本与设计时期分开记录。静态还原无法证明运行时分派、实机帧率或像素一致性。

独立研究，与 Apple Inc. 无关联。发布内容为语义重构，未包含 Apple 原始源码、固件或资源。暂未授予开源许可。
