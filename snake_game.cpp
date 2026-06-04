#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>
#include <sstream>

using namespace std;

// 设置控制台光标位置
void SetConsoleCursor(int x, int y) {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(hStdout, pos);
}

// 游戏常量
const int WIDTH = 40;
const int HEIGHT = 20;

// 方向枚举
enum Direction { UP, DOWN, LEFT, RIGHT };

// 结构体：表示2D坐标
struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class SnakeGame {
private:
    vector<Point> snake;           // 蛇的身体
    Point food;                    // 食物位置
    Direction currentDir;          // 当前方向
    Direction nextDir;             // 下一个方向
    int score;                     // 得分
    bool gameOver;                 // 游戏是否结束
    int speed;                     // 游戏速度

public:
    SnakeGame() : score(0), gameOver(false), speed(150) {
        srand(static_cast<unsigned>(time(0)));
        Initialize();
    }

    void Initialize() {
        snake.clear();
        // 蛇初始位置
        snake.push_back(Point(WIDTH / 2, HEIGHT / 2));
        snake.push_back(Point(WIDTH / 2 - 1, HEIGHT / 2));
        snake.push_back(Point(WIDTH / 2 - 2, HEIGHT / 2));

        currentDir = RIGHT;
        nextDir = RIGHT;
        score = 0;
        gameOver = false;

        GenerateFood();
    }

    void GenerateFood() {
        Point newFood;
        bool valid = false;

        while (!valid) {
            newFood.x = rand() % (WIDTH - 2) + 1;
            newFood.y = rand() % (HEIGHT - 2) + 1;

            valid = true;
            for (const auto& segment : snake) {
                if (segment == newFood) {
                    valid = false;
                    break;
                }
            }
        }

        food = newFood;
    }

    void HandleInput() {
        if (_kbhit()) {
            int key = _getch();

            switch (key) {
            case 'w':
            case 'W':
                if (currentDir != DOWN) nextDir = UP;
                break;
            case 's':
            case 'S':
                if (currentDir != UP) nextDir = DOWN;
                break;
            case 'a':
            case 'A':
                if (currentDir != RIGHT) nextDir = LEFT;
                break;
            case 'd':
            case 'D':
                if (currentDir != LEFT) nextDir = RIGHT;
                break;
            case 'q':
            case 'Q':
                gameOver = true;
                break;
            }
        }
    }

    void Update() {
        currentDir = nextDir;

        // 计算新头部位置
        Point newHead = snake[0];

        switch (currentDir) {
        case UP:
            newHead.y--;
            break;
        case DOWN:
            newHead.y++;
            break;
        case LEFT:
            newHead.x--;
            break;
        case RIGHT:
            newHead.x++;
            break;
        }

        // 检查撞墙
        if (newHead.x <= 0 || newHead.x >= WIDTH - 1 ||
            newHead.y <= 0 || newHead.y >= HEIGHT - 1) {
            gameOver = true;
            return;
        }

        // 检查撞到自己
        for (const auto& segment : snake) {
            if (segment == newHead) {
                gameOver = true;
                return;
            }
        }

        // 添加新头部
        snake.insert(snake.begin(), newHead);

        // 检查是否吃到食物
        if (newHead == food) {
            score += 10;
            if (speed > 50) speed -= 2;  // 增加难度
            GenerateFood();
        }
        else {
            // 移除尾部
            snake.pop_back();
        }
    }

    void Draw() {
        // 使用字符串缓冲区，减少闪烁
        stringstream buffer;

        // 绘制上边界
        for (int x = 0; x < WIDTH; x++) {
            buffer << "=";
        }
        buffer << "\n";

        // 绘制游戏区域
        for (int y = 1; y < HEIGHT - 1; y++) {
            buffer << "|";

            for (int x = 1; x < WIDTH - 1; x++) {
                Point current(x, y);
                bool drawn = false;

                // 绘制蛇头
                if (current == snake[0]) {
                    buffer << "@";
                    drawn = true;
                }
                // 绘制蛇身
                else {
                    for (size_t i = 1; i < snake.size(); i++) {
                        if (current == snake[i]) {
                            buffer << "o";
                            drawn = true;
                            break;
                        }
                    }
                }

                // 绘制食物
                if (!drawn && current == food) {
                    buffer << "*";
                    drawn = true;
                }

                // 绘制空白
                if (!drawn) {
                    buffer << " ";
                }
            }

            buffer << "|\n";
        }

        // 绘制下边界
        for (int x = 0; x < WIDTH; x++) {
            buffer << "=";
        }
        buffer << "\n";

        // 显示信息
        buffer << "Score: " << score << " | Length: " << snake.size() << "\n";
        buffer << "Controls: W/A/S/D - Move, Q - Quit\n";

        // 使用光标移动而不是清屏，一次性输出所有内容
        SetConsoleCursor(0, 0);
        cout << buffer.str();
        cout.flush();
    }

    void Run() {
        while (!gameOver) {
            Draw();
            HandleInput();
            Update();
            Sleep(speed);
        }

        // 游戏结束
        Draw();
        cout << "\n=== GAME OVER ===" << endl;
        cout << "Final Score: " << score << endl;
        cout << "Snake Length: " << snake.size() << endl;
    }
};

int main() {
    // 初始化控制台
    system("cls");
    
    // 隐藏光标
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(hStdout, &info);
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hStdout, &info);

    cout << "Snake Game" << endl;
    cout << "================================" << endl;
    Sleep(1000);

    SnakeGame game;
    game.Run();

    // 显示光标
    info.bVisible = TRUE;
    SetConsoleCursorInfo(hStdout, &info);

    cout << "\nPress any key to exit..." << endl;
    _getch();

    return 0;
}
