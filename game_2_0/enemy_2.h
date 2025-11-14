#ifndef ENEMY_H
#define ENEMY_H

#include "lib_std_facilities.h"
#include "object_2.h"
#include "grid_2.h"
#include "castle_2.h"

#pragma once
class Grid;

class Enemy : public Object {
public:
    int health = 3;
    int position[2];
    int damage = 10;
    int speed = 1;
    Enemy(int row, int column, int health=3) {
        view = " 👾 ";
        position[0] = row;
        position[1] = column;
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
    


    vector<int> move2(Grid& grid) {

        /*
        1. check if the next square is available
        2. move forward if yes, move diagnoally if not
        3. check if you're on the last row
        4. activate attack castle if yes, continue if not
        */

        if (grid.matrix[position[0]+1][position[1]]->isBlank()) { // forward move 
            position[0]++; // increment by speed value, to implement 
        } else if (grid.matrix[position[0]+1][position[1]+1]->isBlank() && position[1] < 19) { // left diagonal move
            position[1]++;
            position[0]++;
        } else if (grid.matrix[position[0]+1][position[1]-1]->isBlank() && position[1] > 1) { // right diagonal move
            position[1]--;
            position[0]++;
        } else {cout << "enemy stuck" << endl;} // no moves available, enemy stuck
        vector <int> newCords = {position[0], position[1]};

        return newCords;
    }
    
    // probably not needed
    void attacked(){
        /*
        1. receive 1 damage if the func is triggered
        2. check if hp level reached 0
        3. dissapear of the grid and/or get replaced by a blank square if hp == 0
        */
    }

};

#endif

    // bool move(Grid& grid) {

    //     /*
    //     1. check if the next square is available
    //     2. move forward if yes, move diagnoally if no
    //     3. check if you're on the last row
    //     4. activate attack castle if yes, continue if not
    //     */

    //     // 1
    //     cout << "(" << position[0] << ", " << position[1] << ")\n";
    //     if (grid.matrix[position[0]+1][position[1]]->isBlank()) {
    //         cout << "is blank" << endl;
    //         position[0]++;
    //         return true;
    //     } else if (grid.matrix[position[0]+1][position[1]+1]->isBlank() && position[1] < 19) {
    //         cout << "diagonal right is blank  " << position[1] << endl;
    //         position[1]++;
    //         position[0]++;
    //         return true;
    //     } else if (grid.matrix[position[0]+1][position[1]-1]->isBlank() && position[1] > 0) {
    //         cout << "diagonal left is blank" << endl;
    //         position[1]--;
    //         position[0]++;
    //         return true;
    //     } else {cout << "enemy stuck" << endl;}
    //     return false;

    // }
