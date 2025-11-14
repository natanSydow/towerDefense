#ifndef BLANK_SQUARE_H
#define BLANK_SQUARE_H

#include "lib_std_facilities.h"
#include "object.h"
using namespace std;

/*
Initalize a castle
*/

class BlankSquare : public Object {
public:
    BlankSquare() {
        view = "  ▢  ";
    }
};
#endif