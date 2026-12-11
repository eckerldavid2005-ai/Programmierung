// Types.h (gemeinsam, nur Datentypen)
#pragma once

#include <string>

enum class MoveResult {
    Ok,
    OutOfRange,
    FixedCell,
    RowConflict,
    ColumnConflict,
    BlockConflict
};

struct RankingEntry {
    std::string name;
    int errors;
};