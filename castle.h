#ifndef CASTLE_H
#define CASTLE_H

#include "lib_std_facilities.h"
#include "object.h"
using namespace std;

/*
Initalize a castle
*/

class Castle : public Object {
public:
    int health = 100;
    int initialPosition[19][0];
    // Castle() {view = " 🏰 "; }
    Castle() {
        view = "  🏰  ";
    }
};
#endif