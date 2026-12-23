// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
//
//  CONTROLS
//    Arrow keys : move the taxi
//    SPACE      : pick up a passenger/package (when next to one)
//                 or drop it (when on the green destination cell)
//    R          : restart        ESC : quit
// ============================================================

#include <iostream>  // for cout / cin
#include <fstream>   // for file handling (leaderboard)
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.
#include <cstdlib>   // for rand / srand
#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)

using namespace std;

// ============================================================
//  CONSTANTS (Partner 1)
// ============================================================
const int N         = 20;   // board is N x N cells
const int CS        = 40;   // size of one cell in pixels
const int OX        = 20;   // board left edge (pixels)
const int OY        = 20;   // board bottom edge (pixels)
const int NUM_ITEMS = 6;    // 3 passengers + 3 packages
const int NUM_CARS  = 8;    // 5 initial cars + 3 extra cars
const int GAME_TIME = 180;  // 3-minute timer (seconds)

// ---- my own colors (r, g, b) so nothing depends on util.h names ----
float cWhite[3]   = {1.0f, 1.0f, 1.0f};
float cBlack[3]   = {0.0f, 0.0f, 0.0f};
float cGrid[3]    = {0.75f, 0.75f, 0.75f};
float cYellow[3]  = {1.0f, 0.85f, 0.0f};
float cGreen[3]   = {0.1f, 0.8f, 0.2f};
float cDkGreen[3] = {0.0f, 0.5f, 0.1f};
float cBrown[3]   = {0.45f, 0.25f, 0.05f};
float cTan[3]     = {0.85f, 0.65f, 0.35f};
float cRed[3]     = {0.9f, 0.1f, 0.1f};
float cSky[3]     = {0.6f, 0.85f, 1.0f};
float cText[3]    = {0.0f, 0.0f, 0.0f};
float cPanel[3]   = {0.92f, 0.92f, 0.92f};

float carColors[NUM_CARS][3] = {
    {0.4f, 0.7f, 0.2f},   // green
    {0.4f, 0.7f, 0.2f},   // green
    {0.2f, 0.4f, 0.9f},   // blue
    {0.5f, 0.85f, 0.8f},  // teal
    {0.2f, 0.4f, 0.9f},   // blue
    {0.9f, 0.4f, 0.2f},   // orange
    {0.7f, 0.2f, 0.8f},   // purple
    {0.9f, 0.2f, 0.5f}    // pink
};

// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================
bool wall[N][N];     // black obstacle blocks   (row 0 = TOP row)
bool tree[N][N];     // trees (also obstacles)

struct Item {
    int type;        // 0 = passenger, 1 = package
    int col, row;    // pickup location
    int state;       // 0 = waiting, 1 = carried, 2 = delivered
    int destC, destR;
};
Item items[NUM_ITEMS];

struct Car {
    int col, row;
    int dc, dr;      // direction of travel
};
Car cars[NUM_CARS];

// Position of the player's car (taxi cell)
int taxiC = 0, taxiR = 0;   // taxi cell
int carrying = -1;          // index of item being carried (-1 = none)

// The player's score (increases as the game progresses).
int score = 0;
int delivered = 0;
int timeLeft = GAME_TIME;
int tickCount = 0;
bool gameOver = false;
string message = "Find a person or package!";

// Partner B variables (difficulty scaling & leaderboard)
int activeCars = 5;
int carSpeedTicks = 5;
bool playerWon = false;
int highScores[5] = {0, 0, 0, 0, 0};
bool scoreSaved = false;

// ============================================================
//  PARTNER B: LEADERBOARD FILE HANDLING
// ============================================================
void loadLeaderboard() {
    for (int i = 0; i < 5; i++) highScores[i] = 0;
    ifstream fin("leaderboard.txt");
    if (fin.is_open()) {
        for (int i = 0; i < 5 && fin >> highScores[i]; i++);
        fin.close();
    }
}

void saveToLeaderboard(int finalScore) {
    if (scoreSaved) return;
    scoreSaved = true;

    loadLeaderboard();
    int temp[6];
    for (int i = 0; i < 5; i++) temp[i] = highScores[i];
    temp[5] = finalScore;

    for (int i = 0; i < 6; i++) {
        for (int j = i + 1; j < 6; j++) {
            if (temp[j] > temp[i]) {
                int swapVal = temp[i];
                temp[i] = temp[j];
                temp[j] = swapVal;
            }
        }
    }

    ofstream fout("leaderboard.txt");
    for (int i = 0; i < 5; i++) {
        highScores[i] = temp[i];
        if (fout.is_open()) fout << highScores[i] << endl;
    }
    if (fout.is_open()) fout.close();
}

