#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include <windows.h>
#include "tower.h"
#include "opponent.h"
#include "grid.h"
#include "castle.h"
#include "game.h"
using namespace std;

int main() {
    // Output:
    cout << "\nOutput:\n\n";

    SetConsoleOutputCP(CP_UTF8);

    Tower tower;
    Grid testGrid;
    Game game(testGrid);
    testGrid.placeCastle();
    // testGrid.placeTower();

    // Grid testGrid;
    Opponent opp;
    opp.placeEnemy(testGrid);
    opp.placeEnemy(testGrid);
    opp.placeEnemy(testGrid);
    cout << testGrid.enemiesOnGrid.size() << endl;
    // testGrid.placeTower();
    // testGrid.towerGuard();
    cout << "column " << testGrid.enemiesOnGrid[1].position[1] << endl;
    game.pushEnemy();
    cout << "column " << testGrid.enemiesOnGrid[1].position[1] << endl;
    testGrid.displayGrid();
    cout << endl;


    // testGrid.placeCastle();


    // new line
    cout << "\n";

    return 0;
}