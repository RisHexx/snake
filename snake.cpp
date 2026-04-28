#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <vector>
using namespace std;

bool gameOver = false;
// custom type of direction
enum Direction
{
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};
Direction dir = RIGHT;

vector<pair<int, int>> snake;

const int width = 20;
const int height = 10;
int x = width / 2;
int y = height / 2;

int foodX;
int foodY;
int score = 0;

void update()
{
    switch (dir)
    {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    default:
        break;
    }

    snake.insert(snake.begin(), {x, y});

    if (x >= width || x < 0 || y >= height || y < 0)
    {
        gameOver = true;
    }
    if (x == foodX && y == foodY)
    {
        score++;

        foodX = rand() % width;
        foodY = rand() % height;
    }
    else
    {
        snake.pop_back();
    }
    for (int i = 1; i < snake.size(); i++)
    {
        if (snake[i].first == x && snake[i].second == y)
        {
            gameOver = true;
        }
    }
}

void input()
{
    // _kbhit when key is pressed -> true
    if (_kbhit())
    {
        // _getch() Give me the key that was pressed
        switch (_getch())
        {
        case 'a':
            if (dir != RIGHT)
                dir = LEFT;
            break;
        case 'd':
            if (dir != LEFT)
                dir = RIGHT;
            break;
        case 'w':
            if (dir != DOWN)
                dir = UP;
            break;
        case 's':
            if (dir != UP)
                dir = DOWN;
            break;
        }
    }
}

void draw()
{
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++)
    {
        cout << "#";

        for (int j = 0; j < width; j++)
        {
            bool printed = false;

            for (auto segment : snake)
            {
                if (segment.first == j && segment.second == i)
                {
                    cout << "O";
                    printed = true;
                    break;
                }
            }

            if (!printed)
            {
                if (i == foodY && j == foodX)
                    cout << "F";
                else
                    cout << " ";
            }
        }

        cout << "#";
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    cout << "Score: " << score << endl;
}

int main()
{
    snake.push_back({x, y});
    srand(time(0));
    foodX = rand() % width;
    foodY = rand() % height;
    while (!gameOver)
    {
        system("cls");
        draw();
        input();
        update();
        Sleep(100);
    }

    return 0;
}