#ifndef SUDOKUBOARD_H
#define SUDOKUBOARD_H

#include "Types.h"

// Speichert das 9x9-Spielfeld und prüft alle Sudoku-Regeln.
// Zeilen, Spalten und Zahlen werden von außen immer von 1 bis 9 angegeben.
class SudokuBoard {

private:
    int board[9][9];        // 0 = leer, 1 bis 9 = belegt
    bool fixedCells[9][9];  // true = vorgegebenes Feld

    bool canPlace(int r, int c, int n) const;  // intern 0..8, ignoriert fixedCells
    bool fillRandom();                         // Backtracking: komplettes Sudoku
    int  countSolutions(int limit);            // zählt Lösungen, bricht bei limit ab

public:
    // Konstruktor
    SudokuBoard();

    // Lädt das fest einprogrammierte Start-Sudoku und markiert die vorgegebenen Felder.
    void loadPuzzle();

    // Wert eines Feldes (0 = leer). Bei ungültigen Koordinaten wird 0 zurückgegeben.
    int getCell(int row, int col) const;

    // true, wenn das Feld beim Spielstart vorgegeben war.
    bool isFixed(int row, int col) const;

    // Prüft einen Zug, ohne das Spielfeld zu verändern.
    MoveResult checkMove(int row, int col, int number) const;

    // Trägt die Zahl ein, aber nur wenn der Zug gültig ist (Ergebnis Ok).
    MoveResult setCell(int row, int col, int number);

    // true, wenn alle Felder gefüllt sind und alle Zeilen, Spalten und Blöcke stimmen.
    bool isSolved() const;

    // Erzeugt ein zufälliges, eindeutig lösbares Rätsel und markiert die vorgegebenen Felder.
    void generatePuzzle(Difficulty difficulty);

};

#endif