#ifndef TYPES_H
#define TYPES_H

#include <string>

// Gemeinsame Datentypen aller Module

// Ergebnis eines Spielzugs. Alles außer Ok zählt im Spiel als Fehler.
enum class MoveResult 
{
    Ok,              // Zug war gültig und wurde eingetragen
    OutOfRange,      // Zeile, Spalte oder Zahl liegt nicht zwischen 1 und 9
    FixedCell,       // Das Feld ist vorgegeben und darf nicht geändert werden
    RowConflict,     // Die Zahl kommt bereits in der Zeile vor
    ColumnConflict,  // Die Zahl kommt bereits in der Spalte vor
    BlockConflict    // Die Zahl kommt bereits im 3x3-Block vor
};

// Schwirigkeitsgrad des Spiels
enum class Difficulty 
{ 
    Easy, 
    Medium, 
    Hard 
};

// Ein Eintrag der Rangliste.
struct RankingEntry {
    std::string name;
    int errors;
};

#endif