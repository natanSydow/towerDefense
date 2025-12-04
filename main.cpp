#include <iostream>
#include <string>
#include "grid.h" 
#include "castle.h" 
#include "opponent.h" 
#include "game.h" 
#define NOMINMAX 
#define WIN32_LEAN_AND_MEAN 
#include <windows.h>
using namespace std;


int main() {
    SetConsoleOutputCP(CP_UTF8); // making the console print emoji symbols

    // Output:
    cout << "\n\n"; // for readability

    Grid gameGrid;
    Opponent CPU;
    Game game(gameGrid, CPU);
    // Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);

    game.initializeGameAuto(); 

    bool result = game.run();
    cout << "\n\n";
    if (result) {
        cout << "player won!" << endl;
    } else {
        cout << "player lost!!" << endl;
    }

    game.results();
    
    cout << "\n\n"; // for readability

    return 0;

}