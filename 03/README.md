# 实验三：三维变换与观察

## Assignment

第四部分的指定题目是教材第七章 T7.7：按题图给出的四面体顶点编写三视图程序，展开时平移量取 1，输出主视图、俯视图和侧视图。

提交报告须包含实验目的、实验原理、实验步骤及源码、实验结果及分析四部分。本项目提交 PDF 报告和源码 ZIP；报告用四个顶点的投影坐标核对程序输出的三视图。

## Usage

从本项目目录 project/03 运行以下命令，即可编译并打开四面体三视图窗口：

```sh
make run
```

## File Tree

1. [Makefile](Makefile)：编译、运行、验证、生成报告和打包的统一入口。
2. [src/](src/)：正式程序、配套练习与测试源码。
   - [src/tetra.cpp](src/tetra.cpp)：T7.7 程序入口，绘制四面体三视图并输出投影坐标。
   - [src/geometry.hpp](src/geometry.hpp)：定义四面体顶点、棱和投影矩阵。
   - [src/window.hpp](src/window.hpp)：绘制窗口文字并读取帧缓冲图像。
   - [src/check.cpp](src/check.cpp)：用手算坐标核对投影，并检查零间距及逆旋转。
   - [src/cube.cpp](src/cube.cpp)：演示立方体三维几何变换的配套练习。
   - [src/example.hpp](src/example.hpp)：为老师的两个示例提供窗口头文件和取帧功能。
3. [docs/assignment/](docs/assignment/)：老师的作业原件和内嵌示例。
   - [docs/assignment/实验3 三维变换与观察.docx](<docs/assignment/实验3 三维变换与观察.docx>)：第四部分含 T7.7 题图和提交要求。
   - [docs/assignment/CG03_1.cpp](docs/assignment/CG03_1.cpp)：视图变换示例。
   - [docs/assignment/CG03_2.cpp](docs/assignment/CG03_2.cpp)：模型变换示例。
4. [docs/report/](docs/report/)：正式报告及排版素材。
   - [docs/report/report.tex](docs/report/report.tex)：可编辑的报告源文件，附录直接引用程序源码。
   - [docs/report/report.pdf](docs/report/report.pdf)：编译后的报告。
   - [docs/report/assets/t7-7.png](docs/report/assets/t7-7.png)：从作业原件提取的四面体题图。
   - [docs/report/assets/views.png](docs/report/assets/views.png)：从程序帧缓冲读取的三视图。
   - [docs/report/assets/cug-emblem.png](docs/report/assets/cug-emblem.png)：报告封面使用的校徽。
5. [results/](results/)：数值验证与窗口检查记录。
   - [results/coordinates.txt](results/coordinates.txt)：四个顶点在三个视图中的十二组坐标。
   - [results/windows.txt](results/windows.txt)：窗口尺寸、画面范围和帧间变化。
6. [docs/acceptance.md](docs/acceptance.md)：作业要求、源码与验证结果的对照清单。
7. [docs/frames.py](docs/frames.py)：检查窗口帧并保存报告用图。
8. [docs/package.py](docs/package.py)：生成提交包并验证解压后的项目能否构建。

## 演示命令

从 03 目录执行，每行可单独运行。

| 命令 | 内容 |
|---|---|
| `make run` | **正式题兼练习 2：四面体三视图。** 对比主视图重合的 A/B 和侧视图重合的 B/C；小写 `l` 切换顶点标签。 |
| `make trace` | 在终端打印四个顶点在三个视图中的展开坐标，不打开窗口。 |
| `make cube` | 练习 1、3：显示立方体。`t` 平移、`s` 缩放、`r` 旋转、`h` 错切、`m` 镜像，`0` 复位。 |
| `make view` | 练习 4，老师示例一：视图变换，观察视点变化对画面的影响。 |
| `make model` | 练习 4，老师示例二：模型变换，与视图变换对照。 |
