#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

class SnakeGame {
private:
    int width, height;
    int x, y, fruitX, fruitY, score;
    int tailX[100], tailY[100];
    int nTail;
    bool gameOver;
    enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN};
    eDirection dir;

public:
    SnakeGame(int w, int h)
    : width(w), height(h), gameOver(false), nTail(0), score(0) {
        x = w / 2;
        y = h / 2;
        fruitX = rand() % width;
        fruitY = rand() % height;
        dir = STOP;
    }

    void Setup() {
        gameOver = false;
        nTail = 0;
        score = 0;
    }

    void Draw() {
        system("cls");
        for (int i = 0; i < width + 2; i++) cout << "#"; 
        cout << '\n';
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (j == 0) cout << "#"; 
                if (i == y && j == x) cout << "O"; 
                else if (i == fruitY && j == fruitX) cout << "F"; 
                else {
                    bool draw = false;
                    for (int k = 0; k < nTail; k++) {
                        if (tailX[k] == j && tailY[k] == i) {
                            cout << "o"; 
                            draw = true;
                        }
                    }
                    if (!draw) cout << " "; 
                }
                if (j == width - 1) cout << "#";
            }
            cout << '\n';
        }
        for (int i = 0; i < width + 2; i++) cout << "#"; 
        cout << '\n';
        cout << "Score: " << score << '\n';
    }

    void Input() {
        if (_kbhit()) {
            switch (_getch()) {
                case 'a': dir = LEFT; break;
                case 'd': dir = RIGHT; break;
                case 'w': dir = UP; break;
                case 's': dir = DOWN; break;
                case 'x': gameOver = true; break;
            }
        }
    }

    void Logic() {
        int prevX = tailX[0];
        int prevY = tailY[0];
        int prev2X, prev2Y;
        tailX[0] = x;
        tailY[0] = y;
        for (int i = 1; i < nTail; i++) {
            prev2X = tailX[i];
            prev2Y = tailY[i];
            tailX[i] = prevX;
            tailY[i] = prevY;
            prevX = prev2X;
            prevY = prev2Y;
        }
        switch (dir) {
            case LEFT: x--; break;
            case RIGHT: x++; break;
            case UP: y--; break;
            case DOWN: y++; break;
            default: break;
        }
        if (x >= width) x = 0; else if (x < 0) x = width - 1;
        if (y >= height) y = 0; else if (y < 0) y = height - 1;
        for (int i = 0; i < nTail; i++) {
            if (tailX[i] == x && tailY[i] == y) gameOver = true; 
        }
        if (x == fruitX && y == fruitY) {
            score += 10;
            fruitX = rand() % width;
            fruitY = rand() % height;
            nTail++;
        }
    }

    void Run() {
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(10); // Small delay
        }
    }
};

int main() {
    SnakeGame game(20, 20);
    game.Setup();
    game.Run();
    return 0;
}