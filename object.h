#ifndef OBJECT_H
#define OBJECT_H

#include "lib_std_facilities.h"
using namespace std;

/*
Common mother class for all the game objects, 
so that they can be easily put together in the grid. 
*/
              
class Object {
public:
    string view = "view error?"; // if it's displayed something is not right
    virtual bool isTower() {
        return false;
    }
};


// override the << operator, so when printing an object its view is displayed
ostream& operator<<(ostream& out, const Object& ob) {
    out << ob.view;
    return out;
}

#endif