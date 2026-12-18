// SudokuUI.cpp  (Raylib-Version)
// Verantwortlicher Entwickler: Tobias Mooser
#include "SudokuUI.h"

#include <cmath>
#include <cstdio>

#include "raylib.h"

namespace {

// ---------- Layout ----------
const int WIN_W = 1000;
const int WIN_H = 700;
const int CELL = 60;
const int BOARD_X = 40;
const int BOARD_Y = 100;
const int BOARD_SIZE = 540;  // 9 * CELL
const int SIDE_X = 640;
const int SIDE_W = 320;

// ---------- Farben ----------
const Color COL_BG = {24, 28, 41, 255};
const Color COL_PANEL = {36, 42, 62, 255};
const Color COL_PANEL_DARK = {28, 33, 50, 255};
const Color COL_BOARD = {245, 246, 250, 255};
const Color COL_GRID_THIN = {190, 196, 212, 255};
const Color COL_GRID_THICK = {40, 46, 70, 255};
const Color COL_FIXED = {30, 34, 52, 255};
const Color COL_PLAYER = {35, 110, 220, 255};
const Color COL_SELECT = {255, 214, 102, 255};
const Color COL_HIGHLIGHT = {226, 232, 248, 255};
const Color COL_SAMENUM = {190, 215, 255, 255};
const Color COL_ERROR = {235, 87, 87, 255};
const Color COL_OK = {80, 200, 120, 255};
const Color COL_TEXT = {235, 238, 250, 255};
const Color COL_TEXT_DIM = {150, 158, 185, 255};
const Color COL_ACCENT = {110, 140, 255, 255};
const Color COL_GOLD = {255, 200, 60, 255};
const Color COL_SILVER = {200, 205, 215, 255};
const Color COL_BRONZE = {205, 127, 80, 255};

Rectangle makeRect(float x, float y, float w, float h) {
    Rectangle r;
    r.x = x;
    r.y = y;
    r.width = w;
    r.height = h;
    return r;
}

Rectangle quitButton() {
    return makeRect(static_cast<float>(SIDE_X + 20), 595.0f,
                    static_cast<float>(SIDE_W - 40), 40.0f);
}

// ---------- Hilfsfunktionen ----------
std::string trim(const std::string& s) {
    const char* ws = " \t\r\n";
    std::size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) {
        return "";
    }
    std::size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

std::string formatTime(double seconds) {
    int total = static_cast<int>(seconds);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d", total / 60, total % 60);
    return buf;
}

void drawTextCentered(const std::string& text, int centerX, int y, int size, Color color) {
    int w = MeasureText(text.c_str(), size);
    DrawText(text.c_str(), centerX - w / 2, y, size, color);
}

// Kuerzt Text mit "..." wenn er zu breit ist.
std::string fitText(const std::string& text, int size, int maxWidth) {
    if (MeasureText(text.c_str(), size) <= maxWidth) {
        return text;
    }
    std::string s = text;
    while (!s.empty() && MeasureText((s + "...").c_str(), size) > maxWidth) {
        s.pop_back();
    }
    return s + "...";
}

// Bricht Text an Wortgrenzen um.
std::vector<std::string> wrapText(const std::string& text, int size, int maxWidth) {
    std::vector<std::string> lines;
    std::string line;
    std::string word;
    const std::string padded = text + " ";
    for (char ch : padded) {
        if (ch == ' ') {
            if (word.empty()) {
                continue;
            }
            std::string candidate = line.empty() ? word : line + " " + word;
            if (line.empty() || MeasureText(candidate.c_str(), size) <= maxWidth) {
                line = candidate;
            } else {
                lines.push_back(line);
                line = word;
            }
            word.clear();
        } else {
            word += ch;
        }
    }
    if (!line.empty()) {
        lines.push_back(line);
    }
    return lines;
}

bool confirmPressed() {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
           IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}


// Liefert 1..9 für Zahlentasten, 0 für Leeren (Rücktaste, Entf, 0), -1 wenn nichts gedrückt wurde.
int pressedNumber() {
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_KP_0)) {
        return 0;
    }

    int character = GetCharPressed();
    if (character == '0') return 0;
    if (character >= '1' && character <= '9') {
        return character - '0';
    }

    for (int n = 1; n <= 9; ++n) {
        if (IsKeyPressed(KEY_KP_0 + n)) {
            return n;
        }
    }
    return -1;
}

