#ifndef OPPONENT_H
#define OPPONENT_H

#include "lib_std_facilities.h"
#include "grid.h"
#include "enemy.h"
#include <cstdlib>
#include <thread> // for sleep func
#include <chrono> // that too
using namespace std;

/*
Initialize the virtual opponent and its turns 

1. places an enemy on the last row (in a column without a tower preferably
*/

class Opponent {
public:
    // Just commented this out 

    void placeEnemy(Grid& grid) {
        this_thread::sleep_for(chrono::seconds(1)); // for better randomness?
        srand(time(0)); // seed for non constant random value
        int column = rand() % 20; // random column number between 1-20
        // cout << column << " <- column number\n";
        // Enemy enemy;
        grid.placeE(0, column);
    }
};

#endif