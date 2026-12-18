// SudokuUI.h
// Verantwortlicher Entwickler: Tobias Mooser
//
// Einzige Stelle, die mit dem Spieler kommuniziert (Konsole).
// Prueft nur das Eingabeformat, kennt keine Sudoku-Regeln und
// speichert keinen Spielzustand.
#pragma once

#include <string>
#include <vector>

#include "Types.h"
#include "SudokuBoard.h"

class SudokuUI {
public:
    SudokuUI();
    ~SudokuUI();
    SudokuUI(const SudokuUI&) = delete;
    SudokuUI& operator=(const SudokuUI&) = delete;

    // Merkt sich das Feld zur Anzeige (gezeichnet wird in readMove).
    void showBoard(const SudokuBoard& board) const;

    // Namenseingabe im Fenster (Enter oder Button bestaetigt).
    std::string askPlayerName() const;

    //zeigt drei Buttons zur einstellung der schwierigkeit
    Difficulty askDifficulty() const;

    // Wartet auf Mausklick + Zahl (1-9) oder Pfeiltasten + Zahl.
    // Rueckgabe false: Spieler beendet (Esc, Button oder Fenster schliessen).
    bool readMove(int& row, int& col, int& number);

    // Meldung in der Seitenleiste; Fehler werden mitgezaehlt.
    void showMoveResult(MoveResult result) const;
    void showMessage(const std::string& text) const;

    // Eigene Bildschirme, warten auf Enter oder Klick.
    void showWin(const std::string& name, int errors) const;
    void showRanking(const std::vector<RankingEntry>& entries) const;

    // Optional: Fehlerzahl von aussen setzen (falls Game anders zaehlt).
    void setErrorCount(int count) const;

private:
    void drawGameScreen() const;

    mutable int cells[9][9];
    mutable bool fixedCell[9][9];
    mutable std::string playerName;
    mutable int errors;
    mutable std::string statusText;
    mutable int statusKind;  // 0 = neutral, 1 = ok, 2 = Fehler
    mutable int selRow;      // 1..9, 0 = nichts gewaehlt
    mutable int selCol;
    mutable double startTime;
    mutable int lastRow;
    mutable int lastCol;
    mutable int flashRow;
    mutable int flashCol;
    mutable double flashTime;
    mutable bool closed;
};