#ifndef ENEMY_H
#define ENEMY_H

#include "lib_std_facilities.h"
#include "object.h"
#include "grid.h"
#include "castle.h"

#pragma once
class Grid;

class Enemy : public Object {
public:
    int health = 3;
    int x, y; 
    int damage = 10;
    int speed = 1;
    Enemy(int row, int column, int hp=3) {
        view = " 👾 ";
        x = row;
        y = column;
        health = hp;
    }

    bool isEnemy() override {
        return true;
    }

    void attackCastle(Castle* castle) {
        castle->health -= damage;
    }

    bool isDead() {
        return health < 1; // 
    } 
    
    vector<int> move(Grid& grid) {

        /*
        1. check if the next square is available
        2. move forward if yes, move diagnoally if not
        3. check if you're on the last row
        4. attack castle if yes, continue if not
        */

        if (grid.matrix[x+1][y]->isBlank()) { // forward move 
            x += speed; // increment by speed value, to implement 
        } else if (grid.matrix[x+1][y+1]->isBlank() && y < 19) { // left diagonal move
            y++;
            x += speed;
        } else if (grid.matrix[x+1][y-1]->isBlank() && y > 1) { // right diagonal move
            y--;
            x += speed;
        } else {cout << "enemy stuck" << endl;} // no moves available, enemy stuck
        vector <int> newCords = {x, y};

        return newCords;
    }
};

#endif