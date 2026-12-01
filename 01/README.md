# 实验一 OpenGL 及基本图形生成算法

## Assignment

第四部分的正式题目是：参照第一象限椭圆弧段的 BH 扫描转换算法，用中点 Bresenham 原理推导抛物线 y² = 100x 的绘制算法，并编程实现。

报告按实验目的、实验原理、实验步骤及源码、实验结果与分析四部分组织，重点写清斜率分区、中点判别式和递推过程，并附源码、实际运行截图与结果分析。提交材料为 PDF 报告和源码压缩包。

## Usage

在 macOS 上，从 project/01 目录运行以下命令，打开第四部分的抛物线窗口：

```sh
make -C src/part4-task/01-parabola-bresenham run
```

## File Tree

1. [docs/assignment/实验1 OpenGL及基本图形生成算法.docx](<docs/assignment/实验1 OpenGL及基本图形生成算法.docx>) 保存老师的原始实验要求。
2. [ENVIRONMENT.md](ENVIRONMENT.md) 记录 macOS 环境配置和环境检查方式；[Makefile](Makefile) 与 [src/environment_check.cpp](src/environment_check.cpp) 用于独立的 OpenGL 环境测试。
3. [src/part4-task/01-parabola-bresenham/parabola.hpp](src/part4-task/01-parabola-bresenham/parabola.hpp) 实现抛物线第一象限的整数点列生成。
4. [src/part4-task/01-parabola-bresenham/main.cpp](src/part4-task/01-parabola-bresenham/main.cpp) 是正式题的程序入口，负责窗口、对称绘制和尺寸调整。
5. [src/part4-task/01-parabola-bresenham/Makefile](src/part4-task/01-parabola-bresenham/Makefile) 提供编译、运行、点列测试、窗口检查和报告生成命令。
6. [src/part4-task/01-parabola-bresenham/test.cpp](src/part4-task/01-parabola-bresenham/test.cpp) 核对点列、分区交界及误差；[src/part4-task/01-parabola-bresenham/validation.txt](src/part4-task/01-parabola-bresenham/validation.txt) 保存已有验证记录。
7. [src/part3-practice/](src/part3-practice/) 保存第三部分六项练习，各子目录有独立的 Makefile。
8. [res/OpenGL-sample/](res/OpenGL-sample/) 保存第六项练习依赖的原始教材源码，由 [src/part3-practice/06-opengl-samples/Makefile](src/part3-practice/06-opengl-samples/Makefile) 生成 macOS 适配副本。
9. [docs/report/report.tex](docs/report/report.tex) 是报告源文件；[docs/report/assets/](docs/report/assets/) 保存校徽和运行截图；[docs/report/report.pdf](docs/report/report.pdf) 是生成的完整报告。
10. [submission/191242-20241003223-孙泽龙.pdf](submission/191242-20241003223-孙泽龙.pdf) 与 [submission/191242-20241003223-孙泽龙.zip](submission/191242-20241003223-孙泽龙.zip) 是准备提交的报告和源码包。
11. [.gitignore](.gitignore) 排除编译产物、系统杂项和报告编译缓存。
