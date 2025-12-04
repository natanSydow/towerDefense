#ifndef CASTLE_H
#define CASTLE_H

#include "lib_std_facilities.h"
#include "object.h"

/*
Initalize a castle
*/

class Castle : public Object {
public:
    int health = 100;
    int x = 19; 
    int y = 0; 
    Castle() {
        view = "  🏰  ";
    }

    int displayHealth() {
        return health;
    }

    bool isCastle() override {
        return true;
    }
};

#endif