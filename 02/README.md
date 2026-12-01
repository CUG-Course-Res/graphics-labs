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

1. [docs/assignment/实验2 二维图形变换与观察.docx](<docs/assignment/实验2 二维图形变换与观察.docx>) 保存老师的原始要求和题图。
2. [src/part4-task/01-sutherland-hodgman/main.cpp](src/part4-task/01-sutherland-hodgman/main.cpp) 是正式程序入口，负责阶段选择、键盘响应和左右对照显示；[src/part4-task/01-sutherland-hodgman/Makefile](src/part4-task/01-sutherland-hodgman/Makefile) 提供构建、运行、测试及逐边过程输出入口。
3. [src/common/polygon_clip.hpp](src/common/polygon_clip.hpp) 实现逐边裁剪、交点计算、顶点去重及每轮输入输出记录。
4. [src/common/geometry.hpp](src/common/geometry.hpp) 保存几何定义和本题输入；[src/common/ui.hpp](src/common/ui.hpp) 负责窗口、图形、顶点表和帧缓冲读取；[src/common/program.mk](src/common/program.mk) 保存公共构建规则。
5. [src/verification/main.cpp](src/verification/main.cpp) 保存独立数值验证，正式程序目录的测试入口只运行多边形分组；[src/verification/Makefile](src/verification/Makefile) 负责构建验证程序。
6. [src/part3-practice/01-transform/](src/part3-practice/01-transform/)、[src/part3-practice/02-line-polyline/](src/part3-practice/02-line-polyline/)、[src/part3-practice/03-weiler-atherton/](src/part3-practice/03-weiler-atherton/)、[src/part3-practice/04-opengl-observation/](src/part3-practice/04-opengl-observation/) 保存配套练习，不纳入正式报告。
7. [docs/derivation.md](docs/derivation.md) 保存推导和顶点表；[docs/acceptance.md](docs/acceptance.md) 记录验收状态；[docs/environment.md](docs/environment.md) 说明环境与兼容调整；[docs/manual-check.md](docs/manual-check.md) 保存人工验收步骤。
8. [docs/report/report.tex](docs/report/report.tex) 是报告源码；[docs/report/report.pdf](docs/report/report.pdf) 是编译结果；[docs/report/assets/](docs/report/assets/) 保存校徽、题图和真实运行图。
9. [docs/results/](docs/results/) 保存测试与运行证据；[docs/results/t615-numeric.txt](docs/results/t615-numeric.txt) 是正式题测试输出；[docs/results/clip-trace.txt](docs/results/clip-trace.txt) 记录逐边裁剪；[docs/results/report-review.md](docs/results/report-review.md) 记录报告检查；[docs/results/package-validation.txt](docs/results/package-validation.txt) 记录解压复现。
10. [Makefile](Makefile) 提供项目级构建、验证、截图、报告和打包入口；[docs/package.py](docs/package.py) 负责打包与解压复现；[.gitignore](.gitignore) 排除构建产物、缓存、私密配置及可再生成的提交文件。

## 演示命令

从 02 目录执行，每行可单独运行。

| 命令 | 内容 |
|---|---|
| `make -C src/part4-task/01-sutherland-hodgman run` | **正式题兼练习 3：多边形逐边裁剪。** 按 `1` 至 `4` 依次查看左、下、右、上四轮的输入与输出，按 `0` 对照原图和最终结果。 |
| `make -C src/part4-task/01-sutherland-hodgman trace` | 在终端查看正式题每条边的内外判定、交点和输出顶点，不打开窗口。 |
| `make -C src/part3-practice/01-transform run` | 练习 1：按空格切换二维平移、缩放、旋转、对称、错切等变换。 |
| `make -C src/part3-practice/02-line-polyline run` | 练习 2：按 `1`、`2`、`3` 对比编码、中点细分和 Liang-Barsky 折线裁剪；按 `4` 查看点裁剪。 |
| `make -C src/part3-practice/03-weiler-atherton run` | 练习 4：按空格切换 Weiler-Atherton 裁剪样例，观察裁剪后分离的区域。 |
| `make -C src/part3-practice/04-opengl-observation run` | 练习 5 对照：按 `v` 切换视区，观察同一图形的显示位置。 |
