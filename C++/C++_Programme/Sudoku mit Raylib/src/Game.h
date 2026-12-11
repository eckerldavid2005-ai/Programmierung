//Prüft ob GAME_H noch nicht definiert ist
#ifndef GAME_H
//Falls nicht wird GAME_H definiert
#define GAME_H

#include <string>

#include "Ranking.h"
#include "SudokuBoard.h"
#include "SudokuUI.h"

//Steuert den gesamten Spielablauf und verbindet SudokuBoard, SudokuUI und Ranking.
class Game
{
    //Kann nur von der Klasse Game verwendet werden
    private:
        SudokuBoard board;
        SudokuUI ui;
        Ranking ranking;
        //hier wird der Name des Spielers gespeichert und dann in Game.cpp verwendet
        std::string playerName;
        //Fehlerzähler, startet bei 0 und wird am Ende ausgegeben
        int errorCount = 0;

    public:
        //run() startet das Spiel, nutzt die privaten Attribute (in Game.cpp) und beendet das Spiel
        void run();
};

#endif