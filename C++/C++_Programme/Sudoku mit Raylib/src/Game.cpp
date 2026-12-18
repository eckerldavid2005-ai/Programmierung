//Benötigt Zugriff auf "Game.h" um auf Methoden und Attribute zugreifen zu können
#include "Game.h"

//Hilfe von KI
//RANKING_FILE ist der Name der Konstanten und ranking.txt ist die Datei auf meinem PC
//sie wird nach Beendigung des Sudokus gespeichert und enthält Name und Fehler jeder Person
const char* const RANKING_FILE = "ranking.txt";

void Game::run() {
    //Rangliste laden
    ranking.load(RANKING_FILE);
    //Name durch Methode in der UI einlesen und in playerName speichern
    playerName = ui.askPlayerName();

    //Sudoku laden und anzeigen
    board.generatePuzzle(ui.askDifficulty());
    ui.showBoard(board);

    //Spielschleife
    while (true) {
        int row = 0;
        int col = 0;
        int number = 0;

        if (!ui.readMove(row, col, number)) {
            return;  //Spieler hat abgebrochen, es wird kein Ergebnis gespeichert
        }

        const MoveResult result = board.setCell(row, col, number);
        ui.showMoveResult(result);  //zeigt den Grund an, z.B. "kommt in dieser Zeile bereits vor"

        if (result != MoveResult::Ok) {
            ++errorCount;
            ui.setErrorCount(errorCount);  //Anzeige und Game zeigen dieselbe Zahl
            continue;
        }

        ui.showBoard(board);

        //Gewinnbedingung nach jedem gültigen Zug prüfen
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