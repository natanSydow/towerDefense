#ifndef TOWER_H
#define TOWER_H

#include "lib_std_facilities.h"
#include "object.h"
#include "enemy.h"

class Tower : public Object {
public:
    int x, y; 
    int damage = 1;
    Tower(int row, int col) {
        view = "  ♜  ";
        x = row;
        y = col;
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
    }
};

#endif