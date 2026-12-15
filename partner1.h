void drawBoard()
{
    int cellSize = 40;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int x = col * cellSize;
            int y = row * cellSize;

            if ((row + col) % 2 == 0)
            {
                DrawSquare(x, y, cellSize, colors[WHITE]);
            }
            else
            {
                DrawSquare(x, y, cellSize, colors[MISTY_ROSE]);
            }
        }
    }
}
void drawRoads()
{
    // Horizontal black blocks
    for (int x = 320; x <= 760; x += 40)
        DrawSquare(x, 640, 40, colors[BLACK]);

    for (int x = 80; x <= 160; x += 40)
        DrawSquare(x, 680, 40, colors[BLACK]);

    for (int x = 560; x <= 760; x += 40)
        DrawSquare(x, 280, 40, colors[BLACK]);

    for (int x = 240; x <= 400; x += 40)
        DrawSquare(x, 240, 40, colors[BLACK]);

    for (int x = 240; x <= 320; x += 40)
        DrawSquare(x, 400, 40, colors[BLACK]);

    for (int x = 520; x <= 600; x += 40)
        DrawSquare(x, 480, 40, colors[BLACK]);
}

void drawBuildings()
{
    // Vertical black blocks
    for (int y = 520; y <= 600; y += 40)
        DrawSquare(240, y, 40, colors[BLACK]);

    for (int y = 480; y <= 520; y += 40)
        DrawSquare(80, y, 40, colors[BLACK]);

    for (int y = 400; y <= 560; y += 40)
        DrawSquare(480, y, 40, colors[BLACK]);

    for (int y = 440; y <= 560; y += 40)
        DrawSquare(720, y, 40, colors[BLACK]);

    for (int y = 160; y <= 360; y += 40)
        DrawSquare(160, y, 40, colors[BLACK]);

    for (int y = 240; y <= 280; y += 40)
        DrawSquare(400, y, 40, colors[BLACK]);

    for (int y = 40; y <= 120; y += 40)
        DrawSquare(320, y, 40, colors[BLACK]);

    for (int y = 160; y <= 240; y += 40)
        DrawSquare(560, y, 40, colors[BLACK]);

    // Small blocks
    DrawSquare(640, 40, 40, colors[BLACK]);
    DrawSquare(680, 40, 40, colors[BLACK]);

    // Big square on the left
    DrawSquare(40, 280, 40, colors[BLACK]);
    DrawSquare(80, 280, 40, colors[BLACK]);
    DrawSquare(40, 320, 40, colors[BLACK]);
    DrawSquare(80, 320, 40, colors[BLACK]);
}
