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

1. **作业原件**
   - docs/assignment/实验3 三维变换与观察.docx：老师的原始作业文档，第四部分含 T7.7 题图和提交要求。
   - docs/assignment/CG03_1.cpp：原文内嵌的视图变换示例。
   - docs/assignment/CG03_2.cpp：原文内嵌的模型变换示例。
2. **程序与构建**
   - Makefile：编译、运行、验证、生成报告和打包的入口。
   - src/tetra.cpp：正式题程序入口，绘制四面体三视图并输出投影坐标。
   - src/geometry.hpp：四面体顶点与棱、投影矩阵及矩阵运算。
   - src/window.hpp：窗口文字绘制与帧缓冲图像输出。
   - src/check.cpp：将投影坐标与手算值比较，并检查零间距及逆旋转。
   - src/cube.cpp：配套练习，演示立方体的三维几何变换。
   - src/example.hpp：为老师的两个示例接入窗口头文件和取帧功能。
3. **报告与验证**
   - docs/report/report.tex：可编辑的正式报告，附录直接引用项目源码。
   - docs/report/report.pdf：由报告源文件编译得到的 PDF。
   - docs/report/assets/t7-7.png：从作业原件提取的四面体题图。
   - docs/report/assets/views.png：从程序帧缓冲读取的三视图结果。
   - docs/report/assets/cug-emblem.png：报告封面使用的校徽。
   - docs/frames.py：检查窗口帧并保存报告用图。
   - results/coordinates.txt：四个顶点在三个视图中的十二组坐标。
   - results/windows.txt：窗口尺寸、画面范围和帧间变化的检查记录。
   - docs/acceptance.md：作业要求、对应源码和验证结果的对照清单。
4. **提交文件**
   - docs/package.py：生成提交包，并在临时解压副本中验证构建。
   - submission/191242-20241003223-孙泽龙.pdf：提交用正式报告。
   - submission/191242-20241003223-孙泽龙.zip：包含源码、构建文件、原始材料、报告和验证记录的提交包。
