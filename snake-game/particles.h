#pragma once

#include <iostream>

#include <random>     // para random_device, mt19937, uniform_int_distribution
#include <thread>     // para this_thread::sleep_for
#include <chrono>     // para chrono::milliseconds

#include "1consts.h"
#include "0os.h"

using namespace std;

string randomColor() { string colors[] = { RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE }; return colors[rand() % 7]; }

void particleExplosionPlusPlus(int x, int y, int numParticles = 150, int delay = 10) {
    cout << "\033[2J\033[H"; // limpa tela
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> dx(-15, 15);
    uniform_int_distribution<> dy(-8, 8);
    uniform_int_distribution<> symbolDist(0, 3);

    const char symbols[] = { '*', '+', 'o', '.' };

    for (int i = 0; i < numParticles; i++) {
        int px = x + dx(gen);
        int py = y + dy(gen);

        if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
            cout << "\033[" << py << ";" << px << "H"
                << randomColor()
                << symbols[symbolDist(gen)]
                << RESET;
        }
        sleep_ms(delay);
    }
    cout << "\033[H" << RESET;
}

void particleExplosion(int x, int y) {
    cout << "\033[2J\033[H";
    for (int i = 0; i < 100; i++) {
        int px = x + (rand() % 20 - 10);
        int py = y + (rand() % 10 - 5);
        if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
            cout << "\033[" << py << ";" << px << "H" << randomColor() << "*" << RESET;
        }
        sleep_ms(5);
    }
    cout << "\033[H" << RESET;
}

void particleExplosionPlus(int x, int y) {
    cout << "\033[2J\033[H"; // limpa tela

    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> dx(-15, 15);
    uniform_int_distribution<> dy(-8, 8);
    uniform_int_distribution<> symbolDist(0, 3);

    const char symbols[] = { '*', '+', 'o', '.' };

    for (int i = 0; i < 150; i++) { // mais partículas
        int px = x + dx(gen);
        int py = y + dy(gen);

        if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
            cout << "\033[" << py << ";" << px << "H"
                << randomColor()
                << symbols[symbolDist(gen)]
                << RESET;
        }
        sleep_ms(8); // tempo ajustado para suavidade
    }

    cout << "\033[H" << RESET;
}