#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include <windows.h>
using namespace std;

/*
Task nr 1 - Implement a 20×20 grid as the game board.

Plan
1. create a 20x20 matrix, initialize with empty squares (▢)
2. 
*/

class Grid {
public:
    string matrix[20][20];

    void initialize() {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                BlankSquare emptySquare
                matrix[i][j] = " ▢ ";
            }
        }
        matrix[19][9] = " 🏰 ";
        matrix[19][8] = " ♜ ";
    }

    void displayCell(int x, int y) {
        cout << matrix[x][y];
    } 
    void displayGrid() {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                cout << matrix[i][j];
            }
            cout << endl;
        }
    }

    void changeCell(int x, int y, string sth) {
        matrix[x][y] = sth;
    }

};



int main() {
    // Output:
    cout << "\nOutput:\n\n";
    
    // Makes console output use UTF-8 so emojis and symbols print correctly
    SetConsoleOutputCP(CP_UTF8);

    Grid testGrid;
    testGrid.initialize();
    // testGrid.displayGrid();

    testGrid.changeCell(4, 5, " s ");
    testGrid.displayGrid();

    // new line
    cout << "\n";

    return 0;
}