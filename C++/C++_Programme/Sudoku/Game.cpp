//Benötigt Zugriff auf "Game.h" um auf Methoden und Attribute zugreifen zu können
#include "Game.h"

//Hilfe von KI
//RANKING_FILE ist der Name der Konstanten und ranking.txt ist die Datei auf meinem PC
//sie wird auf meienm PC nach beendigung des Sudokus gespeichert und enthält Name und Fehler jeder Person
const char* const RANKING_FILE = "ranking.txt";

void Game::run() {
    //Rangliste Laden
    ranking.load(RANKING_FILE);
    //Name einlesen durch Methode in UI und in playerName speichern
    playerName = ui.askPlayerName();

    //Sudoku laden und anzeigen 
    board.loadPuzzle();
    ui.showBoard(board);

    // 3. Spielschleife
    while (true) {
        int row = 0;
        int col = 0;
        int number = 0;

        if (!ui.readMove(row, col, number)) {
            ui.showMessage("Spiel beendet. Es wird kein Ergebnis gespeichert.");
            return;
        }

        const MoveResult result = board.setCell(row, col, number);
        ui.showMoveResult(result);

        if (result != MoveResult::Ok) {
            ++errorCount;
            ui.showMessage("Fehler bisher: " + std::to_string(errorCount));
            continue;
        }

        ui.showBoard(board);

        // 4. Gewinnbedingung nach jedem gültigen Zug prüfen
        if (board.isSolved()) {
            ui.showWin(playerName, errorCount);
            ranking.add(playerName, errorCount);
            if (!ranking.save(RANKING_FILE)) {
                ui.showMessage("Hinweis: Die Rangliste konnte nicht gespeichert werden.");
            }
            ui.showRanking(ranking.getSorted());
            return;
        }
    }
}