void drawConfetti(double t) {
    static const Color palette[5] = {
        {255, 200, 60, 255}, {110, 140, 255, 255}, {80, 200, 120, 255},
        {235, 87, 87, 255},  {200, 120, 240, 255}};
    for (int i = 0; i < 90; ++i) {
        float x = std::fmod(i * 137.5f, static_cast<float>(WIN_W)) +
                  std::sin(static_cast<float>(t) * 2.0f + static_cast<float>(i)) * 14.0f;
        float y = std::fmod(static_cast<float>(t) * (70.0f + static_cast<float>(i % 7) * 28.0f) +
                                static_cast<float>(i) * 53.0f,
                            static_cast<float>(WIN_H));
        int s = 6 + i % 6;
        DrawRectangle(static_cast<int>(x), static_cast<int>(y), s, s, palette[i % 5]);
    }
}

}  // namespace

// ============================================================
// Konstruktor / Destruktor
// ============================================================
SudokuUI::SudokuUI()
    : playerName("Spieler"),
      errors(0),
      statusText("Waehle ein Feld und tippe eine Zahl von 1 bis 9."),
      statusKind(0),
      selRow(0),
      selCol(0),
      startTime(-1.0),
      lastRow(0),
      lastCol(0),
      flashRow(0),
      flashCol(0),
      flashTime(-10.0),
      closed(false) {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            cells[r][c] = 0;
            fixedCell[r][c] = false;
        }
    }
    InitWindow(WIN_W, WIN_H, "Sudoku");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);  // Esc soll nicht das Fenster schliessen, sondern das Spiel beenden
}

SudokuUI::~SudokuUI() {
    if (IsWindowReady()) {
        CloseWindow();
    }
}

