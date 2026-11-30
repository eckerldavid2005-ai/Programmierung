#ifndef GAME_H
#define GAME_H

#include <string>

#include "Ranking.h"
#include "SudokuBoard.h"
#include "SudokuUI.h"

// Steuert den gesamten Spielablauf und verbindet SudokuBoard, SudokuUI und Ranking.
class Game {
public:
    // Startet das Spiel und kehrt zurück, wenn es beendet ist.
    void run();

private:
    SudokuBoard board;
    SudokuUI ui;
    Ranking ranking;
    std::string playerName;
    int errorCount = 0;
};

#endif