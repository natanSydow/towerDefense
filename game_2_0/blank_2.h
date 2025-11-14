#ifndef BLANK_H
#define BLANK_H

#include "lib_std_facilities.h"
#include "object_2.h"

/*
Blank square on the grid
*/

class Blank : public Object {
public:
    Blank() {
        view = "  ▢  ";
    }

    bool isBlank() override {
        return true;
    }
};

#endif