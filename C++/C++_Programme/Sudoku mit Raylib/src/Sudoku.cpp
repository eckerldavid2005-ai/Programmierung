#include "raylib.h"

int main()
{
    const int screenWidth = 540;
    const int screenHeight = 540;

    InitWindow(screenWidth, screenHeight, "Sudoku");

    int sudoku[9][9] =
    {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    const int cellSize = 60;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Zahlen zeichnen
        for (int row = 0; row < 9; row++)
        {
            for (int col = 0; col < 9; col++)
            {
                if (sudoku[row][col] != 0)
                {
                    DrawText(
                        TextFormat("%d", sudoku[row][col]),
                        col * cellSize + 22,
                        row * cellSize + 18,
                        30,
                        BLACK
                    );
                }
            }
        }

        // Gitter zeichnen
        for (int i = 0; i <= 9; i++)
        {
            int thickness = (i % 3 == 0) ? 4 : 1;

            DrawLineEx(
                {(float)(i * cellSize), 0},
                {(float)(i * cellSize), 540},
                thickness,
                BLACK
            );

            DrawLineEx(
                {0, (float)(i * cellSize)},
                {540, (float)(i * cellSize)},
                thickness,
                BLACK
            );
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
} 

