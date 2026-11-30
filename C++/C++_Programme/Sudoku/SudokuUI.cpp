#include "SudokuUI.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

// Entfernt Leerzeichen und Tabs am Anfang und Ende.
std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

}  // namespace

void SudokuUI::showBoard(const SudokuBoard& board) const {
    const std::string line = "   +-------+-------+-------+\n";

    std::cout << "\n     1 2 3   4 5 6   7 8 9\n";
    std::cout << line;
    for (int row = 1; row <= 9; ++row) {
        std::cout << " " << row << " |";
        for (int col = 1; col <= 9; ++col) {
            const int value = board.getCell(row, col);
            std::cout << ' ' << (value == 0 ? '.' : static_cast<char>('0' + value));
            if (col % 3 == 0) {
                std::cout << " |";
            }
        }
        std::cout << '\n';
        if (row % 3 == 0) {
            std::cout << line;
        }
    }
    std::cout << std::endl;
}

std::string SudokuUI::askPlayerName() const {
    while (true) {
        std::cout << "Bitte gib deinen Namen ein: ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            return "Spieler";  // Eingabe wurde beendet
        }
        input = trim(input);
        if (!input.empty()) {
            return input;
        }
        std::cout << "Der Name darf nicht leer sein.\n";
    }
}

bool SudokuUI::readMove(int& row, int& col, int& number) {
    while (true) {
        std::cout << "Zug eingeben (Zeile Spalte Zahl, z. B. 3 4 7) oder q zum Beenden: ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            return false;  // Eingabe wurde beendet
        }
        input = trim(input);
        if (input == "q" || input == "Q") {
            return false;
        }

        std::istringstream stream(input);
        int r = 0;
        int c = 0;
        int n = 0;
        std::string rest;
        if (stream >> r >> c >> n && !(stream >> rest)) {
            row = r;
            col = c;
            number = n;
            return true;
        }
        std::cout << "Eingabe nicht lesbar. Bitte genau drei Zahlen eingeben, z. B. 3 4 7.\n";
    }
}

void SudokuUI::showMoveResult(MoveResult result) const {
    switch (result) {
        case MoveResult::Ok:
            std::cout << "Zahl eingetragen.\n";
            break;
        case MoveResult::OutOfRange:
            std::cout << "Fehler: Zeile, Spalte und Zahl muessen zwischen 1 und 9 liegen.\n";
            break;
        case MoveResult::FixedCell:
            std::cout << "Fehler: Dieses Feld ist vorgegeben und kann nicht geaendert werden.\n";
            break;
        case MoveResult::RowConflict:
            std::cout << "Fehler: Diese Zahl kommt bereits in der Zeile vor.\n";
            break;
        case MoveResult::ColumnConflict:
            std::cout << "Fehler: Diese Zahl kommt bereits in der Spalte vor.\n";
            break;
        case MoveResult::BlockConflict:
            std::cout << "Fehler: Diese Zahl kommt bereits im 3x3-Block vor.\n";
            break;
    }
}

void SudokuUI::showMessage(const std::string& text) const {
    std::cout << text << '\n';
}

void SudokuUI::showWin(const std::string& name, int errors) const {
    std::cout << "\n*** Glueckwunsch, " << name << "! Das Sudoku ist geloest. ***\n";
    std::cout << "Fehler: " << errors << "\n";
}

void SudokuUI::showRanking(const std::vector<RankingEntry>& entries) const {
    std::cout << "\n=== Rangliste (weniger Fehler = besserer Platz) ===\n";
    if (entries.empty()) {
        std::cout << "Noch keine Eintraege.\n";
        return;
    }
    std::cout << std::left << std::setw(7) << "Platz" << std::setw(24) << "Name" << "Fehler\n";
    for (std::size_t i = 0; i < entries.size(); ++i) {
        std::cout << std::left << std::setw(7) << (i + 1) << std::setw(24) << entries[i].name
                  << entries[i].errors << '\n';
    }
}