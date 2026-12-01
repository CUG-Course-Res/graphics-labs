# 实验四验收记录

原件：docs/assignment/实验4 真实感图形绘制.docx。归档前 SHA-256：`6108b1a7f6641a2a3562124db4b7fa47099a984828bf303b224b2d478a6595be`。

第四节建议自选三维动画。《过堤灯》是此次自选题；第三节四项另作练习。教材例号、版本与对应源码未随原件提供，不将独立示例算作教材复现。

| 范围 | 实现 | 验证、证据 | 状态 |
|---|---|---|---|
| 正式：航线、朝向、进港减速、船体净距 | src/route.hpp、src/verify.cpp | 端点、中点、切线、C1、细分与包围圆；results/numeric.txt；报告第 2 节 | 已实现、已验证 |
| 正式：同机位遮挡、转向、驶入双灯 | src/harbor.cpp | docs/report/assets/early.png、sweep.png、port.png；报告第 1、3 节 | 已实现，已检查真实窗口帧缓冲 |
| 正式：扫过堤端与船身 | src/harbor.cpp | 关闭光锥、切换受光，对比同像素；docs/light_check.py、results/window.txt；报告第 3 节 | 已实现、已验证 |
| 正式：播放、定位与窗口 | src/harbor.cpp | GLUT 窗口回调测试暂停、继续、重播、跳帧、改为竖屏和退出；results/window.txt | 已实现；自动回调已验证，物理按键与观看体验待人工确认 |
| 练习 1：两种三次曲线 | src/curves.cpp | 等价切向量转换后 161 点比较；results/practice.txt | 已实现、已验证 |
| 练习 2：深度测试 | src/depth.cpp | 保持绘制顺序，开关深度比较重叠区像素；同上 | 已实现、已验证 |
| 练习 3：光照、纹理、透明 | src/material.cpp | 有方向光的棋盘纹理，读取两格及半透明覆盖像素与手算比较；同上 | 已实现、已验证 |
| 练习 4：教材例子 | src/evaluator.cpp | 依原件第二节给出的求值器调用顺序重建小例，在手算中点附近查实际绘制像素；同上 | 讲义示例已实现、已验证；是否对应特定教材例题待人工确认 |

三帧均为程序通过 glReadPixels 导出，不是桌面截图。核对原件归档后摘要与上列值一致。
