#include "Ranking.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

void Ranking::add(const std::string& name, int errors) {
    RankingEntry entry;
    entry.name = name;
    entry.errors = errors;
    std::replace(entry.name.begin(), entry.name.end(), ';', ' ');
    std::replace(entry.name.begin(), entry.name.end(), '\n', ' ');
    std::replace(entry.name.begin(), entry.name.end(), '\r', ' ');
    entries.push_back(entry);
}

std::vector<RankingEntry> Ranking::getSorted() const {
    std::vector<RankingEntry> sorted = entries;
    // stable_sort behält bei Gleichstand die Reihenfolge des Hinzufügens bei.
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const RankingEntry& a, const RankingEntry& b) { return a.errors < b.errors; });
    return sorted;
}

bool Ranking::load(const std::string& filename) {
    entries.clear();

    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        const std::size_t separator = line.rfind(';');
        if (separator == std::string::npos) {
            continue;  // ungültige Zeile überspringen
        }
        try {
            RankingEntry entry;
            entry.name = line.substr(0, separator);
            entry.errors = std::stoi(line.substr(separator + 1));
            entries.push_back(entry);
        } catch (const std::exception&) {
            continue;  // Fehleranzahl nicht lesbar, Zeile überspringen
        }
    }
    return true;
}

bool Ranking::save(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        return false;
    }
    for (const RankingEntry& entry : entries) {
        file << entry.name << ';' << entry.errors << '\n';
    }
    return static_cast<bool>(file);
}