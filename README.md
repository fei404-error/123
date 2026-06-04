# 贪吃蛇游戏 (Snake Game)

一个用 C++ 编写的简单控制台贪吃蛇小游戏。

## 游戏规则

- 蛇用 `@` 表示头部，`o` 表示身体
- 食物用 `*` 表示
- 吃到食物会增加长度和10分，游戏速度会加快
- 碰到墙壁或自己会游戏结束

## 操作方式

- **W** - 向上移动
- **A** - 向左移动
- **S** - 向下移动
- **D** - 向右移动
- **Q** - 退出游戏

## 编译方法

### Windows (Visual Studio)

```bash
cl snake_game.cpp
snake_game.exe
```

### Windows (MinGW/GCC)

```bash
g++ -o snake_game.exe snake_game.cpp -std=c++11
snake_game.exe
```

### Windows (Clang)

```bash
clang++ -o snake_game.exe snake_game.cpp -std=c++11
snake_game.exe
```

## 功能特性

✅ 简单易上手的控制方式
✅ 实时得分显示
✅ 难度递增（蛇长变长时速度加快）
✅ 碰撞检测（墙壁、自身）
✅ 随机食物生成

## 项目结构

```
snake_game.cpp - 完整的游戏实现（单文件）
README.md      - 这个说明文件
```

## 游戏截图效果

```
========================================
|                                      |
|            @                         |
|            o                         |
|                    *                 |
|                                      |
========================================
Score: 10 | Length: 4
Controls: W/A/S/D - Move, Q - Quit
```

## 技术细节

- 使用 `vector` 存储蛇的身体段
- 使用 Windows API (`windows.h`, `conio.h`) 处理输入和控制台输出
- 采用面向对象设计 (`SnakeGame` 类)

## 注意事项

⚠️ 此程序依赖 Windows 特定库 (`windows.h`, `conio.h`)
⚠️ 需要在 Windows 系统上运行
⚠️ 需要 C++11 或更高版本的编译器

## 可能的改进方向

- 移植到跨平台库 (如 ncurses, SDL)
- 添加游戏暂停功能
- 添加不同难度等级
- 保存最高分
- 添加背景音效和音乐
