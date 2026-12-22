// ============================================================
//  game.cpp  -  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  CONTROLS
//    Arrow keys : move the taxi
//    SPACE      : pick up a passenger/package (when next to one)
//                 or drop it (when on the green destination cell)
//    R          : restart        ESC : quit
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>

using namespace std;

// ============================================================
//  CONSTANTS
// ============================================================
const int N   = 20;     // board is N x N cells
const int CS  = 40;     // size of one cell in pixels
const int OX  = 20;     // board left edge (pixels)
const int OY  = 20;     // board bottom edge (pixels)

const int NUM_ITEMS = 6;    // 3 passengers + 3 packages
const int NUM_CARS  = 5;
const int GAME_TIME = 180;  // seconds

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
    {0.2f, 0.4f, 0.9f}    // blue
};

// ============================================================
//  GAME DATA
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

int taxiC = 0, taxiR = 0;   // taxi cell
int carrying = -1;          // index of item being carried (-1 = none)
int score = 0;
int delivered = 0;
int timeLeft = GAME_TIME;
int tickCount = 0;
bool gameOver = false;
string message = "Find a person or package!";

// ============================================================
//  HELPERS
// ============================================================
int cellX(int c) { return OX + c * CS; }
int cellY(int r) { return OY + (N - 1 - r) * CS; }   // row 0 is at the top

void block(int r1, int r2, int c1, int c2) {
    for (int r = r1; r <= r2; r++)
        for (int c = c1; c <= c2; c++)
            wall[r][c] = true;
}

bool inBoard(int c, int r) { return c >= 0 && c < N && r >= 0 && r < N; }

bool waitingItemAt(int c, int r) {
    for (int i = 0; i < NUM_ITEMS; i++)
        if (items[i].state == 0 && items[i].col == c && items[i].row == r)
            return true;
    return false;
}

int carAt(int c, int r, int ignore) {
    for (int i = 0; i < NUM_CARS; i++)
        if (i != ignore && cars[i].col == c && cars[i].row == r)
            return i;
    return -1;
}

// ============================================================
//  INITIALISE / RESTART
// ============================================================
void initGame() {
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++) {
            wall[r][c] = false;
            tree[r][c] = false;
        }

    // ---- black obstacle blocks (from the sample board) ----
    block(2, 2, 2, 4);      // top-left bar
    block(2, 2, 9, 19);     // long top bar
    block(3, 6, 7, 7);      // vertical bar
    block(6, 6, 2, 3);
    block(6, 6, 5, 7);
    block(7, 8, 3, 3);
    block(4, 9, 12, 12);    // tall middle bar
    block(6, 6, 13, 15);
    block(4, 8, 18, 18);
    block(7, 7, 9, 9);
    block(9, 9, 9, 9);
    block(10, 10, 7, 9);
    block(11, 17, 5, 5);    // long vertical bar
    block(13, 15, 2, 3);
    block(14, 14, 7, 11);
    block(12, 14, 11, 11);
    block(13, 13, 14, 19);
    block(13, 16, 14, 14);
    block(17, 19, 9, 9);
    block(18, 18, 17, 18);

    // ---- trees ----
    tree[1][10] = true;
    tree[5][6]  = true;
    tree[7][15] = true;
    tree[13][9] = true;

    // ---- passengers (type 0) and packages (type 1) ----
    int ic[NUM_ITEMS] = {14, 8, 15, 3, 4, 16};
    int ir[NUM_ITEMS] = { 1, 8, 12, 3, 14, 15};
    int it[NUM_ITEMS] = { 0, 0,  0, 1, 1,  1};
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].type  = it[i];
        items[i].col   = ic[i];
        items[i].row   = ir[i];
        items[i].state = 0;
        items[i].destC = -1;
        items[i].destR = -1;
    }

    // ---- other cars ----
    int cc[NUM_CARS] = {1, 5, 11, 12, 1};
    int cr[NUM_CARS] = {11, 7, 7, 12, 16};
    int cdc[NUM_CARS] = {0, 1, 1, 1, 0};
    int cdr[NUM_CARS] = {1, 0, 0, 0, 1};
    for (int i = 0; i < NUM_CARS; i++) {
        cars[i].col = cc[i];
        cars[i].row = cr[i];
        cars[i].dc  = cdc[i];
        cars[i].dr  = cdr[i];
    }

    taxiC = 0;
    taxiR = 0;
    carrying = -1;
    score = 0;
    delivered = 0;
    timeLeft = GAME_TIME;
    tickCount = 0;
    gameOver = false;
    message = "Find a person or package!";
}