// ============================================================
//  HELPERS (Partner 1)
// ============================================================
int cellX(int c) { return OX + c * CS; }
int cellY(int r) { return OY + (N - 1 - r) * CS; }   // row 0 is at the top

void block(int r1, int r2, int c1, int c2) {
    for (int r = r1; r <= r2; r++)
        for (int c = c1; c <= c2; c++)
            wall[r][c] = true;
}

bool inBoard(int c, int r) { return c >= 0 && c < N && r >= 0 && r  2) {
        carSpeedTicks--;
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
if (delivered % 2 == 0 && delivered < NUM_ITEMS) {
increaseCarsAndSpeed();
message = "Delivered! Cars & speed UP!";
}
if (delivered == NUM_ITEMS) {
gameOver = true;
playerWon = true;
message = "All delivered! You win!";
saveToLeaderboard(score);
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
if (score <= -20) {
gameOver = true;
playerWon = false;
message = "Too many crashes! You lose!";
saveToLeaderboard(score);
}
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
// ============================================================
//  drawCar
//
//  Draws the player's car.
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCell(int c, int r, float *color) {
DrawSquare(cellX(c), cellY(r), CS, color);
}
void drawCar() {
int x = cellX(taxiC), y = cellY(taxiR);
DrawRoundRect(x + 5, y + 4, 30, 32, cYellow, 6);
DrawRoundRect(x + 10, y + 20, 20, 10, cSky, 3);     // windshield
DrawSquare(x + 8, y + 6, 6, cBlack);                // wheels
DrawSquare(x + 26, y + 6, 6, cBlack);
}
void drawOtherCar(int i) {
int x = cellX(cars[i].col), y = cellY(cars[i].row);
DrawRoundRect(x + 6, y + 6, 28, 28, carColors[i], 6);
DrawRoundRect(x + 11, y + 14, 18, 10, cSky, 3);
}
void drawTree(int c, int r) {
int x = cellX(c), y = cellY(r);
DrawSquare(x + 17, y + 3, 6, cBrown);
DrawCircle(x + 20, y + 24, 12, cDkGreen);
DrawCircle(x + 20, y + 26, 9, cGreen);
}
void drawPerson(int c, int r) {
int x = cellX(c), y = cellY(r);
DrawCircle(x + 20, y + 32, 5, cBlack);                  // head
DrawLine(x + 20, y + 27, x + 20, y + 14, 2, cBlack);    // body
DrawLine(x + 12, y + 22, x + 28, y + 22, 2, cBlack);    // arms
DrawLine(x + 20, y + 14, x + 13, y + 5, 2, cBlack);     // legs
DrawLine(x + 20, y + 14, x + 27, y + 5, 2, cBlack);
}
void drawPackage(int c, int r) {
int x = cellX(c), y = cellY(r);
DrawSquare(x + 7, y + 7, 26, cTan);
DrawLine(x + 7, y + 20, x + 33, y + 20, 2, cBrown);
DrawLine(x + 20, y + 7, x + 20, y + 33, 2, cBrown);
}
void drawBoard() {
// white background + grid
DrawSquare(OX, OY, N * CS, cWhite);
for (int i = 0; i <= N; i++) {
DrawLine(OX + i * CS, OY, OX + i * CS, OY + N * CS, 1, cGrid);
DrawLine(OX, OY + i * CS, OX + N * CS, OY + i * CS, 1, cGrid);
}
// obstacles and trees
for (int r = 0; r < N; r++)
for (int c = 0; c < N; c++) {
if (wall[r][c]) drawCell(c, r, cBlack);
if (tree[r][c]) drawTree(c, r);
}
// destination of carried item (green highlight)
if (carrying != -1) {
drawCell(items[carrying].destC, items[carrying].destR, cGreen);
DrawString(cellX(items[carrying].destC) + 6, cellY(items[carrying].destR) + 14,
"DROP", cWhite);
}
// waiting items
for (int i = 0; i < NUM_ITEMS; i++) {
if (items[i].state != 0) continue;
if (items[i].type == 0) drawPerson(items[i].col, items[i].row);
else                    drawPackage(items[i].col, items[i].row);
}
// other cars
for (int i = 0; i < activeCars; i++) drawOtherCar(i);
// player taxi
drawCar();
}
void drawPanel() {
int px = OX + N * CS + 20;       // right-hand panel
DrawRoundRect(px - 10, OY, 190, N * CS, cPanel, 10);
DrawString(px, 780, "RUSH HOUR", cText);
DrawString(px, 740, "Score: " + Num2Str(score), cText);
DrawString(px, 710, "Time : " + Num2Str(timeLeft), cText);
DrawString(px, 680, "Done : " + Num2Str(delivered) + "/" + Num2Str(NUM_ITEMS), cText);
string c = "Carrying: none";
if (carrying != -1)
c = (items[carrying].type == 0) ? "Carrying: person" : "Carrying: package";
DrawString(px, 640, c, cText);
DrawString(px, 590, "Arrows : move", cText);
DrawString(px, 570, "Space  : pick/drop", cText);
DrawString(px, 550, "R      : restart", cText);
DrawString(px, 530, "Esc    : quit", cText);
DrawString(px, 480, "Passenger = 20 pts", cText);
DrawString(px, 460, "Package   = 10 pts", cText);
DrawString(px, 440, "Crash     = -2/-5", cText);
}
// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {
// --- Set background color (Red, Green, Blue, Alpha) ---
// All values are between 0.0 (dark) and 1.0 (bright).
glClearColor(0.85, 0.85, 0.85, 1.0);
glClear(GL_COLOR_BUFFER_BIT);   // apply the background color
// --- Draw game objects ---
drawBoard();
drawPanel();
// status message under the panel
DrawString(OX + N * CS + 10, 380, message, cRed);
if (gameOver) {
DrawRoundRect(250, 260, 340, 260, cBlack, 10);
string statusTitle = playerWon ? "YOU WIN!" : "GAME OVER (YOU LOSE)";
DrawString(300, 485, statusTitle, playerWon ? cGreen : cRed);
DrawString(300, 455, "Final Score: " + Num2Str(score), cWhite);
DrawString(300, 420, "--- LEADERBOARD ---", cYellow);
for (int i = 0; i < 5; i++) {
DrawString(330, 395 - (i * 22),
Num2Str(i + 1) + ". " + Num2Str(highScores[i]) + " pts", cWhite);
}
DrawString(310, 275, "Press R to restart", cSky);
}
// Show everything on screen (do not remove this line)
glutSwapBuffers();
}
// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {
if (key == GLUT_KEY_LEFT) {
moveTaxi(-1, 0);
}
else if (key == GLUT_KEY_RIGHT) {
moveTaxi(1, 0);
}
else if (key == GLUT_KEY_UP) {
moveTaxi(0, -1);   // row 0 is the top
}
else if (key == GLUT_KEY_DOWN) {
moveTaxi(0, 1);
}
glutPostRedisplay();    // redraw the screen after the key press
}
// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {
// Press Escape (ASCII 27) to close the game
if (key == 27) {
exit(0);
}
if (key == ' ') {
spacePressed();
}
if (key == 'r' || key == 'R') {
initGame();
}
glutPostRedisplay();    // redraw the screen after the key press
}
// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {
if (!gameOver) {
tickCount++;
if (tickCount % carSpeedTicks == 0) {
moveCars();
}
if (tickCount % 10 == 0) {      // 1 second passed
timeLeft--;
if (timeLeft <= 0) {
timeLeft = 0;
gameOver = true;
playerWon = false;
message = "Time is up! You lose!";
saveToLeaderboard(score);
}
}
}
// Schedule the next Timer call (100 ms = 0.1 seconds from now)
glutTimerFunc(100, Timer, 0);
glutPostRedisplay();    // redraw the screen after each timer tick
}
// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
// Uncomment the line below to print mouse position to the terminal:
// cout << "Mouse at (" << x << ", " << y << ")" << endl;
glutPostRedisplay();
}
// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
// Uncomment the line below to print mouse position to the terminal:
// cout << "Dragging at (" << x << ", " << y << ")" << endl;
glutPostRedisplay();
}
// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {
if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
cout << "Left click at (" << x << ", " << y << ")" << endl;
}
else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
cout << "Right click at (" << x << ", " << y << ")" << endl;
}
glutPostRedisplay();
}
// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {
int windowWidth  = 1020;
int windowHeight = 840;
InitRandomizer(); // SEED THE RANDOM NUMBER GENERATOR
initGame();
glutInit(&argc, argv);                         // initialize the graphics library
glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
glutInitWindowPosition(50, 50);                // position of the window on screen
glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system
// Tell the library which functions to call for each event:
glutDisplayFunc(GameDisplay);           // draw the scene
glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
glutMouseFunc(MouseClicked);            // mouse button clicks
glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)
// Hand control to the library – it will call our functions as needed.
// This line never returns.
glutMainLoop();
return 0;
}
            
