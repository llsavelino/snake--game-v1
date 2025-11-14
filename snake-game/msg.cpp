#include "msg.h"
#include "global.h"
#include <iostream>

template<
    typename T1, typename T2
>
void get_end(
    T1 score, T2 tail
) {

    using namespace std;

    cout << "\033[?25h";
    cout << "\033[2J\033[H";

    cout << MAGENTA;
    cout << "╔═════════════════════════════════════╗\n";
    cout << "║           💀 GAME OVER 💀           ║\n";
    cout << "╚═════════════════════════════════════╝\n";
    cout << RESET;

    cout << YELLOW << "Pontuação Final: " << score << "\n";
    cout << GREEN << "Tamanho da Cobra: " << (tail.size() + 1) << "\n" << RESET;
    cout << "\nPressione Enter para sair..." << endl;
    
    return;
}