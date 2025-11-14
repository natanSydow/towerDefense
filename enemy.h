#ifndef ENEMY_H
#define ENEMY_H

#include "lib_std_facilities.h"
#include "object.h"
// #include "grid.h"
using namespace std;

/*
Initalize an enemy
*/

class Enemy : public Object {
public:
    int health = 8;
    int position[2];
    int attack = 10;
    Enemy() {
        view = " 👾 ";
    }

    void assignPosition(int r, int c) {
        position[0] = r; 
        position[1] = c;
    }
    void attackCastle() {
        cout << "boom!\n";
    }
    

    // void move(Grid& grid) {
    //     // if grid.ma
    // }

    void attacked(){
        // receive 1 damage
    }

};

#endif