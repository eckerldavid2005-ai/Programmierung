//Prüft ob GAME_H noch nicht definiert ist 
#ifndef GAME_H
//Falls nicht wird GAMW_H definiert
#define GAME_H

using namespace std;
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
        //hier wird der name des Spielers gespeichert und wird dann in Game.cpp verwendet
        string playerName;
        //Das ist der Fehlercounter der bei 0 startet und am Ende mit dem erreichten Fehlern ausgegeben wird 
        int errorCount = 0;

    public:
    //run() Startet das Spiel führt die oben definierten Attribute (in Game.cpp) aus und endet das Spiel
    //run() greift in Game.cpp auf alle private Attribute zu 
    void run();
};

#endif