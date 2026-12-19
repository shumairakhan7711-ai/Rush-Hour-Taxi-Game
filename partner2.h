#ifndef PARTNER2_H
#define PARTNER2_H

#include "util.h"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;

int gameState = 0;
string playerName = "Player";
char taxiColor = 'Y';
int taxiRow = 19, taxiCol = 0;
int passengersDropped = 0;
int timeLeft = 180;
int timerTicks = 0;
bool scoreSaved = false;

const int MAX_SCORES = 5;
string* topNames = new string[MAX_SCORES];
int* topScores = new int[MAX_SCORES];

void loadHighScores() {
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

void saveHighScore(string name, int finalScore) {
    loadHighScores();
    if (finalScore > *(topScores + MAX_SCORES - 1)) {
        *(topNames + MAX_SCORES - 1) = name;
        *(topScores + MAX_SCORES - 1) = finalScore;
        for (int i = 0; i < MAX_SCORES - 1; i++) {
            for (int j = 0; j < MAX_SCORES - i - 1; j++) {
                if (*(topScores + j) < *(topScores + j + 1)) {
                    int tempScore = *(topScores + j);
                    *(topScores + j) = *(topScores + j + 1);
                    *(topScores + j + 1) = tempScore;
                    string tempName = *(topNames + j);
                    *(topNames + j) = *(topNames + j + 1);
                    *(topNames + j + 1) = tempName;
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

void updateGameTimer(int currentScore) {
    if (gameState != 1) return;
    timerTicks++;
    if (timerTicks >= 10) {
        timerTicks = 0;
        if (timeLeft > 0) timeLeft--;
        if (timeLeft == 0) {
            gameState = 2;
            if (!scoreSaved) {
                saveHighScore(playerName, currentScore);
                scoreSaved = true;
            }
        }
    }
}

void drawHUD(int currentScore) {
    int mins = timeLeft / 60;
    int secs = timeLeft % 60;
    string timeStr = "Time: " + Num2Str(mins) + ":" + (secs < 10 ? "0" : "") + Num2Str(secs);
    DrawString(20, 770, "Score: " + Num2Str(currentScore), colors[BLUE]);
    DrawString(320, 770, "Drops: " + Num2Str(passengersDropped), colors[DARK_GREEN]);
    DrawString(620, 770, timeStr, colors[RED]);
}

void drawEndScreen(int finalScore) {
    glClearColor(0.1, 0.1, 0.1, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    if (finalScore >= 100)
        DrawString(300, 680, "CONGRATULATIONS! YOU WIN!", colors[GREEN]);
    else
        DrawString(310, 680, "TIME UP! YOU LOSE!", colors[RED]);
    DrawString(330, 630, "Final Score: " + Num2Str(finalScore), colors[YELLOW]);
    DrawString(320, 550, "--- TOP 5 HIGH SCORES ---", colors[WHITE]);
    for (int i = 0; i < MAX_SCORES; i++) {
        string entry = Num2Str(i + 1) + ". " + *(topNames + i) + "  -  " + Num2Str(*(topScores + i));
        DrawString(320, 500 - (i * 40), entry, colors[CYAN]);
    }
    DrawString(280, 220, "Press ESC to Exit", colors[MISTY_ROSE]);
}

void cleanupPartner2Memory() {
    delete[] topNames;
    delete[] topScores;
}

#endif
