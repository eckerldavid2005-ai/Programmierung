// Modultest Ranking (Tobias Mooser)
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>

#include "../Ranking.h"

int main() {
    const std::string file = "test_ranking.txt";
    std::remove(file.c_str());

    // Fehlende Datei -> leer, load liefert false
    Ranking r;
    assert(!r.load(file));
    assert(r.getSorted().empty());

    // Sortierung nach Fehlern, Gleichstand: frueherer Eintrag vorn
    r.add("Anna", 3);
    r.add("Ben", 1);
    r.add("Clara", 3);
    r.add("Dieter", 0);
    auto s = r.getSorted();
    assert(s.size() == 4);
    assert(s[0].name == "Dieter");
    assert(s[1].name == "Ben");
    assert(s[2].name == "Anna");   // vor Clara (frueher eingetragen)
    assert(s[3].name == "Clara");

    // Semikolon im Namen wird beim Speichern ersetzt
    r.add("Eve;Evil", 2);
    assert(r.save(file));

    Ranking r2;
    assert(r2.load(file));
    auto s2 = r2.getSorted();
    assert(s2.size() == 5);
    assert(s2[0].name == "Dieter");
    assert(s2[2].name == "Eve Evil");
    // Reihenfolge fuer Gleichstand bleibt nach Neustart erhalten
    assert(s2[3].name == "Anna" && s2[4].name == "Clara");

    // Kaputte Zeilen werden uebersprungen
    {
        std::ofstream f(file);
        f << "Gut;2\nohne Trenner\nAbc;xyz\n\nNoch gut;1\n";
    }
    Ranking r3;
    assert(r3.load(file));
    auto s3 = r3.getSorted();
    assert(s3.size() == 2 && s3[0].name == "Noch gut");

    std::remove(file.c_str());
    std::cout << "Alle Ranking-Tests bestanden.\n";
    std::cout << "Enter druecken zum Beenden...";
    std::cin.get();
    return 0;
}