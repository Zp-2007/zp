\# Tetris\_FTXUI

\## 项目简介

本项目为AI辅助驱动开发的C++终端俄罗斯方块游戏，基于FTXUI终端UI库实现可视化界面，完整实现方块生成、移动、旋转、碰撞检测、行消除、计分、游戏结束判定经典玩法，全程由AI辅助完成架构设计、代码编写、CMake配置。



\## 开发环境

\- C++17

\- CMake >= 3.16

\- FTXUI 终端UI框架

\- Windows/Linux/macOS 全平台兼容



\## 编译运行步骤

```bash

git clone https://github.com/你的用户名/Tetris\_FTXUI.git

cd Tetris\_FTXUI

mkdir build \&\& cd build

cmake ..

make -j4

./tetris\_game