// ============================================================
// Spielbildschirm
// ============================================================
void SudokuUI::drawGameScreen() const {
    const double now = GetTime();

    BeginDrawing();
    ClearBackground(COL_BG);

    // Titel
    DrawText("SUDOKU", BOARD_X, 22, 46, COL_TEXT);
    DrawText("Jede Zahl 1-9 nur einmal pro Zeile, Spalte und Block", BOARD_X + 200, 48, 14,
             COL_TEXT_DIM);

    // Spielfeld
    DrawRectangleRounded(makeRect(static_cast<float>(BOARD_X - 10), static_cast<float>(BOARD_Y - 10),
                                  static_cast<float>(BOARD_SIZE + 20),
                                  static_cast<float>(BOARD_SIZE + 20)),
                         0.02f, 8, COL_PANEL);
    DrawRectangle(BOARD_X, BOARD_Y, BOARD_SIZE, BOARD_SIZE, COL_BOARD);

    const double flashAge = now - flashTime;

    for (int r = 1; r <= 9; ++r) {
        for (int c = 1; c <= 9; ++c) {
            const int x = BOARD_X + (c - 1) * CELL;
            const int y = BOARD_Y + (r - 1) * CELL;

            Color bg = COL_BOARD;
            if (selRow > 0) {
                const bool sameBlock =
                    (r - 1) / 3 == (selRow - 1) / 3 && (c - 1) / 3 == (selCol - 1) / 3;
                if (r == selRow || c == selCol || sameBlock) {
                    bg = COL_HIGHLIGHT;
                }
                const int selValue = cells[selRow - 1][selCol - 1];
                if (selValue != 0 && cells[r - 1][c - 1] == selValue) {
                    bg = COL_SAMENUM;
                }
                if (r == selRow && c == selCol) {
                    bg = COL_SELECT;
                }
            }
            DrawRectangle(x, y, CELL, CELL, bg);

            // roter Blitz bei ungueltigem Zug
            if (flashAge < 1.2 && r == flashRow && c == flashCol) {
                float alpha = 0.85f * (1.0f - static_cast<float>(flashAge / 1.2));
                DrawRectangle(x, y, CELL, CELL, Fade(COL_ERROR, alpha));
            }

            const int value = cells[r - 1][c - 1];
            if (value != 0) {
                char text[2] = {static_cast<char>('0' + value), '\0'};
                const int size = 36;
                const int w = MeasureText(text, size);
                const int tx = x + (CELL - w) / 2;
                const int ty = y + (CELL - size) / 2 + 2;
                if (fixedCell[r - 1][c - 1]) {
                    DrawText(text, tx, ty, size, COL_FIXED);
                    DrawText(text, tx + 1, ty, size, COL_FIXED);  // fett wirkend
                } else {
                    DrawText(text, tx, ty, size, COL_PLAYER);
                }
            }
        }
    }

    // Gitterlinien
    for (int i = 0; i <= 9; ++i) {
        const int t = (i % 3 == 0) ? 3 : 1;
        const Color lc = (i % 3 == 0) ? COL_GRID_THICK : COL_GRID_THIN;
        DrawRectangle(BOARD_X + i * CELL - t / 2, BOARD_Y, t, BOARD_SIZE, lc);
        DrawRectangle(BOARD_X, BOARD_Y + i * CELL - t / 2, BOARD_SIZE, t, lc);
    }

    // Seitenleiste
    DrawRectangleRounded(makeRect(static_cast<float>(SIDE_X), 90.0f, static_cast<float>(SIDE_W), 560.0f),
                         0.04f, 8, COL_PANEL);
    const int px = SIDE_X + 20;
    const int innerW = SIDE_W - 40;

    DrawText("SPIELER", px, 108, 14, COL_TEXT_DIM);
    DrawText(fitText(playerName, 30, innerW).c_str(), px, 128, 30, COL_TEXT);

    DrawText("FEHLER", px, 182, 14, COL_TEXT_DIM);
    DrawText(TextFormat("%d", errors), px, 202, 48, errors == 0 ? COL_OK : COL_ERROR);

    DrawText("ZEIT", px + 150, 182, 14, COL_TEXT_DIM);
    const double elapsed = startTime >= 0.0 ? now - startTime : 0.0;
    DrawText(formatTime(elapsed).c_str(), px + 150, 202, 48, COL_TEXT);

    int filled = 0;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (cells[r][c] != 0) {
                ++filled;
            }
        }
    }
    DrawText(TextFormat("FORTSCHRITT  %d / 81", filled), px, 275, 14, COL_TEXT_DIM);
    DrawRectangleRounded(makeRect(static_cast<float>(px), 298.0f, static_cast<float>(innerW), 14.0f),
                         0.5f, 6, COL_PANEL_DARK);
    if (filled > 0) {
        DrawRectangleRounded(makeRect(static_cast<float>(px), 298.0f,
                                      static_cast<float>(innerW) * static_cast<float>(filled) / 81.0f,
                                      14.0f),
                             0.5f, 6, COL_ACCENT);
    }

    // Statusfeld
    DrawRectangleRounded(makeRect(static_cast<float>(px), 335.0f, static_cast<float>(innerW), 130.0f),
                         0.08f, 6, COL_PANEL_DARK);
    Color statusColor = COL_TEXT;
    if (statusKind == 1) {
        statusColor = COL_OK;
    } else if (statusKind == 2) {
        statusColor = COL_ERROR;
    }
    const std::vector<std::string> lines = wrapText(statusText, 18, innerW - 24);
    for (std::size_t i = 0; i < lines.size() && i < 4; ++i) {
        DrawText(lines[i].c_str(), px + 12, 350 + static_cast<int>(i) * 26, 18, statusColor);
    }

    // Bedienung
    DrawText("BEDIENUNG", px, 485, 14, COL_TEXT_DIM);
    DrawText("Klick / Pfeiltasten: Feld waehlen", px, 508, 14, COL_TEXT);
    DrawText("1-9: Zahl eintragen", px, 528, 14, COL_TEXT);
    DrawText("Esc: Spiel beenden", px, 548, 14, COL_TEXT);

    // Beenden-Button
    const Rectangle btn = quitButton();
    const bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
    DrawRectangleRounded(btn, 0.3f, 8, hover ? COL_ERROR : COL_PANEL_DARK);
    drawTextCentered("Spiel beenden", static_cast<int>(btn.x + btn.width / 2),
                     static_cast<int>(btn.y) + 12, 18, COL_TEXT);

    DrawText("Oberflaeche: Tobias Mooser", BOARD_X, 665, 14, COL_TEXT_DIM);

    EndDrawing();
}

