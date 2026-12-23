Partner2
 · H
// Partner 2 - Game Logic and Features
// This file shows Partner 2's part. It is not included anywhere.
// The complete game is in game.cpp.
 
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
            if (score <= -20) {
                gameOver = true;
                playerWon = false;
                message = "Too many crashes! You lose!";
                saveToLeaderboard(score);
            }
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
 
void increaseCarsAndSpeed() {
    if (activeCars < NUM_CARS) activeCars++;
    if (carSpeedTicks > 2) {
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
 
void Timer(int unused) {
if (!gameOver) {
tickCount++;
if (tickCount % carSpeedTicks == 0) {
moveCars();
}
if (tickCount % 10 == 0) {      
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
 
glutTimerFunc(100, Timer, 0);
glutPostRedisplay();    
}
