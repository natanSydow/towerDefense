#ifndef GAME_H
#define GAME_H

#include "lib_std_facilities.h"
#include "opponent_2.h"
#include "tower_2.h"
#include "grid_2.h"
#include "enemy_2.h"
#include "position.h"
#include "castle_2.h"
#include <thread> // for sleep func
#include <chrono> // that too

class Game {
public:
    Grid& gameGrid;
    Opponent& CPU;
    vector<Enemy> enemiesOnGrid;
    // vector<Position> towersOnGridPositions;
    vector<Tower> towersOnGrid;
    Castle* castle = dynamic_cast<Castle*>(gameGrid.matrix[19][9]);
    int score = 0;

    Game(Grid& g, Opponent& c) : gameGrid(g), CPU(c) {} // constructor 

    void initializeGameTest() {
        /*
        1. Display "Game has started!" or something
        3. Call for placing the towers
        4. start the game?
        */
        for (int i = 0; i < 5; i++) {
            orderPlacingATowerTest2(i+2, i+3);
       }
    }

    void initializeGameAuto() {
        cout << "The game begins!\n\n";
        orderPlacingATowerTest2(5, 4);
        orderPlacingATowerTest2(5, 10);
        orderPlacingATowerTest2(5, 16);
        // orderPlacingATowerTest2(5, 19);
        // orderPlacingATowerTest2(5, 16);
    }

    void initializeGame() {
        /*
        1. Display "Game has started!" or something
        3. Call for placing the towers
        4. start the game?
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
            this_thread::sleep_for(chrono::seconds(3));
            wave(); 
            if (castle->health <= 0) {
                win = false;
                break;
            }
            if (score >= waveNumber * 80) {
                CPU.strongerEnemiesAllowed();
                cout << "Enemies getting stronger!" << endl;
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
            if (castle->displayHealth() <= 0) { // need to end the game completely, not just the current wave
                cout << "game over, you lost!" << endl;
                playerWon = false;
                break; 
            }

            if (enemiesOnGrid.size() <= 0 && enemyCount >= 10) { // to not break before all enemies are put on the grid
                playerWon = true;
                break;
            }

            this_thread::sleep_for(chrono::seconds(1));

            gameStatus();
            // gameGrid.displayGrid();
            // cout << "Castle's health: " << castle->displayHealth() << endl;
            // cout << "Player Score: " << score << endl;
            // cout << "Enemies Destroyed: " << score/10 << endl;
    
        }
        if (playerWon) {
            cout << "You won this round!" << endl;
            }
        else {
            cout << "You lost the game!" << endl;
        }

        // gameGrid.displayGrid();
        // cout << "Castle's health: " << castle->displayHealth() << endl;
        gameStatus();
    }

    void orderPlacingEnemy() {
        Enemy* newE = CPU.placeEnemy(gameGrid);
        enemiesOnGrid.push_back(*newE);
        // CPU.placeEnemy(gameGrid);
    }
    void orderPlacingEnemyTest(int column) {
        Enemy* newE = CPU.placeEnemyTest(gameGrid, column);
        enemiesOnGrid.push_back(*newE);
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

    void orderPlacingATowerTest2(int r, int c) {
        // test for placing a single tower at once, manually
        Tower* newTower = new Tower(r-1, c-1);
        gameGrid.matrix[r-1][c-1] = newTower;
        towersOnGrid.push_back(*newTower); 
    }

    void orderEnemiesToMove() {
        // if any enemy reaches the last row, activate orderEnemiesToAttack();
        // temporary solution 
        bool lastRow = false; 
        for (int i = 0; i < enemiesOnGrid.size(); i++) {
            int oldCords[2];
            oldCords[0] = enemiesOnGrid[i].position[0];
            oldCords[1] = enemiesOnGrid[i].position[1];
            vector <int> newCords = enemiesOnGrid[i].move2(gameGrid);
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

    void orderEnemiesToAttack(){
        for (int i = 0; i < enemiesOnGrid.size(); i++) {
            if (enemiesOnGrid[i].position[0] >= 19) {
                enemiesOnGrid[i].attackCastle(static_cast<Castle*>(gameGrid.matrix[19][9]));
                removeEnemy(i);
            }
        }
    }

    void removeEnemy(int i) {
        int row = enemiesOnGrid[i].position[0];
        int col = enemiesOnGrid[i].position[1];
        enemiesOnGrid.erase(enemiesOnGrid.begin() + i); // remove from the vector of enemies 
        gameGrid.enemyRemoved(row, col); // remove enemy from the grid 
    }

    void orderTowersToAttack() {
        for (int i = 0; i < towersOnGrid.size(); i++) {
            for (int j = 0; j < enemiesOnGrid.size(); j++) {
                int tr = towersOnGrid[i].position[0]; // tower's row
                int tc = towersOnGrid[i].position[1]; // tower's column
                int er = enemiesOnGrid[j].position[0]; // enemy's row
                int ec = enemiesOnGrid[j].position[1]; // enemy's column
                if (abs(tr - er) <= 2 && abs(tc - ec) <= 2) {
                    towersOnGrid[i].attack(&enemiesOnGrid[j]);
                } 
            }
        }
    }

    void checkEnemyHealth() {
        for (int i = enemiesOnGrid.size() - 1; i >= 0; --i) { // iterate from the back
            if(enemiesOnGrid[i].isDead()) {
                // cout << "enemy defeated!" << endl;
                removeEnemy(i);
                score += 10;
            }
        }
    }
    


};
#endif