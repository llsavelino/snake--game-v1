#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cmath>

#include <random>     // para random_device, mt19937, uniform_int_distribution
#include <thread>     // para this_thread::sleep_for
#include <chrono>     // para chrono::milliseconds

#include "0os.h"
#include "utils.h"
#include "1consts.h"
#include "particles.h"

using namespace std;

bool gameOver{};
int 
    score{}, headX{}, headY{},
    foodX1{}, foodY1{}, foodX2{}, 
    foodY2{}, foodX3{}, foodY3{}, 
    foodX4{}, foodY4{}, badFoodX1{}, 
    badFoodY1{}, badFoodX2{}, badFoodY2{}, 
    badFoodX3{}, badFoodY3{},
    speedFoodX{}, speedFoodY{},
    randomFoodX{}, randomFoodY{},
    slowFoodX{}, slowFoodY{};

bool speedBoostActive{ false };
int speedBoostTimer{ 0 };
bool slowActive{ false };
int slowTimer{ 0 };


const char fruitSymbols[] = { '$', '@', '&', '%' }, fruitSymbolsBad[] = { 'z', 'x', 'w' };
const string fruitColors[] = { YELLOW, BLUE }, fruitColorsBad[] = { RED, MAGENTA };

struct TailSegment { int x, y; }; vector<TailSegment> tail;

enum Direction { STOP = 0x00, LEFT, RIGHT, UP, DOWN }; Direction dir;

string lastFrame{ "" };

void ConfigSetup() {
    gameOver = false; dir = STOP;
    headX = WIDTH / 2; headY = HEIGHT / 2;
    score = 0; tail.clear();
    lastFrame = ""; srand(time(0));

    foodX1 = rand() % (WIDTH - 2) + 1; foodY1 = rand() % (HEIGHT - 2) + 1; foodX2 = rand() % (WIDTH - 2) + 1; foodY2 = rand() % (HEIGHT - 2) + 1;
    foodX3 = rand() % (WIDTH - 2) + 1; foodY3 = rand() % (HEIGHT - 2) + 1; foodX4 = rand() % (WIDTH - 2) + 1; foodY4 = rand() % (HEIGHT - 2) + 1;

    badFoodX1 = rand() % (WIDTH - 2) + 1; badFoodY1 = rand() % (HEIGHT - 2) + 1; badFoodX2 = rand() % (WIDTH - 2) + 1;
    badFoodY2 = rand() % (HEIGHT - 2) + 1; badFoodX3 = rand() % (WIDTH - 2) + 1; badFoodY3 = rand() % (HEIGHT - 2) + 1;

    speedFoodX = rand() % (WIDTH - 2) + 1; speedFoodY = rand() % (HEIGHT - 2) + 1;
    randomFoodX = rand() % (WIDTH - 2) + 1; randomFoodY = rand() % (HEIGHT - 2) + 1;

    slowFoodX = rand() % (WIDTH - 2) + 1; slowFoodY = rand() % (HEIGHT - 2) + 1;
    
    setupTerminal();
}

