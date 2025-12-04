#ifndef GAME_H
#define GAME_H

#include "lib_std_facilities.h"
#include "opponent.h"
#include "tower.h"
#include "grid.h"
#include "enemy.h"
#include "castle.h"
#include <thread> // for sleep func
#include <chrono> // for sleep func

class Game {
public:
    Grid& gameGrid;
    Opponent& CPU;
    vector<Enemy> enemiesOnGrid;
    vector<Tower> towersOnGrid;
    Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);
    int score = 0;
    
public:
    Game(Grid& g, Opponent& c) : gameGrid(g), CPU(c) {} // constructor 


    void initializeGame() {
        /*
        1. Display "The game begins!" 
        2. Call for placing the towers
        3. start the game?
        */
        cout << "The game begins!\n\n";

        int towerNum = 1;
        for (int i = 0; i < 5; i++) {
            string placeTower;
            cout << "Do you want to place a tower? \nEnter 'No' if not, enter anything else to place a tower: ";
            cin >> placeTower;
            if (placeTower == "no" || placeTower == "No" ) {
                break;
            }
            orderPlacingTowers(towerNum);
            towerNum++;
        }
    }

    
    bool run() {
        // run 5 waves and break if castle is destroyed 
        bool win = true;
        for (int waveNumber = 1; waveNumber < 6; waveNumber++){
            cout << "\nWave nr " << waveNumber << "\n\n";
            this_thread::sleep_for(chrono::seconds(3)); // 3 sec break between each wave
            wave(); 
            if (castle->health <= 0) {
                win = false;
                break;
            }
            if (score >= waveNumber * 80 && waveNumber < 5) {
                CPU.strongerEnemiesAllowed();
                cout << "Enemies are getting stronger!" << endl;
                }
        }
        return win;
    }

    void results() {
        cout << "GAME OVER" << endl;
        cout << "Player Score: " << score << endl;
        cout << "Enemies Destroyed: " << score/10 << endl;
        cout << "Castle Health: " << castle->displayHealth() << endl;
    }

    void gameStatus() {
            gameGrid.displayGrid();
            cout << "Castle's health: " << castle->displayHealth() << endl;
            cout << "Player Score: " << score << endl;
            cout << "Enemies Destroyed: " << score/10 << endl;
    }

    void wave() {
        /*
        1. place the enemy (10 in a single wave)
        2. Call for towers to attack 
        3. Call for checking if enemies are dead 
        3. Call for enemies to move
        4. Check the castle's health
        */
        int enemyCount = 0;
        bool playerWon;
        while (true){
            if (enemyCount < 10) {
                orderPlacingEnemy();
                enemyCount++;              
            }
            orderTowersToAttack();
            checkEnemyHealth();
            orderEnemiesToMove();
            if (castle->displayHealth() <= 0) { 
                // cout << "game over, you lost!" << endl;
                playerWon = false;
                break; 
            }

            if (enemiesOnGrid.size() <= 0 && enemyCount >= 10) { // to not break before all 10 enemies are put on the grid
                playerWon = true;
                break;
            }

            this_thread::sleep_for(chrono::seconds(3)); // for readability
            gameStatus();
    
        }
        if (playerWon) {
            cout << "You won this round!" << endl;
            }
        else {
            cout << "You lost the game!" << endl;
        }

        gameStatus();
    }

    void orderPlacingEnemy() {
        Enemy* newE = CPU.placeEnemy(gameGrid);
        enemiesOnGrid.push_back(*newE);
        // CPU.placeEnemy(gameGrid);
    }

    void orderPlacingTowers(int towerNum) {
        while (true) {
            int row;
            int column; 
            cout << "\nPosition of Tower nr " << towerNum << endl;
            cout << "Row: ";
            cin >> row;
            
            if (row > 20 || row < 3){
                cout << "Incorrect placement! Make sure it's between 3nd and 20th row." << endl;
                continue;
            }
            cout << "\nColumn: ";
            cin >> column;
            if (column > 20 || column < 1) {
                cout << "Incorrect placement! Make sure the column number is within the grid range." << endl;
                continue;
            }

            if (gameGrid.matrix[row-1][column-1]->isBlank() != true) {
                cout << "Incorrect placement! This square is occupied." << endl;
                continue;
            }

            Tower* newTower = new Tower(row-1, column-1);
            CPU.getTowersPlacement(column);
            gameGrid.matrix[row-1][column-1] = newTower;
            towersOnGrid.push_back(*newTower);
            towerNum ++;
            cout << endl;
            break;
        }
    }

    void orderEnemiesToMove() {
        // if any enemy reaches the last row, activate orderEnemiesToAttack();
        // temporary solution 
        bool lastRow = false; 
        for (int i = 0; i < enemiesOnGrid.size(); i++) {
            int oldCords[2];
            oldCords[0] = enemiesOnGrid[i].x;
            oldCords[1] = enemiesOnGrid[i].y;
            vector <int> newCords = enemiesOnGrid[i].move(gameGrid);
            if (newCords[0] != oldCords[0]) {
                gameGrid.swap(oldCords[0], oldCords[1], newCords[0], newCords[1]);
                if (newCords[0] >= 19) {
                    lastRow = true;
                }
            }
        }
        if (lastRow) {
            // cout << "enemy reached the last row, about to be removed" << endl;
            orderEnemiesToAttack();
        }
    }

    void orderEnemiesToAttack(){ // to improve i think
        for (int i = 0; i < enemiesOnGrid.size(); i++) {
            if (enemiesOnGrid[i].x >= 19) {
                enemiesOnGrid[i].attackCastle(static_cast<Castle*>(gameGrid.matrix[19][9]));
                removeEnemy(i);
            }
        }
    }

    void removeEnemy(int i) {
        int row = enemiesOnGrid[i].x;
        int col = enemiesOnGrid[i].y;
        enemiesOnGrid.erase(enemiesOnGrid.begin() + i); // remove from the vector of enemies 
        gameGrid.enemyRemoved(row, col); // remove enemy from the grid 
    }

    void orderTowersToAttack() {
        for (int i = 0; i < towersOnGrid.size(); i++) {
            for (int j = 0; j < enemiesOnGrid.size(); j++) {
                int tr = towersOnGrid[i].x; // tower's row
                int tc = towersOnGrid[i].y; // tower's column
                int er = enemiesOnGrid[j].x; // enemy's row
                int ec = enemiesOnGrid[j].y; // enemy's column
                if (abs(tr - er) <= 2 && abs(tc - ec) <= 2) {
                    towersOnGrid[i].attack(&enemiesOnGrid[j]);
                } 
            }
        }
    }

    void checkEnemyHealth() {
        for (int i = enemiesOnGrid.size() - 1; i >= 0; --i) { // iterate from the back
            if(enemiesOnGrid[i].isDead()) {
                removeEnemy(i);
                score += 10;
            }
        }
    }

    virtual ~Game() = default;

 
    /*
    Additional functions for the purpose of easier testing 
    */

    void initializeGameAuto() { 
        // for easier testing 
        cout << "The game begins!\n\n";
        orderPlacingATowerTest2(5, 4);
        orderPlacingATowerTest2(5, 10);
        orderPlacingATowerTest2(5, 16);
        orderPlacingATowerTest2(5, 19);
        orderPlacingATowerTest2(5, 16);
    }

    
    void orderPlacingATowerTest2(int r, int c) {
        // test for placing a single tower at once, manually
        Tower* newTower = new Tower(r-1, c-1);
        gameGrid.matrix[r-1][c-1] = newTower;
        towersOnGrid.push_back(*newTower); 
    }



};

#endif
