// Ranking.h
// Verantwortlicher Entwickler: Tobias Mooser
//
// Verwaltet die Rangliste: Ergebnisse speichern, nach Fehlern sortieren,
// in Datei schreiben und aus Datei laden. Haengt von keinem anderen Modul ab.
#pragma once

#include <string>
#include <vector>

#include "Types.h"

class Ranking {
public:
    // Fuegt ein Ergebnis hinzu.
    void add(const std::string& name, int errors);

    // Sortierte Liste: weniger Fehler = besserer Platz,
    // bei Gleichstand steht der fruehere Eintrag vorn.
    std::vector<RankingEntry> getSorted() const;

    // Laedt aus Textdatei (eine Zeile pro Eintrag: Name;Fehler).
    // Fehlt die Datei, bleibt die Rangliste leer und false wird zurueckgegeben.
    bool load(const std::string& filename);

    // Speichert in Textdatei. Semikolons im Namen werden durch Leerzeichen ersetzt.
    bool save(const std::string& filename) const;

private:
    std::vector<RankingEntry> entries;  // in Einfuegereihenfolge
};