// ============================================================
// oeffentliche Funktionen
// ============================================================
void SudokuUI::showBoard(const SudokuBoard& board) const {
    for (int r = 1; r <= 9; ++r) {
        for (int c = 1; c <= 9; ++c) {
            cells[r - 1][c - 1] = board.getCell(r, c);
            fixedCell[r - 1][c - 1] = board.isFixed(r, c);
        }
    }
    if (startTime < 0.0 && IsWindowReady()) {
        startTime = GetTime();
    }
}

std::string SudokuUI::askPlayerName() const {
    std::string name;
    std::string hint = "Gib deinen Namen ein und druecke Enter";
    bool hintIsError = false;

    while (!closed) {
        if (WindowShouldClose()) {
            closed = true;
            break;
        }

        int cp = GetCharPressed();
        while (cp > 0) {
            if (cp >= 32 && cp <= 126 && name.size() < 16) {
                name += static_cast<char>(cp);
            }
            cp = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !name.empty()) {
            name.pop_back();
        }

        const Rectangle btn = makeRect(static_cast<float>(WIN_W / 2 - 110), 440.0f, 220.0f, 54.0f);
        const bool clicked =
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), btn);
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) || clicked) {
            const std::string t = trim(name);
            if (!t.empty()) {
                playerName = t;
                startTime = GetTime();
                return t;
            }
            hint = "Der Name darf nicht leer sein.";
            hintIsError = true;
        }

        BeginDrawing();
        ClearBackground(COL_BG);
        drawTextCentered("SUDOKU", WIN_W / 2, 110, 110, COL_TEXT);
        drawTextCentered("Willkommen! Wie heisst du?", WIN_W / 2, 250, 24, COL_TEXT_DIM);

        const Rectangle box = makeRect(static_cast<float>(WIN_W / 2 - 240), 310.0f, 480.0f, 64.0f);
        DrawRectangleRounded(box, 0.2f, 8, COL_PANEL);
        DrawRectangleLines(static_cast<int>(box.x), static_cast<int>(box.y),
                           static_cast<int>(box.width), static_cast<int>(box.height), COL_ACCENT);
        std::string shown = name;
        if (static_cast<int>(GetTime() * 2.0) % 2 == 0) {
            shown += "_";
        }
        DrawText(shown.c_str(), static_cast<int>(box.x) + 20, static_cast<int>(box.y) + 16, 32, COL_TEXT);

        drawTextCentered(hint, WIN_W / 2, 395, 18, hintIsError ? COL_ERROR : COL_TEXT_DIM);

        const bool hover = CheckCollisionPointRec(GetMousePosition(), btn);
        DrawRectangleRounded(btn, 0.3f, 8, hover ? COL_ACCENT : COL_PANEL);
        drawTextCentered("Spiel starten", static_cast<int>(btn.x + btn.width / 2),
                         static_cast<int>(btn.y) + 15, 24, COL_TEXT);
        EndDrawing();
    }
    return "Spieler";
}

// ----------------------------------------------------------------------------
// askDifficulty: Schwierigkeitsgrad waehlen (Button anklicken oder Taste 1, 2, 3)
// ----------------------------------------------------------------------------
Difficulty SudokuUI::askDifficulty() const {
// Drei Buttons untereinander. Ein Rectangle ist {x, y, Breite, Hoehe} in Pixeln.
Rectangle buttons[3] = {{300, 250, 200, 60}, {300, 330, 200, 60}, {300, 410, 200,
60}};
const char* names[3] = {"1 - Leicht", "2 - Mittel", "3 - Schwer"};
Difficulty levels[3] = {Difficulty::Easy, Difficulty::Medium, Difficulty::Hard};
while (!WindowShouldClose()) {
Vector2 mouse = GetMousePosition();
// Pruefen, ob ein Button angeklickt oder die passende Zifferntaste gedrueckt wurde
for (int i = 0; i < 3; ++i) {
bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
CheckCollisionPointRec(mouse, buttons[i]);
bool keyPressed = IsKeyPressed(KEY_ONE + i) || IsKeyPressed(KEY_KP_1
+ i);
if (clicked || keyPressed) {
return levels[i];
}
}
// Bildschirm zeichnen
BeginDrawing();
ClearBackground(RAYWHITE);
DrawText("Schwierigkeit waehlen", 230, 150, 40, BLACK);
for (int i = 0; i < 3; ++i) {
bool hover = CheckCollisionPointRec(mouse, buttons[i]); // Maus ueber dem Button?
DrawRectangleRec(buttons[i], hover ? SKYBLUE : LIGHTGRAY);
DrawRectangleLines(static_cast<int>(buttons[i].x),
static_cast<int>(buttons[i].y),
static_cast<int>(buttons[i].width),
static_cast<int>(buttons[i].height), GRAY);
DrawText(names[i], static_cast<int>(buttons[i].x) + 40,
static_cast<int>(buttons[i].y) + 18, 26, BLACK);
}
EndDrawing();
}
return Difficulty::Medium; // Fenster wurde geschlossen: Standardwert
}

