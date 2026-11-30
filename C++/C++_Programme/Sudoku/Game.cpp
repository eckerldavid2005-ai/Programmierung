#include "Game.h"

namespace {
const char* const RANKING_FILE = "ranking.txt";
}

void Game::run() {
    // 1. Rangliste laden (fehlt die Datei, startet die Rangliste leer) und Namen einlesen
    ranking.load(RANKING_FILE);
    playerName = ui.askPlayerName();
    errorCount = 0;

    // 2. Start-Sudoku laden und anzeigen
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