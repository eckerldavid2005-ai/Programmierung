//Benötigt "Game.h" um auf Methode run() zugreifen zu können die das ganze Spiel startet
#include "Game.h"
#include <conio.h>

int main() 
{
    //Objektvariable der Klasse Game
    Game Sudokugame;

    //Aufruf der einzigen public Methode die auf alle anderen Attribute (Source Files ".cpp") zugreifen kann
    //run wird in game.h als Methode definiert und in Game.cpp beschrieben
    Sudokugame.run();

    //auf meinem PC nötig ansonsten öffnet sich das Editor (Ausgabe) Fenster nicht
    getch();

    return 0;
}
