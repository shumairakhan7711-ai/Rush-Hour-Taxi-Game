const int N   = 20;     // board is N x N cells
const int CS  = 40;     // size of one cell in pixels
const int OX  = 20;     // board left edge
const int OY  = 20;     // board bottom edge

float cWhite[3] = {1.0f, 1.0f, 1.0f};
float cGrid[3]  = {0.75f, 0.75f, 0.75f};

int cellX(int c) { return OX + c * CS; }
int cellY(int r) { return OY + (N - 1 - r) * CS; }   // row 0 is at the top
bool inBoard(int c, int r) { return c >= 0 && c < N && r >= 0 && r < N; }

void drawCell(int c, int r, float *color) {
    DrawSquare(cellX(c), cellY(r), CS, color);
}

// inside drawBoard()
DrawSquare(OX, OY, N * CS, cWhite);
for (int i = 0; i <= N; i++) {
    DrawLine(OX + i * CS, OY, OX + i * CS, OY + N * CS, 1, cGrid);
    DrawLine(OX, OY + i * CS, OX + N * CS, OY + i * CS, 1, cGrid);
}
