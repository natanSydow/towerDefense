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
        // 3 tries to placee the enemy in a good column
        int enemyColumn;
        for (int i = 0; i < 20; i++) {
            random_device rd; // obtain a random number from hardware
            mt19937 gen(rd()); // seed the generator
            uniform_int_distribution<> distr(0, 19); // define the range
            enemyColumn = distr(gen);
            bool failed = false;
            for (int towerColumn : towersColumns) {
                // cout << "Rows comparison :\nEnemy: " << enemyColumn << "\nTower: " << towerColumn << endl;
                if (abs(enemyColumn - towerColumn) < 3) {
                    failed = true;
                    break;
                }
            }
            if (failed == false) {
                break;
            }
        }

        random_device rd; // obtain a random number from hardware
        mt19937 gen(rd()); // seed the generator
        uniform_int_distribution<> distr(25, 63); // define the range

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

    // // not used yet
    // void placeEnemyTest2(Grid& grid) {
    //     this_thread::sleep_for(chrono::seconds(1)); // for better randomness?
    //     srand(time(0)); // seed for non constant random value
    //     int column = rand() % 20;
    //     // Enemy newEnemy = Enemy(0, column-1);
    //     grid.matrix[0][column-1] = new Enemy(0, column-1);
    // }
    //     Enemy* placeEnemyBeta(Grid& grid) {
    //     // this_thread::sleep_for(chrono::seconds(1)); // for better randomness?
    //     srand(time(0)); // seed for non constant random value
    //     int column = rand() % 20;
    //     Enemy* e = new Enemy(0, column-1);
    //     grid.matrix[0][column-1] = e;
    //     return e;
    // }
    // // placing an enemy on manually inidicated column

    // Enemy* placeEnemyTest(Grid& grid, int column) {
    //     Enemy* e = new Enemy(0, column-1);
    //     grid.matrix[0][column-1] = e;
    //     return e;
    // }