void Draw() {
    stringstream ss;

    // --- Bordas animadas com cor pulsante ---
    int pulse = (int)(sin(clock() / 300.0) * 127 + 128);
    string subborderColor = "\033[38;2;0;" + to_string(pulse) + ";" + to_string(255 - pulse) + "m";
    string borderColor = "\033[38;2;" + to_string(pulse) + ";" + to_string(128) + ";" + to_string(255 - pulse) + "m";

    ss << subborderColor;
    for (int i = 0; i < WIDTH + 2; i++) ss << "_";
    ss << RESET << "\n";
    ss << borderColor;
    for (int i = 0; i < WIDTH + 2; i++) ss << ((i % 2 == 0) ? "#" : "=");
    ss << RESET << "\n";

    for (int i = 0; i < HEIGHT; i++) {
        ss << borderColor << ((i % 2 == 0) ? "#" : "|") << RESET;
        for (int j = 0; j < WIDTH; j++) {
            if (i == headY && j == headX) ss << CYAN << "O" << RESET;
            else if (i == foodY1 && j == foodX1) ss << fruitColors[0]          << fruitSymbols[0]    << RESET;
            else if (i == foodY2 && j == foodX2) ss << fruitColors[1]          << fruitSymbols[1]    << RESET;
            else if (i == foodY3 && j == foodX3) ss << fruitColors[0]          << fruitSymbols[2]    << RESET;
            else if (i == foodY4 && j == foodX4) ss << fruitColors[1]          << fruitSymbols[3]    << RESET;
            else if (i == badFoodY1 && j == badFoodX1) ss << fruitColorsBad[0] << fruitSymbolsBad[0] << RESET;
            else if (i == badFoodY2 && j == badFoodX2) ss << fruitColorsBad[1] << fruitSymbolsBad[1] << RESET;
            else if (i == badFoodY3 && j == badFoodX3) ss << fruitColorsBad[0] << fruitSymbolsBad[2] << RESET;
            else if (i == speedFoodY && j == speedFoodX) ss                    << "!"                << RESET;
            else if (i == randomFoodY && j == randomFoodX) ss                  << "?"                << RESET;
            else if (i == slowFoodY && j == slowFoodX) ss                      << "~"                << RESET;

            else {
                bool isTail = false;
                for (const auto& segment : tail) {
                    if (segment.x == j && segment.y == i) {
                        ss << GREEN << "o" << RESET;
                        isTail = true;
                        break;
                    }
                }
                if (!isTail) ss << " ";
            }
        }
        ss << borderColor << ((i % 2 == 0) ? "#" : "|") << RESET << "\n";
    }

    ss << borderColor;
    for (int i = 0; i < WIDTH + 2; i++) ss << ((i % 2 == 0) ? "#" : "=");
    ss << RESET << "\n";
    ss << subborderColor;
    for (int i = 0; i < WIDTH + 2; i++) ss << "'";
    ss << RESET << "\n";

    ss << YELLOW << "Pontuação: " << score
        << " | Tamanho: " << (tail.size() + 1) << RESET << "\n";
    ss << WHITE << "Controles: W/A/S/D ou 8/4/5/6 | Sair: X/0\n" << RESET;

    string currentFrame = ss.str();
    if (currentFrame != lastFrame) {
        cout << "\033[H" << currentFrame << flush;
        lastFrame = currentFrame;
    }
}

void Input() {
    char c = getch_nonblock();

    if (dir == LEFT && (c == 'd' || c == 'D' || c == '6')) { about(); gameOver = true; return; }
    if (dir == RIGHT && (c == 'a' || c == 'A' || c == '4')) { about(); gameOver = true; return; }
    if (dir == UP && (c == 's' || c == 'S' || c == '5')) { about(); gameOver = true; return; }
    if (dir == DOWN && (c == 'w' || c == 'W' || c == '8')) { about(); gameOver = true; return; }


    switch (c) {
    case 'a': case 'A': case '4': if (dir != RIGHT) dir = LEFT; break;
    case 'd': case 'D': case '6': if (dir != LEFT) dir = RIGHT; break;
    case 'w': case 'W': case '8': if (dir != DOWN) dir = UP; break;
    case 's': case 'S': case '5': if (dir != UP) dir = DOWN; break;
    case 'x': case 'X': case '0': gameOver = true; break;
    default: break;
    }
}