bool SudokuUI::readMove(int& row, int& col, int& number) {
    while (!closed) {
        if (WindowShouldClose()) {
            closed = true;
            break;
        }
        if (IsKeyPressed(KEY_ESCAPE)) {
            return false;
        }

        // Maus
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            const Vector2 m = GetMousePosition();
            const Rectangle boardRect = makeRect(static_cast<float>(BOARD_X), static_cast<float>(BOARD_Y),
                                                 static_cast<float>(BOARD_SIZE),
                                                 static_cast<float>(BOARD_SIZE));
            if (CheckCollisionPointRec(m, boardRect)) {
                selCol = static_cast<int>((m.x - BOARD_X) / CELL) + 1;
                selRow = static_cast<int>((m.y - BOARD_Y) / CELL) + 1;
                if (selCol < 1) selCol = 1;
                if (selCol > 9) selCol = 9;
                if (selRow < 1) selRow = 1;
                if (selRow > 9) selRow = 9;
            } else if (CheckCollisionPointRec(m, quitButton())) {
                return false;
            }
        }

        // Pfeiltasten
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_LEFT) ||
            IsKeyPressed(KEY_RIGHT)) {
            if (selRow == 0) {
                selRow = 1;
                selCol = 1;
            } else {
                if (IsKeyPressed(KEY_UP) && selRow > 1) --selRow;
                if (IsKeyPressed(KEY_DOWN) && selRow < 9) ++selRow;
                if (IsKeyPressed(KEY_LEFT) && selCol > 1) --selCol;
                if (IsKeyPressed(KEY_RIGHT) && selCol < 9) ++selCol;
            }
        }

        // Zahl eingeben
        const int n = pressedNumber();
        if (n != -1) {
            if (selRow == 0) {
                statusText = "Bitte zuerst ein Feld anklicken.";
                statusKind = 2;
            } else {
                row = selRow;
                col = selCol;
                number = n;
                lastRow = row;
                lastCol = col;
                return true;
            }
        }

        drawGameScreen();
    }
    return false;
}

void SudokuUI::showMoveResult(MoveResult result) const {
    statusKind = 2;
    switch (result) {
        case MoveResult::Ok:
            statusText = "Zug eingetragen.";
            statusKind = 1;
            return;
        case MoveResult::OutOfRange:
            statusText = "Ungueltig: Zeile, Spalte und Zahl muessen zwischen 1 und 9 liegen.";
            break;
        case MoveResult::FixedCell:
            statusText = "Ungueltig: Dieses Feld ist vorgegeben und kann nicht geaendert werden.";
            break;
        case MoveResult::RowConflict:
            statusText = "Ungueltig: Die Zahl kommt in dieser Zeile bereits vor.";
            break;
        case MoveResult::ColumnConflict:
            statusText = "Ungueltig: Die Zahl kommt in dieser Spalte bereits vor.";
            break;
        case MoveResult::BlockConflict:
            statusText = "Ungueltig: Die Zahl kommt in diesem 3x3-Block bereits vor.";
            break;
    }
    ++errors;
    if (lastRow > 0 && IsWindowReady()) {
        flashRow = lastRow;
        flashCol = lastCol;
        flashTime = GetTime();
    }
}

void SudokuUI::showMessage(const std::string& text) const {
    statusText = text;
    statusKind = 0;
}

void SudokuUI::setErrorCount(int count) const {
    errors = count;
}