// ============================================================
//  SetCanvasSize  (unchanged)
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ============================================================
//  GAME LOGIC
// ============================================================

// Can the taxi step into this cell?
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
    } else {
        // hit something (or tried to leave the board)
        if (inBoard(nc, nr)) {
            score -= 2;
            message = "Crash! -2 points";
        }
    }
}

// Pick a random destination that is free and different from pickup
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
        // try to pick up something next to the taxi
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
            if (delivered == NUM_ITEMS) {
                gameOver = true;
                message = "All delivered! You win!";
            }
        } else {
            message = "Drop only at the GREEN cell!";
        }
    }
}

void moveCars() {
    for (int i = 0; i < NUM_CARS; i++) {
        int nc = cars[i].col + cars[i].dc;
        int nr = cars[i].row + cars[i].dr;

        bool blocked = !inBoard(nc, nr) || wall[nr][nc] || tree[nr][nc] ||
                       waitingItemAt(nc, nr) || carAt(nc, nr, i) != -1;

        if (!blocked && nc == taxiC && nr == taxiR) {
            // car hits the taxi
            if (!gameOver) {
                score -= 5;
                message = "A car hit you! -5 points";
            }
            blocked = true;
        }

        if (blocked) {                 // bounce back
            cars[i].dc = -cars[i].dc;
            cars[i].dr = -cars[i].dr;
        } else {
            cars[i].col = nc;
            cars[i].row = nr;
        }
    }
}

// ============================================================
//  DRAWING
// ============================================================
void drawCell(int c, int r, float *color) {
    DrawSquare(cellX(c), cellY(r), CS, color);
}

void drawTaxi() {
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
    for (int i = 0; i < NUM_CARS; i++) drawOtherCar(i);

    // player taxi
    drawTaxi();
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
// ============================================================
void GameDisplay() {
    glClearColor(0.85, 0.85, 0.85, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    drawBoard();
    drawPanel();

    // status message under the panel
    DrawString(OX + N * CS + 10, 380, message, cRed);

    if (gameOver) {
        DrawRoundRect(260, 380, 320, 80, cBlack, 10);
        DrawString(300, 430, "GAME OVER", cWhite);
        DrawString(300, 405, "Final Score: " + Num2Str(score), cWhite);
        DrawString(300, 388, "Press R to restart", cWhite);
    }

    glutSwapBuffers();
}

// ============================================================
//  Input
// ============================================================
void NonPrintableKeys(int key, int x, int y) {
    if      (key == GLUT_KEY_LEFT)  moveTaxi(-1, 0);
    else if (key == GLUT_KEY_RIGHT) moveTaxi(1, 0);
    else if (key == GLUT_KEY_UP)    moveTaxi(0, -1);   // row 0 is the top
    else if (key == GLUT_KEY_DOWN)  moveTaxi(0, 1);

    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) {
        exit(0);
    }
    if (key == ' ') {
        spacePressed();
    }
    if (key == 'r' || key == 'R') {
        initGame();
    }
    glutPostRedisplay();
}

// ============================================================
//  Timer  (every 100 ms)
// ============================================================
void Timer(int unused) {
    if (!gameOver) {
        tickCount++;

        if (tickCount % 5 == 0) {       // cars move every 0.5 s
            moveCars();
        }
        if (tickCount % 10 == 0) {      // 1 second passed
            timeLeft--;
            if (timeLeft <= 0) {
                timeLeft = 0;
                gameOver = true;
                message = "Time is up!";
            }
        }
    }

    glutTimerFunc(100, Timer, 0);
    glutPostRedisplay();
}

// ============================================================
//  Mouse (kept from the template)
// ============================================================
void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseClicked(int button, int state, int x, int y) {
    glutPostRedisplay();
}

// ============================================================
//  main
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();
    initGame();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Rush Hour - Department of Computing");
    SetCanvasSize(windowWidth, windowHeight);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutTimerFunc(100, Timer, 0);

    glutMainLoop();

    return 0;
}
