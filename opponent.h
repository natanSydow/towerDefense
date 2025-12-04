#ifndef OPPONENT_H
#define OPPONENT_H

#include "lib_std_facilities.h"
#include "grid.h"
#include "enemy.h"
#include <cstdlib>
#include <thread> // for sleep func
#include <chrono> // that too
#include <random> // for random num


class Opponent {
public:
    vector <int> towersColumns;
    int enemyHealthUpgrade = 0;

    // the opponent gets to know about the placement of the towers right away
    void getTowersPlacement(int column) {
        towersColumns.push_back(column);
    }

    Enemy* placeEnemy(Grid& grid) { // strategically
        // 3 tries to place the enemy in a good column
        int enemyColumn;
        for (int i = 0; i < 20; i++) {
            random_device rd; // obtain a random number from hardware
            mt19937 gen(rd()); // seed the generator
            uniform_int_distribution<> distr(0, 19); // define the range
            enemyColumn = distr(gen);
            bool failed = false;
            for (int towerColumn : towersColumns) {
                if (abs(enemyColumn - towerColumn) < 3) {
                    failed = true;
                    break;
                }
            }
            if (failed == false) {
                break;
            }
        }

        Enemy* e = new Enemy(0, enemyColumn-1);
        grid.matrix[0][enemyColumn-1] = e;
        return e;
    }

    void strongerEnemiesAllowed() {
        enemyHealthUpgrade++;
    }

    virtual ~Opponent() = default;
};

#endif


