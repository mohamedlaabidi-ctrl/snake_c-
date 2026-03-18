#include <iostream>
#include <conio.h> // For getch()
#include <windows.h> // For Sleep()
using namespace std;

char map[20][20]; // Game map
int snakeX, snakeY; // Snake head coordinates
int fruitX, fruitY; // Fruit coordinates
int score; // Player score
int tailX[100], tailY[100]; // Tail coordinates
int nTail; // Number of tails
int difficulty = 1; // 1-Easy, 2-Medium, 3-Hard

void Setup() {
    snakeX = 10; // Starting position of snake
    snakeY = 10;
    fruitX = rand() % 20; // Random fruit position
    fruitY = rand() % 20;
    score = 0;
    nTail = 0;
}

void Draw() {
    system("CLS"); // Clear screen
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (i == 0 || i == 19 || j == 0 || j == 19)
                map[i][j] = '#'; // Wall
            else
                map[i][j] = ' ';
        }
    }
    map[fruitX][fruitY] = '@'; // Fruit
    for (int i = 0; i < nTail; i++) {
        map[tailX[i]][tailY[i]] = 'o'; // Snake tail
    }
    map[snakeX][snakeY] = 'O'; // Snake head
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            cout << map[i][j];
        }
        cout << '\n';
    }
    cout << "Score: " << score << endl;
}

void Input() {
    if (_kbhit()) { // Check for keyboard input
        switch (_getch()) {
            case 'a': snakeY--; break;
            case 'd': snakeY++; break;
            case 'w': snakeX--; break;
            case 's': snakeX++; break;
            case '1': difficulty = 1; break; // Easy
            case '2': difficulty = 2; break; // Medium
            case '3': difficulty = 3; break; // Hard
        }
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = snakeX;
    tailY[0] = snakeY;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    if (snakeX == fruitX && snakeY == fruitY) {
        score += 10; // Increase score
        fruitX = rand() % 20;
        fruitY = rand() % 20;
        nTail++;
    }
    Sleep(100 / difficulty); // Game speed based on difficulty
}

int main() {
    Setup();
    while (true) {
        Draw();
        Input();
        Logic();
    }
    return 0;
}