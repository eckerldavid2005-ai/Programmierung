#ifndef SUDOKUUI_H
#define SUDOKUUI_H

#include <string>
#include <vector>

#include "SudokuBoard.h"
#include "Types.h"

// Alle Ein- und Ausgaben auf der Konsole.
// Die Klasse prüft nur das Eingabeformat, keine Sudoku-Regeln, und speichert keinen Spielzustand.
class SudokuUI {
public:
    // Zeigt das Spielfeld mit Trennlinien für die 3x3-Blöcke (leere Felder als Punkt).
    void showBoard(const SudokuBoard& board) const;

    // Fragt nach dem Spielernamen, bis eine nicht leere Eingabe vorliegt.
    std::string askPlayerName() const;

    // Liest Zeile, Spalte und Zahl. Bei nicht lesbarer Eingabe wird erneut gefragt.
    // Rückgabe false, wenn der Spieler das Spiel beenden möchte ("q" oder Ende der Eingabe).
    bool readMove(int& row, int& col, int& number);

    // Gibt eine Meldung passend zum Ergebnis eines Zugs aus.
    void showMoveResult(MoveResult result) const;

    // Gibt einen beliebigen Hinweistext aus.
    void showMessage(const std::string& text) const;

    // Gewinnmeldung mit Name und Fehleranzahl.
    void showWin(const std::string& name, int errors) const;

    // Zeigt die Rangliste (Reihenfolge wie übergeben).
    void showRanking(const std::vector<RankingEntry>& entries) const;
};

#endif