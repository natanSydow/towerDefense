#ifndef TOWER_H
#define TOWER_H

#include "lib_std_facilities.h"
#include "object_2.h"
#include "enemy_2.h"
// #include "Grid_2.h"

class Tower : public Object {
public:
    int position[2];
    int damage = 1;
    Tower(int r, int c) {
        view = "  ♜  ";
        position[0] = r;
        position[1] = c;
    }

    bool isTower() override {
        return true;
    }

    void attack(Enemy* enemy) {
        /*
        1. Takes an enemy as an argument
        2. Takes its hp directly 
        */
        enemy->health -= damage;
        // cout << "enemy attacekd!\n" << "enemy remaining health: " << enemy->health << endl; // for testing 
    }
};

#endif


    // void checkForEnemiesInFireRange(Grid& grid) {
    //     // if enemy is around activate attack
    //     for (int r = 0 ; r < 5; r++) {
    //         for (int c; c < 5; c++) {
    //             if (grid.matrix[r][c]->isEnemy()) {
    //                 attack(grid.matrix[r][c]);
    //             }
    //         }
    //     }
    // }