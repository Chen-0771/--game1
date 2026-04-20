#include <iostream>
#include <conio.h>   // 键盘输入 _kbhit() _getch()
#include <windows.h> // 控制台光标控制 Sleep()
#include <cstdlib>   // 随机数 rand() srand()
#include <ctime>     // 时间种子

using namespace std;

// 游戏全局参数
const int width = 40;  // 地图宽度
const int height = 20; // 地图高度
bool gameOver;         // 游戏结束标志
int snakeX, snakeY;   // 蛇头坐标
int fruitX, fruitY;   // 食物坐标
int score;            // 分数
int tailX[100], tailY[100]; // 蛇身坐标数组
int nTail;            // 蛇身长度
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN }; // 方向枚举
Direction dir;        // 当前移动方向

// 游戏初始化
void Setup()
{
    gameOver = false;
    dir = STOP;          // 初始静止
    snakeX = width / 2;  // 蛇头居中
    snakeY = height / 2;
    score = 0;           // 分数清零
    nTail = 0;           // 初始无蛇身

    // 随机生成食物位置
    srand(time(0));
    fruitX = rand() % width;
    fruitY = rand() % height;
}
//yse
// 绘制游戏界面
void Draw()
{
    system("cls"); // 清屏

    // 绘制上边界
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    // 绘制地图主体
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // 左边界
            if (j == 0)
                cout << "#";

            // 绘制蛇头
            if (i == snakeY && j == snakeX)
                cout << "O";
            // 绘制食物
            else if (i == fruitY && j == fruitX)
                cout << "F";
            // 绘制蛇身
            else
            {
                bool print = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }
                }
                // 空白区域
                if (!print)
                    cout << " ";
            }

            // 右边界
            if (j == width - 1)
                cout << "#";
        }
        cout << endl;
    }

    // 绘制下边界
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    // 显示分数
    cout << "Score: " << score << endl;
}

// 键盘输入控制
void Input()
{
    if (_kbhit()) // 检测是否有按键按下
    {
        switch (_getch()) // 获取按键
        {
        case 'a': // 左移
            if (dir != RIGHT) // 禁止反向移动
                dir = LEFT;
            break;
        case 'd': // 右移
            if (dir != LEFT)
                dir = RIGHT;
            break;
        case 'w': // 上移
            if (dir != DOWN)
                dir = UP;
            break;
        case 's': // 下移
            if (dir != UP)
                dir = DOWN;
            break;
        case 'x': // 退出游戏
            gameOver = true;
            break;
        }
    }
}

// 游戏逻辑
void Logic()
{
    // 蛇身跟随蛇头移动（更新坐标）
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = snakeX;
    tailY[0] = snakeY;
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // 蛇头移动
    switch (dir)
    {
    case LEFT:
        snakeX--;
        break;
    case RIGHT:
        snakeX++;
        break;
    case UP:
        snakeY--;
        break;
    case DOWN:
        snakeY++;
        break;
    default:
        break;
    }

    // 撞墙检测
    if (snakeX < 0 || snakeX >= width || snakeY < 0 || snakeY >= height)
        gameOver = true;

    // 撞自身检测
    for (int i = 0; i < nTail; i++)
    {
        if (tailX[i] == snakeX && tailY[i] == snakeY)
            gameOver = true;
    }

    // 吃到食物
    if (snakeX == fruitX && snakeY == fruitY)
    {
        score += 10;    // 加分
        nTail++;        // 蛇身加长
        // 重新生成食物
        fruitX = rand() % width;
        fruitY = rand() % height;
    }
}

// 主函数
int main()
{
    Setup(); // 初始化游戏
    while (!gameOver) // 游戏主循环
    {
        Draw();    // 绘制界面
        Input();   // 处理输入
        Logic();   // 逻辑更新
        Sleep(100); // 控制游戏速度（数值越小速度越快）
    }
    return 0;
}