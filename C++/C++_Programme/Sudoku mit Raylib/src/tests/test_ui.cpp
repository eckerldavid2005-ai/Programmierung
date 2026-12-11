// Manueller Test SudokuUI (Tobias Mooser)
#include <iostream>
#include <vector>

#include "../SudokuUI.h"

int main() {
    SudokuBoard board;
    SudokuUI ui;

    std::string name = ui.askPlayerName();
    ui.showMessage("Hallo " + name + "!");
    ui.showBoard(board);

    int row = 0, col = 0, number = 0;
    while (ui.readMove(row, col, number)) {
        std::cout << "Gelesen: " << row << " " << col << " " << number << "\n";
        ui.showMoveResult(board.setCell(row, col, number));
        ui.showBoard(board);
    }
    ui.showMessage("Spiel beendet.");

    // Alle Ergebnis-Meldungen
    for (MoveResult m : {MoveResult::Ok, MoveResult::OutOfRange, MoveResult::FixedCell,
                         MoveResult::RowConflict, MoveResult::ColumnConflict,
                         MoveResult::BlockConflict}) {
        ui.showMoveResult(m);
    }

    ui.showWin(name, 2);
    ui.showRanking({});
    ui.showRanking({{"Dieter", 0}, {"Ben", 1}, {name, 2}});
    return 0;
}