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
