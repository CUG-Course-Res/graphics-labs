# 实验二 二维图形变换与观察

## Assignment

原始要求第四部分指定教材 p172-T6.15：自行编写 Sutherland-Hodgman 多边形裁剪算法，对题图中的多边形进行裁剪，画出每次裁剪对应的图形，并标明有序输入、输出顶点，用程序验证结果。

本题输入依次为 A(4,1)、B(5,4)、C(8,1)、D(6,8)、E(1,5)，裁剪窗口为 [2,6]×[2,6]。程序采用左、下、右、上的顺序，保留每轮顶点表和运行画面。正式报告只围绕本题，按实验目的、实验原理、实验步骤及源码、实验结果及分析四部分组织，附录引用正式程序及必要依赖。交付重点是逐轮推导、真实运行图、数值验证、报告和可复现的源码包。

## Usage

在 macOS 上，从 project/02 目录运行以下命令，打开第四部分的多边形裁剪窗口：

```sh
make -C src/part4-task/01-sutherland-hodgman run
```

## File Tree

以下路径均相对于本 project/02 目录。

1. docs/assignment/实验2 二维图形变换与观察.docx 保存老师的原始要求和题图。
2. src/part4-task/01-sutherland-hodgman/main.cpp 是正式程序入口，负责阶段选择、键盘响应和左右对照显示；src/part4-task/01-sutherland-hodgman/Makefile 提供构建、运行、测试及逐边过程输出入口。
3. src/common/polygon_clip.hpp 实现逐边裁剪、交点计算、顶点去重及每轮输入输出记录。
4. src/common/geometry.hpp 保存点、多边形和矩形定义、几何辅助函数及本题输入；src/common/ui.hpp 负责 OpenGL 窗口、图形、顶点表和帧缓冲读取；src/common/program.mk 保存公共构建规则。
5. src/verification/main.cpp 保存独立数值验证，正式程序目录的测试入口只运行多边形分组；src/verification/Makefile 负责构建验证程序。
6. src/part3-practice/01-transform/、src/part3-practice/02-line-polyline/、src/part3-practice/03-weiler-atherton/、src/part3-practice/04-opengl-observation/ 分别保存配套练习，不纳入正式报告。
7. docs/derivation.md 保存交点推导和逐轮顶点表；docs/acceptance.md 对照原文记录实现、验证和待确认状态；docs/environment.md 说明环境与兼容调整；docs/manual-check.md 保存人工验收步骤。
8. docs/report/report.tex 是正式报告源码，直接引用实际程序文件；docs/report/report.pdf 是编译结果；docs/report/assets/ 保存校徽、原始题图和四轮真实运行图。
9. docs/results/README.md 索引测试与运行证据；docs/results/t615-numeric.txt 保存正式题的多边形测试输出；docs/results/clip-trace.txt 保存逐边分类和顶点输出；docs/results/report-review.md 保存报告检查记录；docs/results/package-validation.txt 保存解压复现记录。
10. Makefile 提供项目级构建、验证、截图、报告和打包入口；docs/package.py 负责打包、校验和解压复现；.gitignore 排除构建产物、缓存、私密配置及可再生成的提交文件。
11. submission/191242-20241003223-孙泽龙.pdf 和 submission/191242-20241003223-孙泽龙.zip 是提交文件。ZIP 包含源码、构建文件、原始要求、说明、报告源文件及图片；README 修改后，已有 ZIP 不会自动同步。
