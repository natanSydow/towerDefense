#ifndef GRID_H
#define GRID_H

#include "lib_std_facilities.h"
#include "object.h"
#include "enemy.h"
// #include "opponent.h"
#include "castle.h"
#include "tower.h"
#include "blankSquare.h"
using namespace std;


/*
Task nr 1 - 
1 - Implement a 20×20 grid with empty squares as the game board.
2 - Add a castle at the bottom of the square.
*/

class Grid {
public: 
    Object matrix[20][20]; 
    vector<Enemy> enemiesOnGrid;
    vector<Tower> towersOnGrid;
    
    Grid() {
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                // matrix[i][j] = new BlankSquare();
                BlankSquare empty;
                matrix[i][j] = empty;
            }
        }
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
            cout << endl;
        }
        cout << endl;
        cout << endl;
    }

    void placeCastle() {
        Castle castle;
        matrix[19][9] = castle;
    }

    void placeTower() {
        while (true) {
            int row;
            int column; 
            cout << "Choose the position of your defense tower" << endl;
            cout << "Row: ";
            cin >> row;
            if (row > 18 || row < 2){
                cout << "Incorrect placement! Make sure it's between 2nd and 18th row." << endl;
                continue;
            }
            cout << "\nColumn: ";
            cin >> column;
            if (column > 20 || column < 1) {
                cout << "Incorrect placement! Make sure the column number is within the grid range." << endl;
                continue;
            }
            // Just commented this out 

            Tower tower;
            tower.assignPosition(row-1, column-1);
            matrix[row-1][column-1] = tower;
            towersOnGrid.push_back(tower);
            break;
        }
    }

    void placeTower2ForTest(int row, int column) {
            Tower tower;
            tower.assignPosition(row-1, column-1);
            matrix[row-1][column-1] = tower;
            towersOnGrid.push_back(tower);
        }

    
    
    // Needs adjustments
    void placeE(int x, int y) {
        Enemy enemy;
        matrix[x][y] = enemy;
        enemy.assignPosition(x, y);
        enemiesOnGrid.push_back(enemy);
        // cout << "success?" << endl;
    }

    void towerGuard() {
        for (int i = 0; i < towersOnGrid.size(); i++) {
            for (int j = 0; j < enemiesOnGrid.size(); j++) {
                int tr = towersOnGrid[i].position[0]; // tower's row
                int tc = towersOnGrid[i].position[1]; // tower's column
                int er = enemiesOnGrid[j].position[0]; // enemy's row
                int ec = enemiesOnGrid[j].position[1]; // enemy's column
                if (abs(tr - er) <= 2 && abs(tc - ec) <= 2) {
                    towersOnGrid[i].attack(enemiesOnGrid[j]);
                    // cout << tr << tc << " " << er << ec << endl;
                } //else {cout << "No damage done\n";}
            }
        }
    }

    void updateEnemiesPosition() {
        int toRemove = -1;
        BlankSquare blank;
        for (int i = 0; i < enemiesOnGrid.size(); i++) {
            int row = enemiesOnGrid[i].position[0];
            int column = enemiesOnGrid[i].position[0];
            if (row == 20) {
                enemiesOnGrid[i].attackCastle();
                // remove from the vector
                toRemove = i;
            }
            // } else {
            //     matrix[row][column] = enemiesOnGrid[i];
            // }
            else if (matrix[row][column].view == "  ▢  ") {
                matrix[row][column] = enemiesOnGrid[i];
                matrix[row-1][column] = blank; 
            }
    
        }
        if (toRemove > -1) {
            enemiesOnGrid.erase(enemiesOnGrid.begin() + toRemove);
        }
    }



};

// for (int i = 0; i < cars.size(); i++) {
//   cout << cars[i] << "\n";
// }

    // void initialize() {
    //     for (int i = 0; i < 20; i++) {
    //         for (int j = 0; j < 20; j++) {
    //             matrix[i][j] = " ▢ ";
    //         }
    //     }
    //     matrix[19][9] = " 🏰 ";
    // }

    // void fillCell(int x, int y) {
    //     Enemy enemy;
    //     // if (matrix[x][y].view == " ▢ ") {
    //     //     matrix[x][y] = sth;
    //     //  } else {
    //     //     cout << "Wrong cell ";
    //     // }
    //     this->matrix[x][y] = enemy;
    // }

#endif