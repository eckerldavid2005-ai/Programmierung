// STUB: nur Bereichs- und Feldpruefung, keine echte Regellogik.
#include "SudokuBoard.h"

SudokuBoard::SudokuBoard() { loadPuzzle(); }

void SudokuBoard::loadPuzzle() {
    const int p[9][9] = {
        {5,3,0,0,7,0,0,0,0},{6,0,0,1,9,5,0,0,0},{0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},{4,0,0,8,0,3,0,0,1},{7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},{0,0,0,4,1,9,0,0,5},{0,0,0,0,8,0,0,7,9}};
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            board[r][c] = p[r][c];
            fixedCells[r][c] = p[r][c] != 0;
        }
}

int SudokuBoard::getCell(int row, int col) const { return board[row - 1][col - 1]; }
bool SudokuBoard::isFixed(int row, int col) const { return fixedCells[row - 1][col - 1]; }

MoveResult SudokuBoard::checkMove(int row, int col, int number) const {
    if (row < 1 || row > 9 || col < 1 || col > 9 || number < 1 || number > 9)
        return MoveResult::OutOfRange;
    if (isFixed(row, col)) return MoveResult::FixedCell;
    return MoveResult::Ok;
}

MoveResult SudokuBoard::setCell(int row, int col, int number) {
    MoveResult r = checkMove(row, col, number);
    if (r == MoveResult::Ok) board[row - 1][col - 1] = number;
    return r;
}

bool SudokuBoard::isSolved() const { return false; }