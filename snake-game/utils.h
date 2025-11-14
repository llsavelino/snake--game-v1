#pragma once

#include "1consts.h"

#include <iostream>

auto gameOverMsg
(
     void
) -> void
{

    using namespace std;

    cout << MAGENTA;
    cout << "╔═════════════════════════════════════╗\n";
    cout << "║           💀 GAME OVER 💀           ║\n";
    cout << "╚═════════════════════════════════════╝\n";
    cout << RESET;
}

auto about
(
     void
) -> void
{

    using namespace std;

    cout << "\033[2J\033[H";
    cout << "GAME OVER: Não pode ir na direção oposta!" << endl;
}