void SudokuUI::showWin(const std::string& name, int errorCount) const {
    errors = errorCount;
    const double elapsed = startTime >= 0.0 ? GetTime() - startTime : 0.0;
    const double t0 = GetTime();

    while (!closed) {
        if (WindowShouldClose()) {
            closed = true;
            break;
        }
        const double t = GetTime();
        if (t - t0 > 0.5 && confirmPressed()) {
            break;
        }

        BeginDrawing();
        ClearBackground(COL_BG);
        drawConfetti(t);

        drawTextCentered("GESCHAFFT!", WIN_W / 2, 120, 96, COL_GOLD);
        drawTextCentered("Glueckwunsch, " + fitText(name, 32, 600) + "!", WIN_W / 2, 240, 32, COL_TEXT);

        DrawRectangleRounded(makeRect(static_cast<float>(WIN_W / 2 - 220), 310.0f, 440.0f, 150.0f),
                             0.08f, 8, COL_PANEL);
        DrawText("FEHLER", WIN_W / 2 - 180, 330, 16, COL_TEXT_DIM);
        DrawText(TextFormat("%d", errorCount), WIN_W / 2 - 180, 360, 64,
                 errorCount == 0 ? COL_OK : COL_ERROR);
        DrawText("ZEIT", WIN_W / 2 + 40, 330, 16, COL_TEXT_DIM);
        DrawText(formatTime(elapsed).c_str(), WIN_W / 2 + 40, 360, 64, COL_TEXT);

        if (errorCount == 0) {
            drawTextCentered("Perfekt - kein einziger Fehler!", WIN_W / 2, 490, 22, COL_OK);
        }
        if (static_cast<int>(t * 2.0) % 2 == 0) {
            drawTextCentered("Enter oder Klick: weiter", WIN_W / 2, 600, 20, COL_TEXT_DIM);
        }
        EndDrawing();
    }
}

void SudokuUI::showRanking(const std::vector<RankingEntry>& entries) const {
    // eigenen Eintrag in der Liste markieren (erster Treffer mit Name + Fehlerzahl)
    int highlight = -1;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].name == playerName && entries[i].errors == errors) {
            highlight = static_cast<int>(i);
            break;
        }
    }

    const double t0 = GetTime();
    while (!closed) {
        if (WindowShouldClose()) {
            closed = true;
            break;
        }
        const double t = GetTime();
        if (t - t0 > 0.4 && confirmPressed()) {
            break;
        }

        BeginDrawing();
        ClearBackground(COL_BG);
        drawTextCentered("RANGLISTE", WIN_W / 2, 35, 64, COL_TEXT);
        drawTextCentered("weniger Fehler = besserer Platz", WIN_W / 2, 105, 18, COL_TEXT_DIM);

        if (entries.empty()) {
            drawTextCentered("Noch keine Eintraege.", WIN_W / 2, 300, 28, COL_TEXT_DIM);
        } else {
            DrawText("PLATZ", 220, 150, 14, COL_TEXT_DIM);
            DrawText("NAME", 330, 150, 14, COL_TEXT_DIM);
            DrawText("FEHLER", 700, 150, 14, COL_TEXT_DIM);

            const int shownCount = entries.size() < 10 ? static_cast<int>(entries.size()) : 10;
            for (int i = 0; i < shownCount; ++i) {
                const int y = 175 + i * 42;
                const Color rowColor = (i == highlight) ? COL_ACCENT : (i % 2 == 0 ? COL_PANEL : COL_PANEL_DARK);
                DrawRectangleRounded(makeRect(200.0f, static_cast<float>(y), 600.0f, 36.0f), 0.3f, 6, rowColor);

                Color rankColor = COL_TEXT;
                if (i == 0) rankColor = COL_GOLD;
                else if (i == 1) rankColor = COL_SILVER;
                else if (i == 2) rankColor = COL_BRONZE;

                DrawText(TextFormat("%d.", i + 1), 225, y + 7, 22, rankColor);
                DrawText(fitText(entries[static_cast<std::size_t>(i)].name, 22, 330).c_str(), 330, y + 7, 22,
                         COL_TEXT);
                DrawText(TextFormat("%d", entries[static_cast<std::size_t>(i)].errors), 705, y + 7, 22, COL_TEXT);
            }
        }

        if (static_cast<int>(t * 2.0) % 2 == 0) {
            drawTextCentered("Enter oder Klick: weiter", WIN_W / 2, 640, 20, COL_TEXT_DIM);
        }
        EndDrawing();
    }
}