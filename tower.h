#ifndef TOWER_H
#define TOWER_H

#include "lib_std_facilities.h"
#include "object.h"
#include "enemy.h"
#include <type_traits>
// #include "grid.h"
using namespace std;

/*
Initalize towers and let the user choose their placement 
*/

class Tower : public Object {
public:
    int position[2];
    Tower() {
        view = "  ♜  ";
    }
    void assignPosition(int r, int c) {
        position[0] = r; 
        position[1] = c;
    }

    bool isTower() override {
        return true;
    }

    void attack(Enemy& enemy) {
        enemy.health -= 1;
        cout << "damage dealt!\n";
    }
};

// template <typename T>
// bool isTower(T& obj) {
//     if constexpr (requires { obj.isTower(); }) { // C++20 feature
//         return true;
//     } else {
//         return false;
//     }
// }

#endif


// void attack(Grid& grid) {
//     // give 1 damage
//     int row, column = position[0][0], position[0][1];

//     while (true) {
//         break;
//     }
//     }
// }