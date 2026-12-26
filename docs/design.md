# 四个时期的界面设计

[组件对照页](design.html) · [组件源码](../ios) · [返回首页](../README.md)

## 参考版本

每个时期选取下一次明显转折前的大版本，标注该分支截至 2026-12-26 可核实的最后一个正式版。液态玻璃仍在演进，采用当时最新正式版。安全补丁本身不代表界面发生变化。下文的发布资料用于解释设计的起源。

| 时期 | iPhone | Mac | 观察重点 |
| --- | --- | --- | --- |
| 拟物与 Aqua | [iOS 6.1.6](https://support.apple.com/en-us/103607) | OS X Mavericks 10.9.5 | 票券、凹槽和按钮高光怎样表达用途 |
| 扁平与层级 | [iOS 12.5.8](https://support.apple.com/en-us/118387) | macOS Catalina 10.15.8 | 强调色、字重与半透明面板怎样区分动作和内容 |
| 紧凑与模块 | [iOS 18.7.13](https://support.apple.com/en-us/121161) | macOS Sequoia 15.8.5 | 怎样缩小打断，保留正在操作的对象 |
| 液态玻璃 | [iOS 27.3.1](https://support.apple.com/en-us/149076) | macOS Golden Gate 27.3.1 | 导航如何收放，透明度和着色如何影响阅读 |

Mac 版本取自 [Apple 的各代系统版本表](https://support.apple.com/zh-cn/109033)。分支末版并不适用于同代所有设备。例如 [18.7.13 的 iPhone 机型](https://support.apple.com/en-us/150283)只有 XS、XS Max 和 XR。设备专属的控件需另查对应机型与构建。

## 视觉与交互

- **拟物与 Aqua**　[Passbook 的票券](https://cdsassets.apple.com/live/6GJYWVAV/user/ma1658_iphone_ios6_user_guide.pdf#page=84)用熟悉的物件提示用途，[Aqua](https://www.apple.com/newsroom/2000/01/05Apple-Unveils-Mac-OS-X/) 用明暗表现可操作的表面。去掉纹理，再检查能否区分可按、已选和禁用。
- **扁平与层级**　从[功能分层](https://www.apple.com/newsroom/2013/06/10Apple-Unveils-iOS-7/)和[精简工具栏](https://www.apple.com/newsroom/2014/06/02Apple-Announces-OS-X-Yosemite/)看装饰如何退让。隐藏边框后，动作仍要靠间距、字重或符号与正文分开。
- **紧凑与模块**　[紧凑来电](https://www.apple.com/newsroom/2020/06/apple-reimagines-the-iphone-experience-with-ios-14/)减少内容遮挡，[Mac 控制中心](https://www.apple.com/newsroom/2020/11/macos-big-sur-is-here/)集中常用开关。收起后保留关键读数，展开时保留来源和焦点。
- **液态玻璃**　[导航层](https://www.apple.com/newsroom/2025/06/apple-introduces-a-delightful-and-elegant-new-software-design/)可以随滚动收放，正文保留稳定底色。测试浅色壁纸、深色照片和不同着色强度，先保证文字和状态可辨。

## 跨平台约束

- [层级](https://developer.apple.com/design/human-interface-guidelines/materials)　玻璃留给导航与操作层，文字区先保证对比度。降低透明度时补实色底。
- [运动](https://developer.apple.com/videos/play/wwdc2018/803/)　拖动保留当前位置与速度。动画反向沿用当前状态。降低动态效果时保留状态变化，移除大幅缩放。
- [输入](https://developer.android.com/guide/topics/ui/accessibility/views/apps-views)　区分图形边界与有效触区，分别验证大字、读屏、RTL、旋转和手势取消。

[离线对照](design.html)使用自绘播放、工具栏与音量控件，供设计比较。尺寸与动画参数以[构建索引](../symbols.jsonl)为准。
