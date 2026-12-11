// SudokuBoard.h
// Spielfeld und Sudoku-Regeln. Zeile und Spalte zaehlen von 1 bis 9.
#pragma once

#include "Types.h"

class SudokuBoard {
public:
    SudokuBoard();
    void loadPuzzle();
    int getCell(int row, int col) const;
    bool isFixed(int row, int col) const;
    MoveResult checkMove(int row, int col, int number) const;
    MoveResult setCell(int row, int col, int number);
    bool isSolved() const;

private:
    int board[9][9];
    bool fixedCells[9][9];
};