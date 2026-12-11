// Ranking.cpp
// Verantwortlicher Entwickler: Tobias Mooser
#include "Ranking.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

namespace {

// Semikolons und Zeilenumbrueche im Namen durch Leerzeichen ersetzen.
std::string sanitizeName(std::string name) {
    for (char& c : name) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return name;
}

}  // namespace

void Ranking::add(const std::string& name, int errors) {
    entries.push_back(RankingEntry{name, errors});
}

std::vector<RankingEntry> Ranking::getSorted() const {
    std::vector<RankingEntry> sorted = entries;
    // stable_sort: bei gleicher Fehleranzahl bleibt der fruehere Eintrag vorn.
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const RankingEntry& a, const RankingEntry& b) {
                         return a.errors < b.errors;
                     });
    return sorted;
}

bool Ranking::load(const std::string& filename) {
    entries.clear();

    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;  // Datei fehlt -> Rangliste bleibt leer
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        // Format: Name;Fehler  (Trennung am letzten Semikolon)
        std::size_t pos = line.rfind(';');
        if (pos == std::string::npos) {
            continue;  // kaputte Zeile ueberspringen
        }

        std::string name = line.substr(0, pos);
        std::string errorText = line.substr(pos + 1);

        try {
            std::size_t used = 0;
            int errors = std::stoi(errorText, &used);
            if (used != errorText.size() || errors < 0) {
                continue;
            }
            entries.push_back(RankingEntry{name, errors});
        } catch (const std::exception&) {
            continue;  // keine Zahl -> Zeile ueberspringen
        }
    }
    return true;
}

bool Ranking::save(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    // In Einfuegereihenfolge speichern, damit der Gleichstand-Vorrang
    // auch nach einem Neustart erhalten bleibt.
    for (const RankingEntry& entry : entries) {
        file << sanitizeName(entry.name) << ';' << entry.errors << '\n';
    }
    return static_cast<bool>(file);
}