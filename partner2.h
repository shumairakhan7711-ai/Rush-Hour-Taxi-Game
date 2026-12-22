#ifndef PARTNER2_H
#define PARTNER2_H

#include "util.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstdlib>
using namespace std;

const int N = 20;
const int CS = 40;
const int OX = 20;
const int OY = 20;
const int NUM_ITEMS = 6;
const int MAX_CARS = 12;
const int GAME_TIME = 180;

struct Item {
    int type;
    int col, row;
    int state;
    int destC, destR;
};

struct Car {
    int col, row;
    int dc, dr;
};

bool wall[N][N];
bool tree[N][N];
Item items[NUM_ITEMS];
Car cars[MAX_CARS];

int activeCars = 5;
int carSpeedTick = 5;
int lastDropCount = 0;

int taxiC = 0, taxiR = 0;
int carrying = -1;
int score = 0;
int delivered = 0;
int timeLeft = GAME_TIME;
int tickCount = 0;
bool gameOver = false;
string message = "Find a person or package!";
string playerName = "Player";

const int MAX_SCORES = 5;
string* topNames = new string[MAX_SCORES];
int* topScores = new int[MAX_SCORES];
bool scoreSaved = false;

bool inBoard(int c, int r) {
    return c >= 0 && c < N && r >= 0 && r < N;
}

bool waitingItemAt(int c, int r) {
    for (int i = 0; i < NUM_ITEMS; i++)
        if (items[i].state == 0 && items[i].col == c && items[i].row == r)
            return true;
    return false;
}

int carAt(int c, int r, int ignore) {
    for (int i = 0; i < activeCars; i++)
        if (i != ignore && cars[i].col == c && cars[i].row == r)
            return i;
    return -1;
}

void loadLeaderboard() {
    for (int i = 0; i < MAX_SCORES; i++) {
        *(topNames + i) = "---";
        *(topScores + i) = 0;
    }
    ifstream inFile("highscores.txt");
    if (!inFile.is_open()) {
        ofstream outFile("highscores.txt");
        for (int i = 0; i < MAX_SCORES; i++)
            outFile << "--- 0" << endl;
        outFile.close();
        return;
    }
    for (int i = 0; i < MAX_SCORES; i++) {
        if (!(inFile >> *(topNames + i) >> *(topScores + i))) break;
    }
    inFile.close();
}

void saveLeaderboard(string name, int finalScore) {
    loadLeaderboard();
    if (finalScore > *(topScores + MAX_SCORES - 1)) {
        *(topNames + MAX_SCORES - 1) = name;
        *(topScores + MAX_SCORES - 1) = finalScore;
        for (int i = 0; i < MAX_SCORES - 1; i++) {
            for (int j = 0; j < MAX_SCORES - i - 1; j++) {
                if (*(topScores + j) < *(topScores + j + 1)) {
                    int ts = *(topScores + j);
                    *(topScores + j) = *(topScores + j + 1);
                    *(topScores + j + 1) = ts;
                    string tn = *(topNames + j);
                    *(topNames + j) = *(topNames + j + 1);
                    *(topNames + j + 1) = tn;
                }
            }
        }
        ofstream outFile("highscores.txt");
        if (outFile.is_open()) {
            for (int i = 0; i < MAX_SCORES; i++)
                outFile << *(topNames + i) << " " << *(topScores + i) << endl;
            outFile.close();
        }
    }
}

bool taxiCanEnter(int c, int r) {
    if (!inBoard(c, r)) return false;
    if (wall[r][c] || tree[r][c]) return false;
    if (waitingItemAt(c, r)) return false;
    if (carAt(c, r, -1) != -1) return false;
    return true;
}

void moveTaxi(int dc, int dr) {
    if (gameOver) return;
    int nc = taxiC + dc;
    int nr = taxiR + dr;

    if (taxiCanEnter(nc, nr)) {
        taxiC = nc;
        taxiR = nr;
        for (int i = 0; i < activeCars; i++) {
            if (abs(taxiC - cars[i].col) + abs(taxiR - cars[i].row) == 1) {
                score += 1;
                message = "Overtake! +1 point";
                break;
            }
        }
    } else {
        if (inBoard(nc, nr)) {
            score -= 2;
            message = "Crash! -2 points";
        }
    }
}

void chooseDestination(int i) {
    while (true) {
        int c = rand() % N;
        int r = rand() % N;
        if (wall[r][c] || tree[r][c]) continue;
        if (c == items[i].col && r == items[i].row) continue;
        if (waitingItemAt(c, r)) continue;
        items[i].destC = c;
        items[i].destR = r;
        return;
    }
}

void spacePressed() {
    if (gameOver) return;

    if (carrying == -1) {
        for (int i = 0; i < NUM_ITEMS; i++) {
            if (items[i].state != 0) continue;
            int d = abs(items[i].col - taxiC) + abs(items[i].row - taxiR);
            if (d == 1) {
                items[i].state = 1;
                carrying = i;
                chooseDestination(i);
                message = (items[i].type == 0) ? "Passenger picked up! Go to GREEN."
                                               : "Package picked up! Go to GREEN.";
                return;
            }
        }
        message = "Nobody next to the taxi.";
    } else {
        Item &it = items[carrying];
        if (taxiC == it.destC && taxiR == it.destR) {
            it.state = 2;
            int pts = (it.type == 0) ? 20 : 10;
            score += pts;
            delivered++;
            carrying = -1;
            message = "Delivered! +" + Num2Str(pts);

            if (delivered >= lastDropCount + 2) {
                lastDropCount += 2;
                if (activeCars < MAX_CARS) {
                    cars[activeCars].col = 1;
                    cars[activeCars].row = 1;
                    cars[activeCars].dc = 1;
                    cars[activeCars].dr = 0;
                    activeCars++;
                }
                if (carSpeedTick > 2) carSpeedTick--;
            }

            if (delivered == NUM_ITEMS) {
                gameOver = true;
                message = (score >= 100) ? "You Win! Score >= 100" : "Delivered all, but Score < 100!";
                if (!scoreSaved) {
                    saveLeaderboard(playerName, score);
                    scoreSaved = true;
                }
            }
        } else {
            message = "Drop only at the GREEN cell!";
        }
    }
}

void moveCars() {
    for (int i = 0; i < activeCars; i++) {
        int nc = cars[i].col + cars[i].dc;
        int nr = cars[i].row + cars[i].dr;

        bool blocked = !inBoard(nc, nr) || wall[nr][nc] || tree[nr][nc] ||
                       waitingItemAt(nc, nr) || carAt(nc, nr, i) != -1;

        if (!blocked && nc == taxiC && nr == taxiR) {
            if (!gameOver) {
                score -= 5;
                message = "A car hit you! -5 points";
            }
            blocked = true;
        }

        if (blocked) {
            cars[i].dc = -cars[i].dc;
            cars[i].dr = -cars[i].dr;
        } else {
            cars[i].col = nc;
            cars[i].row = nr;
        }
    }
}

void updateTimerLogic() {
    if (!gameOver) {
        tickCount++;
        if (tickCount % carSpeedTick == 0) {
            moveCars();
        }
        if (tickCount % 10 == 0) {
            timeLeft--;
            if (timeLeft <= 0) {
                timeLeft = 0;
                gameOver = true;
                message = (score >= 100) ? "Time Up! YOU WIN!" : "Time Up! YOU LOSE!";
                if (!scoreSaved) {
                    saveLeaderboard(playerName, score);
                    scoreSaved = true;
                }
            }
        }
    }
}

#endif
