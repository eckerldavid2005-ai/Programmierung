#include "SudokuBoard.h"
#include <cstdlib>   // rand, srand
#include <ctime>     // time

using namespace std;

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


bool inRange(int value) {
    return value >= 1 && value <= 9;
}

// Mischt eine Liste von n Zahlen (Fisher-Yates).
void shuffle(int* values, int n) {
    for (int i = n - 1; i > 0; --i) {
        const int j = std::rand() % (i + 1);
        const int tmp = values[i];
        values[i] = values[j];
        values[j] = tmp;
    }
}

}

// Konstruktor setzt alle felder auf 0
SudokuBoard :: SudokuBoard ()
{
    for(int r = 0; r < 9; r++){
        for(int c = 0; c < 9; c++){
            board[r][c] = 0;
            fixedCells[r][c] = false;
        }
    }
}

void SudokuBoard :: loadPuzzle()
{
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            board[r][c] = PUZZLE[r][c];
            fixedCells[r][c] = (PUZZLE[r][c] != 0);
        }
    }
}

// Wert eines Feldes (0 = leer). Bei ungültigen Koordinaten wird 0 zurückgegeben.
int SudokuBoard :: getCell(int row, int col) const
{
    if((!inRange(row)) || (!inRange(col))) return 0;

    return board[row - 1][col - 1];

}

// true, wenn das Feld beim Spielstart vorgegeben war.
bool SudokuBoard :: isFixed(int row, int col) const
{
    if (!inRange(row) || !inRange(col)) return false;

    return fixedCells[row - 1][col - 1];
}

// Prüft einen Zug, ohne das Spielfeld zu verändern.
MoveResult SudokuBoard :: checkMove(int row, int col, int number) const
{
    // number 0 bedeutet: Feld leeren
    if (!inRange(row) || !inRange(col) || number < 0 || number > 9) return MoveResult::OutOfRange;

    const int r = row - 1;
    const int c = col - 1;

    if (fixedCells[r][c]) return MoveResult::FixedCell;

    // Leeren ist immer erlaubt (bei vorgegebenen Feldern schon oben abgewiesen)
    if (number == 0) return MoveResult::Ok;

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

// Trägt die Zahl ein, aber nur wenn der Zug gültig ist (Ergebnis Ok).
MoveResult SudokuBoard :: setCell(int row, int col, int number)
{
    const MoveResult result = checkMove(row, col, number);
    if (result == MoveResult::Ok) {
        board[row - 1][col - 1] = number;
    }
    return result;
}

// true, wenn alle Felder gefüllt sind und alle Zeilen, Spalten und Blöcke stimmen.
bool SudokuBoard :: isSolved() const
{
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] == 0) return false;                  // leeres Feld
            if (!canPlace(r, c, board[r][c])) return false;      // Zahl kommt doppelt vor
        }
    }
    return true;

}

// Darf n in Feld (r,c) stehen? Das Feld selbst zählt nicht mit.
bool SudokuBoard::canPlace(int r, int c, int n) const {
    for (int i = 0; i < 9; ++i) {
        if (i != c && board[r][i] == n) return false;
        if (i != r && board[i][c] == n) return false;
    }
    const int blockRow = (r / 3) * 3;
    const int blockCol = (c / 3) * 3;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int rr = blockRow + i;
            const int cc = blockCol + j;
            if ((rr != r || cc != c) && board[rr][cc] == n) return false;
        }
    }
    return true;
}

// Füllt alle leeren Felder mit zufälliger Zahlenreihenfolge (Backtracking).
bool SudokuBoard::fillRandom() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] != 0) continue;

            int digits[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            shuffle(digits, 9);

            for (int k = 0; k < 9; ++k) {
                if (canPlace(r, c, digits[k])) {
                    board[r][c] = digits[k];
                    if (fillRandom()) return true;
                    board[r][c] = 0;            // zurück, nächste Zahl probieren
                }
            }
            return false;                        // keine Zahl passt: Sackgasse
        }
    }
    return true;                                 // kein leeres Feld mehr
}

// Zählt die Lösungen des aktuellen Felds, höchstens bis limit.
// Wählt das leere Feld mit den wenigsten Kandidaten (schnell).
int SudokuBoard::countSolutions(int limit) {
    int bestR = -1, bestC = -1, bestCount = 10;

    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] != 0) continue;
            int candidates = 0;
            for (int n = 1; n <= 9; ++n) {
                if (canPlace(r, c, n)) ++candidates;
            }
            if (candidates < bestCount) {
                bestCount = candidates;
                bestR = r;
                bestC = c;
            }
        }
    }

    if (bestR == -1) return 1;       // alles gefüllt: genau eine Lösung gefunden
    if (bestCount == 0) return 0;    // Sackgasse

    int total = 0;
    for (int n = 1; n <= 9 && total < limit; ++n) {
        if (canPlace(bestR, bestC, n)) {
            board[bestR][bestC] = n;
            total += countSolutions(limit - total);
            board[bestR][bestC] = 0;
        }
    }
    return total;
}

void SudokuBoard::generatePuzzle(Difficulty difficulty) {
    static bool seeded = false;
    if (!seeded) {
        srand(static_cast<unsigned>(time(nullptr)));
        seeded = true;
    }

    // 1. leeres Feld
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            board[r][c] = 0;
            fixedCells[r][c] = false;
        }
    }

    // 2. vollständige Lösung erzeugen
    fillRandom();

    // 3. Zielanzahl der vorgegebenen Felder
    int targetGivens = 40;
    switch (difficulty) {
        case Difficulty::Easy:   targetGivens = 40; break;
        case Difficulty::Medium: targetGivens = 32; break;
        case Difficulty::Hard:   targetGivens = 26; break;
    }

    // 4. Felder in zufälliger Reihenfolge entfernen, solange die Lösung eindeutig bleibt
    int order[81];
    for (int i = 0; i < 81; ++i) order[i] = i;
    shuffle(order, 81);

    int givens = 81;
    for (int k = 0; k < 81 && givens > targetGivens; ++k) {
        const int r = order[k] / 9;
        const int c = order[k] % 9;
        const int backup = board[r][c];

        board[r][c] = 0;
        if (countSolutions(2) == 1) {
            --givens;                    // Feld bleibt leer
        } else {
            board[r][c] = backup;        // sonst wäre das Rätsel nicht eindeutig
        }
    }

    // 5. verbleibende Zahlen sind die Vorgaben
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            fixedCells[r][c] = (board[r][c] != 0);
        }
    }
}