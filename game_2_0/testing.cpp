
#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include "object_2.h"
#include "blank_2.h"
#include "grid_2.h"
#include "castle_2.h"
#include "tower_2.h"
#include "enemy_2.h"
#include "opponent_2.h"
#include "Game_2.h"
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using namespace std;


int main() {
    SetConsoleOutputCP(CP_UTF8); // to make the console print emoji symbols
    // Output:
    cout << "\nOutput:\n\n"; // for readability

    Grid gameGrid;
    Opponent CPU;
    Game game(gameGrid, CPU);

    // gameGrid.displayGrid();

    Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);

    game.initializeGameAuto(); 
    // temporary solution
    bool result = game.run();
    if (result) {
        cout << "player won!" << endl;
    } else {
        cout << "player lost!!" << endl;
    }

    game.results();

    cout << "\n\n";

    return 0;

}


// game.orderPlacingATowerTest2(2, 4);
// game.orderPlacingATowerTest2(2, 6);
// game.orderPlacingATowerTest2(2, 8);
// game.orderPlacingATowerTest2(6, 9);
// game.orderPlacingATowerTest2(5, 10);

// for (int i = 1; i < 18; i += 2) {
//     game.orderPlacingEnemyTest(i);
//     game.orderTowersToAttack();
//     game.checkEnemyHealth();
//     game.orderEnemiesToMove();
// }

// gameGrid.displayGrid();

// while (game.enemiesOnGrid.size() > 0) {
//     game.orderEnemiesToMove();
//     game.orderTowersToAttack();
//     game.checkEnemyHealth();
// }

// gameGrid.displayGrid();
// castle->displayHealth();