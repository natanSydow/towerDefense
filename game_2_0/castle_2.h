#ifndef CASTLE_H
#define CASTLE_H

#include "lib_std_facilities.h"
#include "object_2.h"

/*
Initalize a castle
*/

class Castle : public Object {
public:
    int health = 100;
    int position[2] = {19, 0};
    Castle() {
        view = "  🏰  ";
    }

    int displayHealth() {
        // cout << "Castle's health: " << health << endl;
        return health;
    }

    bool isCastle() override {
        return true;
    }
};
#endif