#include <iostream>
#include <string>
#include "grid.h" // 
#include "castle.h" // 
#include "opponent.h" //
#include "game.h" //
#define NOMINMAX // don't remember what these two are for 
#define WIN32_LEAN_AND_MEAN // but without them the program crashes 
#include <windows.h>
using namespace std;


int main() {
    SetConsoleOutputCP(CP_UTF8); // making the console print emoji symbols
    // Output:
    cout << "\nOutput:\n\n"; // for readability

    Grid gameGrid;
    Opponent CPU;
    Game game(gameGrid, CPU);

    // gameGrid.displayGrid();

    Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);

    game.initializeGameAuto(); 

    bool result = game.run();
    cout << "\n\n";
    if (result) {
        cout << "player won!" << endl;
    } else {
        cout << "player lost!!" << endl;
    }

    game.results();

    cout << "\n\n";

    return 0;

}