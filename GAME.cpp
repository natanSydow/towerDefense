#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include <windows.h>
#include "grid.h"
#include "game.h"
#include <thread> // for sleep func
#include <chrono> // that too
using namespace std;


int main() {
    // make the terminal print out emoijis and blank squares
    SetConsoleOutputCP(CP_UTF8);

    // Output:
    cout << "\nOutput:\n\n";

    Grid gameGrid;
    Opponent cpu;
    Game game(gameGrid);


    // game.putTowers(); // works?

    gameGrid.placeTower2ForTest(3, 4);
    gameGrid.placeTower2ForTest(3, 8);
    gameGrid.placeTower2ForTest(3, 12);
    gameGrid.placeTower2ForTest(3, 16);
    gameGrid.placeTower2ForTest(3, 6);
    gameGrid.placeTower2ForTest(3, 10);
    gameGrid.placeTower2ForTest(3, 14);
    gameGrid.placeTower2ForTest(3, 16);
    // Game starts!


    // while the enemies still on the grid or castle not destroyed:
    // or while 5th wave not over 
    gameGrid.displayGrid();
    for (int i = 0; i < 8; i++) {
        // gameLost = false

        // tbd
        cout << "TURN " << i+1 << '\n' << endl; 
        
        game.wave(); // just puts a single enemy for now // just puts a single enemy for now
        gameGrid.displayGrid();
        gameGrid.towerGuard();
        game.pushEnemy();
        game.enemyGone();
        // gameGrid.updateEnemiesPosition();
        gameGrid.displayGrid();
        cout << endl;

            /*
            while turn < 10:
                1. Put an enemy on the board 
            turn = 0
            while enemies on board == true and turn number < 10
                1. Put an enemy on the board (if turn num < 10)
                2. Check if the enemy within fire range and shoot if yes
                2.1 if enemy reaches 0 hp, dissapear
                3. enemy moves towards the castle
                4. If enemy reaches the last row, deal damage to castle and dissapear 
                5. turn += 1
            
            break if castle hp == 0 or if no enemies on board
            */
        
    }
    cout << endl;
    for (int i = 0; i < gameGrid.enemiesOnGrid.size(); i ++) {
        cout << "Enemy nr " << i << " remaining health: " << gameGrid.enemiesOnGrid[i].health << endl;
    }
    cout << "\n\n";


    return 0;
}