void Logic() {
    if (!tail.empty()) {
        for (size_t i = tail.size() - 1; i > 0; --i) tail[i] = tail[i - 1];
        tail[0].x = headX;
        tail[0].y = headY;
    }

    int prevHeadX{ headX }, prevHeadY{ headY };

    switch (dir) { case LEFT: headX--; break; case RIGHT: headX++; break; case UP: headY--; break; case DOWN: headY++; break; default: break; }

    if (headX >= WIDTH) headX = 0;
    else if (headX < 0) headX = WIDTH - 1;
    if (headY >= HEIGHT) headY = 0;
    else if (headY < 0) headY = HEIGHT - 1;

    for (const auto& segment : tail) {
        if (segment.x == headX && segment.y == headY) {
            gameOver = true;
            return;
        }
    }

    if (headX == slowFoodX && headY == slowFoodY) {
        score -= 5;
        slowActive = true;
        slowTimer = 30; // dura 30 ciclos
        slowFoodX = rand() % (WIDTH - 2) + 1;
        slowFoodY = rand() % (HEIGHT - 2) + 1;
    }

    if (slowActive) {
        slowTimer--;
        if (slowTimer <= 0) slowActive = false;
    }

    if (headX == speedFoodX && headY == speedFoodY) {
        score += 5;
        speedBoostActive = true;
        speedBoostTimer = 30; // dura 30 ciclos
        speedFoodX = rand() % (WIDTH - 2) + 1;
        speedFoodY = rand() % (HEIGHT - 2) + 1;
    }

    // reduzir timer
    if (speedBoostActive) {
        speedBoostTimer--;
        if (speedBoostTimer <= 0) speedBoostActive = false;
    }

    if (headX == randomFoodX && headY == randomFoodY) {
        int effect = rand() % 2; // 0 ou 1
        if (effect == 0) {
            // aumenta cobra
            tail.push_back({ prevHeadX, prevHeadY });
            score += 20;
        }
        else {
            // diminui cobra
            if (!tail.empty()) tail.pop_back();
            score -= 10;
        }
        randomFoodX = rand() % (WIDTH - 2) + 1;
        randomFoodY = rand() % (HEIGHT - 2) + 1;
    }

    auto eatFruit = [&](int& fx, int& fy, int&& points) {
        if (headX == fx && headY == fy) {
            score += points;
            tail.push_back({ prevHeadX, prevHeadY });

            bool validFood = false;
            while (!validFood) {
                fx = rand() % (WIDTH - 2) + 1;
                fy = rand() % (HEIGHT - 2) + 1;
                validFood = true;
                for (const auto& segment : tail)
                    if (segment.x == fx && segment.y == fy)
                        validFood = false;
            }
        }
    };

    auto eatBadFruit = [&](int& fx, int& fy, int&& points) {
        if (headX == fx && headY == fy) {
            if (!tail.empty()) { tail.pop_back(); }
            score -= points;

            bool validFood = false;
            while (!validFood) {
                fx = rand() % (WIDTH - 2) + 1;
                fy = rand() % (HEIGHT - 2) + 1;
                validFood = true;
                for (const auto& segment : tail)
                    if (segment.x == fx && segment.y == fy)
                        validFood = false;
            }
        }
    };

    eatBadFruit(badFoodX1, badFoodY1, -5);
    eatBadFruit(badFoodX2, badFoodY2, -10);
    eatBadFruit(badFoodX3, badFoodY3, -15);

    eatFruit(foodX1, foodY1, 10); eatFruit(foodX2, foodY2, 15);
    eatFruit(foodX3, foodY3, 20); eatFruit(foodX4, foodY4, 25);

}

int main() {
    cout << "\033[2J\033[H\033[?25l" << flush;
   
    ConfigSetup(); while (!gameOver) { 
        Draw(); Input(); Logic();

        int baseSpeed{ 90 };
        if (speedBoostActive) { baseSpeed = 50; } if (slowActive) { baseSpeed = 130; }
        sleep_ms(baseSpeed);

    
    }

    const int killAnimation__{ headX + rand() % 7 - headY + rand() % 7 };
    const int __killAnimation{ headX - rand() % 7 + headY - rand() % 7 };

    particleExplosionPlus(__killAnimation, killAnimation__);
    sleep_ms(300);

    restoreTerminal();
    cout << "\033[?25h";
    cout << "\033[2J\033[H";

    gameOverMsg();

    cout << "Pontuação Final: " << score << "\n";
    cout << "Tamanho da Cobra: " << (tail.size() + 1) << "\n" << RESET;
    cout << "\nPressione Enter para sair..." << endl;
    cin.get();
    return 0;
    /*
        tpg
    */
}
