# 计算机图形学第四次作业

在第四次作业目录（`project/04/`）中打开终端，执行：

```sh
make run
```

下文所有命令均在该目录下运行。动画启动后自动播放：船约十秒绕堤入港，停留、淡出后循环。3.2 秒时堤端先亮，4.8 秒时暖光扫过船舷。

## 运行

已测试 macOS 26.6.2、arm64、Apple Clang 21、C++17、系统 OpenGL/GLUT。报告用 XeLaTeX、ctex 与 Times New Roman，打包用 Python 3 标准库。运行图形程序需要图形登录会话。

| 命令 | 内容及操作 |
|---|---|
| `make` / `make run` | 构建全部图形程序 / 启动正式动画。空格暂停或继续，`r` 重播，`1`、`2`、`3` 暂停在 0.65、4.8、9.6 秒；`q` 或 Esc 退出。 |
| `make curves` | 三次 Bezier 与等价 Hermite；空格切换表示。 |
| `make depth` | 两个重叠图形；空格切换深度测试。 |
| `make material` | 光照棋盘纹理；空格显示或移去半透明覆盖。 |
| `make evaluator` | 按老师讲义的求值器调用绘曲线；无交互模式。所有练习均用 `q` 或 Esc 退出。 |
| `make check` / `make practice-check` | 正式数值检查 / 在窗口中验证各练习。 |
| `make check-window` / `make evidence` | 窗口回调与同像素受光比较 / 重新导出三张报告图片（macOS 的 sips）。 |
| `make report` / `make package` / `make verify-package` | 编译三遍生成报告 / 生成 PDF 与 ZIP / 临时解压、核对每个文件、重新构建和编译报告。 |
| `make clean` | 清理本实验 build/。保留图片、数值证据、报告与提交包。 |

任意定位示例：`./build/harbor --time 4.8`。加 `--capture build/sample.ppm` 可导出当前帧并退出；`--portrait` 用竖屏；`--no-shaft` 不画光锥，`--no-light` 不加塔灯的表面受光。默认均不开启这些调试选项。

如需桌面截图：`make run` 后依次按 `1`、`2`、`3`，各截窗口一张，分别保留船头下部被堤遮挡、转弯受光和双灯间进港状态；现有报告使用的是帧缓冲图，不需要用桌面截图冒充它。

Windows 未实测。可使用 MSYS2/MinGW 的 GNU Make、C++17 与 freeglut，指定 `make CXX=g++ GL="-lfreeglut -lopengl32 -lglu32"`，确保 freeglut DLL 可被找到；不用 macOS framework。导出 PPM 不依赖 sips，在 Windows 上需自行将 PPM 无损转为 PNG。报告可直接使用包内 PNG。

## 材料

- `src/`：正式绘制 harbor.cpp、航线 route.hpp、公共图形工具 gl.hpp、数值检查 verify.cpp；其余为配套练习。
- `docs/assignment/实验4 真实感图形绘制.docx`：老师原件，未改写。`docs/acceptance.md` 区分正式作品和练习。
- `docs/report/`：可编辑报告、编译成品与素材。校徽沿用课程报告模板；三张关键帧来自本程序，其余场景几何、水纹和练习纹理均由程序生成。
- `results/`：本机数值、测光、窗口回调与练习的文本记录。`docs/light_check.py` 可重复生成测光数据。
- `submission/`：最终学号命名的 PDF 和 ZIP，由 `make package` 生成，不纳入 Git。ZIP 内目录以本实验为根，解压后可直接执行 `make`。

## 演示命令

从 04 目录执行，每行可单独运行。

| 命令 | 内容 |
|---|---|
| `make run` | **正式题：《过堤灯》进港动画。** 按 `1` 看船头被堤遮挡，`2` 看船舷受光，`3` 看船驶入双灯之间；空格暂停或继续，`r` 重播。 |
| `make curves` | 练习 1：按空格切换 Bézier 与 Hermite 表示，观察两种表示对应同一条曲线。 |
| `make depth` | 练习 2：按空格开关深度测试，对比重叠区域中哪个图形可见。 |
| `make material` | 练习 3：观察受光的棋盘纹理，按空格切换半透明覆盖。 |
| `make evaluator` | 练习 4：观察按讲义重建的 OpenGL 求值器示例绘制的曲线。 |
