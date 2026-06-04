@echo off
REM 贪吃蛇游戏编译脚本

echo.
echo ========== Snake Game 编译脚本 ==========
echo.

REM 检查是否指定了参数
if "%1"=="clean" (
    echo 清理编译文件...
    del snake_game.exe 2>nul
    del snake_game.obj 2>nul
    echo 清理完成！
    goto end
)

REM 检查编译器
where cl >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo 使用 MSVC 编译器编译...
    cl snake_game.cpp /Fe:snake_game.exe
    goto run
)

where g++ >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo 使用 GCC 编译器编译...
    g++ -o snake_game.exe snake_game.cpp -std=c++11
    goto run
)

where clang++ >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo 使用 Clang 编译器编译...
    clang++ -o snake_game.exe snake_game.cpp -std=c++11
    goto run
)

echo 错误：未找到 C++ 编译器！
echo 请安装 Visual Studio、GCC 或 Clang
goto end

:run
if %ERRORLEVEL% == 0 (
    echo.
    echo 编译成功！正在运行游戏...
    echo.
    snake_game.exe
) else (
    echo.
    echo 编译失败！
    pause
)

:end
