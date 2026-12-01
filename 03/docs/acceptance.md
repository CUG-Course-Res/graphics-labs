# 要求与证据

正式范围以 `docs/assignment/实验3 三维变换与观察.docx` 的“四、提交报告”为准。第三部分是配套练习，不算报告缺项。

| 项目 | 实现与证据 | 状态 |
|---|---|---|
| T7.7 数据、六条棱与单位平移 | `src/geometry.hpp`；报告第 1、2 节和原题图 | 已实现，已核对原件 |
| 三幅图及源码 | `src/tetra.cpp`；报告第 3 节及附录 | 已构建并运行 |
| 坐标及几何退化 | `src/check.cpp`、`results/coordinates.txt`；报告第 4 节 | 12 组通过；主视 AB、侧视 BC 重合；俯视 D 在 BC 中点 |
| 窗口输出 | 报告图 2、`results/windows.txt` | 实际 GLUT 横竖窗口有内容，非白像素不触边；正式图为帧缓冲，非桌面截图 |
| 练习 1、2：三维显示、三视图 | `src/cube.cpp`、`src/tetra.cpp` | 已编译并运行 |
| 练习 3：立方体几何变换 | `src/geometry.hpp`、`src/cube.cpp` | 五类变换已实现；复合前后实帧不同，三轴旋转逆变换通过 |
| 练习 4：教材 OpenGL 例子 | `docs/assignment/CG03_1.cpp`、`CG03_2.cpp`，由 `src/example.hpp` 接入取帧 | 已验证讲义可定位的两个附件：各取两帧，尺寸一致、画面发生变化。原文未列其他教材例号，不据此声称验证全章 |

未人工确认：实体键盘逐键操作、Windows 环境及平台上传。需要自行复核时按 README 的对应入口运行。原始示例保留老师的初始化写法，Apple Clang 的缺少内层花括号提示不影响构建。
