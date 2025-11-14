#include "object.h"
#include "opponent.h"
#include "grid.h"
#include "castle.h"
#include "tower.h"
#include "enemy.h"
#include "game.h"
#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using namespace std;



int main() {
    // Output:
    SetConsoleOutputCP(CP_UTF8);
    cout << "\nOutput:\n\n";
    

    Tower tower;
    BlankSquare blank;
    Grid gameGrid; 
    Game game(gameGrid);
    Enemy enemy;
    gameGrid.placeTower2ForTest(3, 4);
    gameGrid.displayGrid();
    cout << gameGrid.matrix[2][3].view << endl;
    cout << gameGrid.matrix[2][3].isTower() << endl;
    gameGrid.matrix[2][3];
    // cout << blank.isTower() << endl;
    cout << tower.isTower() << endl;


    // int positions[2] = {5, 3};

    // positions[1]-= 1;
    // cout << positions[1] << endl;

    // string M[20][20];
    // for (int i = 0; i < 20; i++) {
    //     for (int j = 0; j < 20; j++) {
    //         M[i][j] =  " O ";
    //     }
    // }

    // for (int i = 0; i < 20; i++) {
    //     for (int j = 0; j < 20; j++) {
    //         cout << M[i][j];
    //     }
    //     cout << endl;
    // }

    cout << "\n";

    return 0;
}