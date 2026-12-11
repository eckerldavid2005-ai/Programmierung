//Benötigt "Game.h" um auf die Methode run() zugreifen zu können, die das ganze Spiel startet
#include "Game.h"

int main()
{
    //Objektvariable der Klasse Game
    Game sudokuGame;

    //run() ist die einzige public Methode, sie wird in Game.h deklariert und in Game.cpp beschrieben
    sudokuGame.run();

    return 0;
}
