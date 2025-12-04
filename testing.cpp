
#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include "object.h"
#include "blank.h"
#include "grid.h"
#include "castle.h"
#include "tower.h"
#include "enemy.h"
#include "opponent.h"
#include "game.h"
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using namespace std;

class testClass {
private:
    int priv = 5;
public:
    int pub = 3;

    void add2() {
        priv += 2;
    }

    void getPriv() {
        cout << priv;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8); // to make the console print emoji symbols
    // Output:
    cout << "\nOutput:\n\n"; // for readability
    testClass test;

    test.add2();
    test.getPriv();




    cout << "\n\n";

    return 0;

}


    // Grid gameGrid;
    // Opponent CPU;
    // Game game(gameGrid, CPU);

    // // gameGrid.displayGrid();

    // Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);

    // game.initializeGameAuto(); 
    // // temporary solution
    // bool result = game.run();
    // if (result) {
    //     cout << "player won!" << endl;
    // } else {
    //     cout << "player lost!!" << endl;
    // }

    // game.results();