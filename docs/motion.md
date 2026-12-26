# 动效与写入条件

[索引](../symbols.jsonl) · [源码](../ios) · [边界用例](../tests/check.c)

## 22G100 · SBElasticValueViewController

[volume.defaults](../ios/18/volume.h) 取自 `SBElasticHUDSettings` 的 `setDefaultValues`，入口 `0x1d8b2d16c`。转场选择器位于 `0x1d88e0514`。数对为响应周期（秒）与阻尼比。状态 0 至 4 依次为 Base、Initial、Compact、Interacting、Deflating。

| from → to | 形状 | 显式位置 | 分支 |
| --- | --- | --- | --- |
| 0 → 1 | 0.8 / 0.9 | 0.4777 / 1 | 位置阻尼读默认形状对象 |
| 1 → 4 | 2.75 / 0.9 | — | 延迟取回缩弹簧的 settlingDuration × 0.18 |
| 4 → 0 | 0.5 / 0.9 | 1 / 0.9 | 两个阻尼均读回缩对象，位置 retargetImpulse 为 0.12 |
| 2 → 0 且标志低位为 0 | 1.22487 / 1 | — | `0x1d88e0850` |
| 其余 → 0 | 0.54439 / 1 | — | generalToBase |
| 其余 | 0.408 / 1 | — | defaultTransition |

阻尼读取点为 `0x1d8b2d2a8`、`0x1d8b2d320`、`0x1d8b2d35c`。表中按 getter 返回已设值计算。单独初始化的 defaultPosition 为 0.5 / 0.92。缺显式位置时，`0x1d88e0830` 调用外部函数，C 按保留形状对象推断。两路请求 80 / 120 / 120 Hz（最小、最大、首选），reason 为 `0x11001d`。

- `volume.size` 按当前 displayScale 舍入，半点远离零。Base 的 0.3 先取 float32，降低动态效果时跳过状态缩放。
- `volume.elastic` 输入为驱动器 presentationValue，输出尚未变换轴向。模式 2 或模式 1 且上次更新类型不为 1 时允许越界。宽度插值系数可超过 1。HUD 的 0.182 / 0.105 与滑块 stretchAmount 分属不同接口。
- `volume.factor` 在短边从紧凑尺寸到常规尺寸的前四分之一区间完成插值。竖向常规圆角比例 0.3191，横向 0.3438。

## 其他入口

| ID | 约束 |
| --- | --- |
| [deck.depth · deck.frame](../ios/18/deck.h) | 深度步距 0.13，指数 9，平移 −18，缩放系数 0.12。容器缩放由调用方传入。逆映射在修正坐标 −17 及以下走线性分支 |
| [home.transition · home.times](../ios/18/home.h) | 隐藏 0.6 s，恢复 0.25 s，手势所有权变化两向均 0.25 s。先根据 style 和 presence 选设置对象 |
| [island.behavior](../ios/18/island.h) | behaviorType 2，80 / 120 / 120 Hz，reason `0x110019`。六个弹簧槽只确认地址。阶段 2、3 走延迟路径，仅 3 读取 headstart |
| [status.charge · status.percent](../ios/18/status.h) | 入参先比较后限幅。低电量切换满足条件时 0.25 s。文字淡入 0.5 s，淡出 0.25 s。格式化前最低 1 |
| [hud.timeout](../ios/12/hud.h) | 16G102 的 mode 3 取 3 s，其他取 1.5 s。非法进度跳过写入 |
| [duo.battery · duo.ring](../ios/27/duo.h) | 24C69 的电量比例 ≤ 0.01 时写零。未知充电枚举保留旧值。标签 0 先测量，标签 1 再取锚点，标签 2 从上边界定位 |

## 取证范围

`10.3.3 / 12.4.1` 取 iPhone9,2。`18.6.2` 以 iPhone17,1 为主，iPhone14,6 单列 Dock。Duo 两版均为 iPhone19,4。24C69 由 Objective-C 方法表、Swift 见证表、调用点和紧凑展开信息定位，区间可能合并叶函数。27.2 与 27.3 的 Arc 和 Ring 在屏蔽部分寻址及跳转立即数后结构匹配，分别为 1404、1844 字节。三角函数按调用行为推断。
