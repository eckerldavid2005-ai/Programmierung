#ifndef RANKING_H
#define RANKING_H

#include <string>
#include <vector>

#include "Types.h"

// Verwaltet die Rangliste: Ergebnisse speichern, sortieren, aus Datei laden und in Datei schreiben.
// Dateiformat: eine Zeile pro Eintrag, "Name;Fehler".
class Ranking {
public:
    // Fügt ein Ergebnis hinzu. Semikolons und Zeilenumbrüche im Namen werden durch Leerzeichen ersetzt.
    void add(const std::string& name, int errors);

    // Liefert alle Einträge sortiert: weniger Fehler zuerst, bei Gleichstand der frühere Eintrag.
    std::vector<RankingEntry> getSorted() const;

    // Ersetzt die Rangliste durch den Inhalt der Datei.
    // Rückgabe false, wenn die Datei nicht geöffnet werden kann (die Rangliste ist dann leer).
    bool load(const std::string& filename);

    // Schreibt die Rangliste in die Datei. Rückgabe false bei einem Schreibfehler.
    bool save(const std::string& filename) const;

private:
    std::vector<RankingEntry> entries;  // in der Reihenfolge des Hinzufügens
};

#endif