#include "SudokuBoard.h"

namespace {

// Start-Sudoku (0 = leeres Feld).
const int PUZZLE[9][9] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

// Bitmaske, in der die Bits 1 bis 9 gesetzt sind.
const int ALL_DIGITS = 0x3FE;

bool inRange(int value) {
    return value >= 1 && value <= 9;
}

}  // namespace

SudokuBoard::SudokuBoard() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            board[r][c] = 0;
            fixedCells[r][c] = false;
        }
    }
}

void SudokuBoard::loadPuzzle() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            board[r][c] = PUZZLE[r][c];
            fixedCells[r][c] = (PUZZLE[r][c] != 0);
        }
    }
}

int SudokuBoard::getCell(int row, int col) const {
    if (!inRange(row) || !inRange(col)) {
        return 0;
    }
    return board[row - 1][col - 1];
}

bool SudokuBoard::isFixed(int row, int col) const {
    if (!inRange(row) || !inRange(col)) {
        return false;
    }
    return fixedCells[row - 1][col - 1];
}

MoveResult SudokuBoard::checkMove(int row, int col, int number) const {
    if (!inRange(row) || !inRange(col) || !inRange(number)) {
        return MoveResult::OutOfRange;
    }

    const int r = row - 1;
    const int c = col - 1;

    if (fixedCells[r][c]) {
        return MoveResult::FixedCell;
    }

    // Das Feld selbst wird übersprungen, damit eine Zahl überschrieben werden kann.
    for (int i = 0; i < 9; ++i) {
        if (i != c && board[r][i] == number) {
            return MoveResult::RowConflict;
        }
    }

    for (int i = 0; i < 9; ++i) {
        if (i != r && board[i][c] == number) {
            return MoveResult::ColumnConflict;
        }
    }

    const int blockRow = (r / 3) * 3;
    const int blockCol = (c / 3) * 3;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int rr = blockRow + i;
            const int cc = blockCol + j;
            if ((rr != r || cc != c) && board[rr][cc] == number) {
                return MoveResult::BlockConflict;
            }
        }
    }

    return MoveResult::Ok;
}

MoveResult SudokuBoard::setCell(int row, int col, int number) {
    const MoveResult result = checkMove(row, col, number);
    if (result == MoveResult::Ok) {
        board[row - 1][col - 1] = number;
    }
    return result;
}

bool SudokuBoard::isSolved() const {
    for (int i = 0; i < 9; ++i) {
        int rowMask = 0;
        int colMask = 0;
        int blockMask = 0;
        for (int j = 0; j < 9; ++j) {
            rowMask |= 1 << board[i][j];
            colMask |= 1 << board[j][i];
            blockMask |= 1 << board[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3];
        }
        // Ein leeres Feld (0) setzt Bit 0, dann ist die Maske nie gleich ALL_DIGITS.
        if (rowMask != ALL_DIGITS || colMask != ALL_DIGITS || blockMask != ALL_DIGITS) {
            return false;
        }
    }
    return true;
}