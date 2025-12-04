#ifndef GRID_H
#define GRID_H

#include "lib_std_facilities.h"
#include "object.h"
#include "castle.h"
#include "blank.h"
#include "lib_std_facilities.h"

class Grid {
public: 
    Object* matrix[20][20]; 
    Grid() {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                matrix[i][j] = new Blank();
            }
        }
        matrix[19][9] = new Castle();
    }

    void displayGrid() {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                cout << *matrix[i][j];
            }
            cout << "\n" << endl;
        }
        cout << "\n" << endl;
    }

    void swap(int oldR, int oldC, int newR, int newC) { // for moving the enemies on the grid
        matrix[newR][newC] = matrix[oldR][oldC];
        matrix[oldR][oldC] = new Blank();
    }

    void enemyRemoved(int row, int col) { // replacing dead enemies with a blank square
        matrix[row][col] = new Blank();
    }
    
    virtual ~Grid() = default;

};

#endif