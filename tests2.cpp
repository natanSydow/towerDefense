#include <iostream>
#include <string>
#include <cstring>
#include <utility>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include "object.h"
#include "castle.h"
using namespace std;

// ex. 3
class Date {
private:
    int day;
    int month;
    int year;
public:
    Date(int d, int m, int y) {
        day = d;
        month = m;
        year = y;
    }

    void showDate() {
        cout << day << '/' << month << '/' << year << endl;
    }
    
    void copyFrom(Date other) {
        this->day = other.day;
        this->month = other.month;
        this->year = other.year;
    }
};

// ex. 4
class Person {
protected:
    string name;
    Date birthday;
public:
    Person(string n, Date b) : name(n), birthday(b) {}

    void ShowPerson() {
        cout << "Name: " << name << "\nBirthday: ";
        birthday.showDate();
    }
};

// ex. 5
class Customer : public Person {
private:
    int customerID;
public:
    Customer(string n, Date b, int c) : Person(n, b), customerID(c) {}
    Customer(Person p, int c) : Person(p), customerID(c) {}

    void showCustomer() {
        ShowPerson();
        cout << "Customer ID: " << customerID << endl;
    }

};
    // new line
    // cout << "\n";




// class Grid {
// public: 
//     Person matrix[0][2];

//     void initialize() {
//             Date someDate = {12, 9, 2025};
//             Date emptyDate = {0, 0, 0}; 
//             Person someone = {"Mark", someDate}; 
//             Customer lee = {"Lee", someDate, 234532};
//             Customer tee = {someone, 234532};
//             matrix[0][0] = someone;
//             matrix[0][1] = lee;
//             matrix[0][2] = tee;
//     }

    // void initialize() {
    //     for (int i = 0; i < 20; i++) {
    //         for (int j = 0; j < 20; j++) {
    //             matrix[i][j] = " ▢ ";
    //         }
    //     }
    //     matrix[19][9] = " 🏰 ";
    // }

    // void displayCell(int x, int y) {
    //     cout << matrix[x][y];
    // } 
    // void displayGrid() {
    //     for (int i = 0; i < 20; i++) {
    //         for (int j = 0; j < 20; j++) {
    //             cout << matrix[i][j];
    //         }
    //         cout << endl;
    //     }
    // }
    
    // void fillCell(int x, int y, string sth) {
    //     if (matrix[x][y] == " ▢ ") {
    //         matrix[x][y] = sth;
    //      } else {
    //         cout << "Wrong cell ";
    //     }
    // }
// };

int main() {
    // Output:
    cout << "\nOutput:\n\n";

    Castle testCastle;

    Object testList[0][1];
    testList[0][1] = testCastle;



    // new line 
    cout << "\n";
    return 0;
}