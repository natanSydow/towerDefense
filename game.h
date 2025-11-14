#ifndef GAME_H
#define GAME_H

#include "lib_std_facilities.h"
#include "object.h"
#include "enemy.h"
#include "opponent.h"
#include "castle.h"
#include "tower.h"
#include "blankSquare.h"

/*
Module performing some actions within the game.\
*/

class Game {
public:
    Grid& gameGrid;
    Game(Grid& g) : gameGrid(g) {} // assign the value of the grid to the gamegrid variable

    void pushEnemy2() {
        cout << "vector size -> " <<  gameGrid.enemiesOnGrid.size() << "<-" << endl;
        for (int i = 0; i < gameGrid.enemiesOnGrid.size(); i++) {
            gameGrid.enemiesOnGrid[i].position[0] += 1;
            if (gameGrid.enemiesOnGrid[i].position[0] == 20) {
                gameGrid.enemiesOnGrid[i].attackCastle();
            }
        }
        gameGrid.updateEnemiesPosition();
    }

    void pushEnemy() {
        for (int  x = 0; x > 15; x++) {
            for (int y = 0; y > 15; y++) {
                if (gameGrid.matrix[x][y].isTower()) {
                    cout << "\nFound tower at: " << x << " | " << y << endl;
                }
            }
        }
        for (int i = 0; i < gameGrid.enemiesOnGrid.size(); i++) {
            bool towerInFront = false;
            int cRow = gameGrid.enemiesOnGrid[i].position[0];
            int cCol = gameGrid.enemiesOnGrid[i].position[1];
            if (gameGrid.matrix[cRow][cCol].isTower()) {
                cout << "\nentered loop\n";
                towerInFront = true;
                gameGrid.enemiesOnGrid[i].position[1] += 1;
            }
            gameGrid.enemiesOnGrid[i].position[0] += 1;
            if (gameGrid.enemiesOnGrid[i].position[0] == 20) {
                gameGrid.enemiesOnGrid[i].attackCastle();
            }
            if (towerInFront) {
                cout << cRow << " | " << cCol << endl;
                cout << gameGrid.enemiesOnGrid[i].position[0] << " | " << gameGrid.enemiesOnGrid[i].position[1] << endl;
            }
        }
        gameGrid.updateEnemiesPosition();
    }

    void putTowers() {
        for (int i = 0; i < 3; i++) {
        gameGrid.placeTower();
        }
    }

    void wave() {
        Opponent opp;
        opp.placeEnemy(gameGrid);
    }

    void enemyGone() {
        BlankSquare blank;
        for (int i = 0; i < gameGrid.enemiesOnGrid.size(); i++) {
            int row = gameGrid.enemiesOnGrid[i].position[0];
            int column = gameGrid.enemiesOnGrid[i].position[1];
            if (gameGrid.enemiesOnGrid[i].health <= 0) {
                gameGrid.matrix[row][column] = blank;
                gameGrid.enemiesOnGrid.erase(gameGrid.enemiesOnGrid.begin() + i);
            }
        }
    }

};


#endif


