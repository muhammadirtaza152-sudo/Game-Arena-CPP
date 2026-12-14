

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

// ============================================================
// 1. SETTINGS
// ============================================================
constexpr int COLS = 10, ROWS = 20, CELL = 30;        // board ke columns, rows, aur ek block ke pixels
constexpr int BOARD_X = 20, BOARD_Y = 20;             // board ki window me position
constexpr int PANEL_X = BOARD_X + COLS * CELL + 30;   // right side ka panel jahan main game chal raha hai
constexpr int NEXT_Y = 310;                           // "NEXT" dabbe ki y position
constexpr int WIDTH = PANEL_X + 210;                  // window ki width (board + panel)
constexpr int HEIGHT = BOARD_Y * 2 + ROWS * CELL;     // window ki height (board + upar neeche ke gap)
constexpr int FPS = 60;

// ---- Hard mode ke rules ----
constexpr int LINES_PER_LEVEL = 5;                    // har 5 lines par level up
constexpr int START_GARBAGE_ROWS = 4;                 // shuru me neeche 4 ganda rows
constexpr int START_INTERVAL = 400;                   // level 1: piece har 400 ms me ek step girta hai
constexpr int MIN_INTERVAL = 60;                      // isse tez nahi hoga
constexpr int SPEEDUP_PER_LEVEL = 35;                 // har level par 35 ms kam
constexpr int SOFT_DROP_INTERVAL = 45;                // Down key dabane par speed
constexpr int DAS_DELAY = 160, DAS_REPEAT = 55;       // Left/Right ka auto repeat (ms)

const int LINE_POINTS[5] = { 0, 100, 300, 500, 800 }; // 1 line = 100, 2 lines = 300, 3 lines = 500, 4 lines = 800
const char* const LINE_NAMES[5] = { "", "SINGLE", "DOUBLE", "TRIPLE", "TETRIS!" };
const char* const RULES[4] = { "Starts with 4 garbage rows", "Speed increases every 5 lines",
                               "New garbage rows keep rising", "No ghost piece - aim carefully!" };
const char* const HELP[4] = { "Left/Right  move", "Up / X  rotate   Z  back",
                              "Down  soft   Space  drop", "P / Esc  pause" };

// ---- Colours: 0 = khaali, 1-7 = pieces, 8 = garbage ----
const sf::Color COLORS[9] = {
    sf::Color(20, 20, 32),      // 0 khaali
    sf::Color(0, 230, 230),     // 1 I
    sf::Color(240, 220, 0),     // 2 O
    sf::Color(170, 60, 220),    // 3 T
    sf::Color(60, 210, 60),     // 4 S
    sf::Color(230, 50, 50),     // 5 Z
    sf::Color(60, 90, 240),     // 6 J
    sf::Color(255, 150, 30),    // 7 L
    sf::Color(115, 115, 125)    // 8 garbage
};

// ---- 7 tetrominoes (1 = block, 0 = khaali) ----
using Matrix = std::vector<std::vector<int>>;
const std::array<Matrix, 8> SHAPES = { {  // array of 8 matrices, 0th index unused   
    Matrix{},                                                                // 0 (use nahi hota)
    Matrix{ { 0, 0, 0, 0 },{ 1, 1, 1, 1 },{ 0, 0, 0, 0 },{ 0, 0, 0, 0 } },   // 1 I
    Matrix{ { 1, 1 },{ 1, 1 } },                                             // 2 O
    Matrix{ { 0, 1, 0 },{ 1, 1, 1 },{ 0, 0, 0 } },                           // 3 T
    Matrix{ { 0, 1, 1 },{ 1, 1, 0 },{ 0, 0, 0 } },                           // 4 S
    Matrix{ { 1, 1, 0 },{ 0, 1, 1 },{ 0, 0, 0 } },                           // 5 Z
    Matrix{ { 1, 0, 0 },{ 1, 1, 1 },{ 0, 0, 0 } },                           // 6 J
    Matrix{ { 0, 0, 1 },{ 1, 1, 1 },{ 0, 0, 0 } }                            // 7 L
} };

// rotate karte samay jagah na mile to in offsets ko try karte hain (wall kick)
const int KICKS[9][2] = { { 0, 0 },{ -1, 0 },{ 1, 0 },{ -2, 0 },{ 2, 0 },
                          { 0, -1 },{ 0, -2 },{ -1, -1 },{ 1, -1 } };

// ---- random number generator ----
std::mt19937 rng{ std::random_device{}() };
int randInt(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }

// 2. GAME LOGIC

struct Piece {
    int kind = 1;
    Matrix shape;
	int x = 0, y = 0; // piece ki top-left corner ki board me position

    Piece() {}
	explicit Piece(int k) : kind(k), shape(SHAPES[k]) {    // spawn karte samay piece ko board ke beech me rakho
		x = COLS / 2 - static_cast<int>(shape[0].size()) / 2;  // center me rakho
        y = (k == 1) ? -1 : 0;     // I piece ki pehli row khaali hoti hai
    }
};

using Row = std::array<int, COLS>;

struct Game {
    std::array<Row, ROWS> board{}; // 
	Piece current; // abhi chal raha piece
	int nextKind = 1; // agla piece ka kind (1-7)
    int score = 0, lines = 0, sinceGarbage = 0;
    int playMs = 0, fallTimer = 0, messageMs = 0;
    bool over = false;
    std::string message;

    Game() { reset(); }

    void reset() {
        for (auto& row : board) row.fill(0);
        for (int i = 0; i < START_GARBAGE_ROWS; ++i) pushGarbageRow();   // hard mode: shuru me garbage
        score = lines = sinceGarbage = 0;
        playMs = fallTimer = messageMs = 0;
        over = false;
        message.clear();
        nextKind = randInt(1, 7);
        spawn();
    }

    // ---- computed values ----                                                                                      // Level	                 1	2	3	5	10	12 aur upar
    int level() const { return 1 + lines / LINES_PER_LEVEL; }
    int fallInterval() const { return std::max(MIN_INTERVAL, START_INTERVAL - (level() - 1) * SPEEDUP_PER_LEVEL); }   // girne ka interval (ms)	400	365	330	260	85	60
    int garbageEvery() const { return std::max(6, 12 - level() / 2); }   // level badhne par ganda row jaldi aati hai //                         12	11	11	10	7	6

    // ---- ganda rows ----
    static Row garbageRow() {
        Row row;
        row.fill(8);
        row[randInt(0, COLS - 1)] = 0;      // ek jagah hole chhodo
        return row;
    }

    // saari rows ek upar khiskao aur neeche nayi ganda row jodo
    void pushGarbageRow() {
        for (int r = 0; r < ROWS - 1; ++r) board[r] = board[r + 1];
        board[ROWS - 1] = garbageRow();
    }

    void riseGarbage() {
        bool topUsed = std::any_of(board[0].begin(), board[0].end(), [](int v) { return v != 0; });
        if (topUsed) { over = true; return; }    // upar wali row me block tha = bahar dhakela gaya
        pushGarbageRow();
    }

    // ---- kya shape (x, y) par bina takraye rakha ja sakta hai? ----
    bool valid(const Matrix& shape, int x, int y) const {
        for (size_t r = 0; r < shape.size(); ++r)
            for (size_t c = 0; c < shape[r].size(); ++c) {
                if (!shape[r][c]) continue;
                int nx = x + static_cast<int>(c), ny = y + static_cast<int>(r);
                if (nx < 0 || nx >= COLS || ny >= ROWS) return false;   // deewar ya zameen
                if (ny >= 0 && board[ny][nx]) return false;             // dusra block
            }
        return true;
    }

    void spawn() {
        current = Piece(nextKind);
        nextKind = randInt(1, 7);           // pure random (bag nahi) = hard
        if (!valid(current.shape, current.x, current.y)) over = true;
    }

    // ---- player actions ----
    bool move(int dx, int dy) {
        if (!valid(current.shape, current.x + dx, current.y + dy)) return false;
        current.x += dx;
        current.y += dy;
        return true;
    }

    void rotate(bool clockwise) {
        if (current.kind == 2) return;      // O piece rotate nahi hota
        const int n = static_cast<int>(current.shape.size());
        Matrix rotated(n, std::vector<int>(n, 0));
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c)
                rotated[r][c] = clockwise ? current.shape[n - 1 - c][r] : current.shape[c][n - 1 - r];
        for (const auto& k : KICKS)
            if (valid(rotated, current.x + k[0], current.y + k[1])) {
                current.shape = rotated;
                current.x += k[0];
                current.y += k[1];
                return;
            }
    }

    void hardDrop() {
        int dist = 0;
        while (move(0, 1)) ++dist;
        score += dist * 2;
        lock();
    }

    // ---- piece jamana, lines saaf karna ----
    void lock() {
        for (size_t r = 0; r < current.shape.size(); ++r)
            for (size_t c = 0; c < current.shape[r].size(); ++c) {
                if (!current.shape[r][c]) continue;
                int y = current.y + static_cast<int>(r), x = current.x + static_cast<int>(c);
                if (y < 0) { over = true; return; }     // board ke upar jam gaya = game over
                board[y][x] = current.kind;
            }

        int cleared = clearLines();
        if (cleared > 0) {
            score += LINE_POINTS[cleared] * level();    // purana level
            lines += cleared;
            message = LINE_NAMES[cleared];
            messageMs = 900;
        }
        if (++sinceGarbage >= garbageEvery()) {
            sinceGarbage = 0;
            riseGarbage();
        }
        if (!over) spawn();
    }

    // bhari rows hatao, baaki rows neeche khiskao, upar khaali rows
    int clearLines() {
        int writeRow = ROWS - 1, cleared = 0;
        for (int r = ROWS - 1; r >= 0; --r) {
            bool full = std::all_of(board[r].begin(), board[r].end(), [](int v) { return v != 0; });
            if (full) { ++cleared; continue; }
            if (writeRow != r) board[writeRow] = board[r];
            --writeRow;
        }
        for (int r = writeRow; r >= 0; --r) board[r].fill(0);
        return cleared;
    }

    // ---- har frame par ----
    void update(int dt, bool softDrop) {
        playMs += dt;
        if (messageMs > 0) messageMs -= dt;
        fallTimer += dt;
        int interval = softDrop ? std::min(fallInterval(), SOFT_DROP_INTERVAL) : fallInterval();
        if (fallTimer < interval) return;
        fallTimer = 0;
        if (move(0, 1)) { if (softDrop) score += 1; }
        else lock();                        // neeche jagah nahi = piece jam gaya
    }
};

// ============================================================
// 3. FONT (SFML ko text ke liye .ttf file chahiye)
// ============================================================
bool loadFont(sf::Font& font) {
    for (const char* p : { "font.ttf", "arial.ttf",                                // game ke folder me
                           "C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/segoeui.ttf",
                           "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                           "/usr/share/fonts/TTF/DejaVuSans.ttf",
                           "/Library/Fonts/Arial.ttf", "/System/Library/Fonts/Supplemental/Arial.ttf" })
        if (font.openFromFile(p)) return true;
    return false;
}

// ============================================================
// 4. DRAWING
// ============================================================
void drawText(sf::RenderWindow& win, const sf::Font& font, const std::string& s,
    unsigned size, sf::Color color, float x, float y, bool center = false) {
    sf::Text t(font, s, size);
    t.setFillColor(color);
    if (center) {
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({ b.position.x + b.size.x / 2.f, 0.f });
    }
    t.setPosition({ std::floor(x), std::floor(y) });
    win.draw(t);
}

void drawCell(sf::RenderWindow& win, float px, float py, int id, float size = CELL) {
    const sf::Color& c = COLORS[id];
    auto lighter = [](std::uint8_t v) { return static_cast<std::uint8_t>(std::min(255, v + 70)); };
    sf::RectangleShape r(sf::Vector2f(size, size));
    r.setPosition({ px, py });
    r.setFillColor(c);
    r.setOutlineThickness(-2.f);       // negative = border andar ki taraf
    r.setOutlineColor(sf::Color(lighter(c.r), lighter(c.g), lighter(c.b)));
    win.draw(r);
}

void drawBoard(sf::RenderWindow& win, const Game& g) {
    sf::RectangleShape area(sf::Vector2f(COLS * CELL, ROWS * CELL));
    area.setPosition({ static_cast<float>(BOARD_X), static_cast<float>(BOARD_Y) });
    area.setFillColor(COLORS[0]);
    win.draw(area);

    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c) {
            float px = static_cast<float>(BOARD_X + c * CELL), py = static_cast<float>(BOARD_Y + r * CELL);
            if (g.board[r][c]) {
                drawCell(win, px, py, g.board[r][c]);
            }
            else {
                sf::RectangleShape grid(sf::Vector2f(CELL, CELL));
                grid.setPosition({ px, py });
                grid.setFillColor(sf::Color::Transparent);
                grid.setOutlineThickness(-1.f);
                grid.setOutlineColor(sf::Color(32, 32, 48));
                win.draw(grid);
            }
        }

    if (!g.over) {
        const Piece& p = g.current;
        for (size_t r = 0; r < p.shape.size(); ++r)
            for (size_t c = 0; c < p.shape[r].size(); ++c)
                if (p.shape[r][c] && p.y + static_cast<int>(r) >= 0)
                    drawCell(win, static_cast<float>(BOARD_X + (p.x + static_cast<int>(c)) * CELL),
                        static_cast<float>(BOARD_Y + (p.y + static_cast<int>(r)) * CELL), p.kind);
    }

    area.setFillColor(sf::Color::Transparent);       // bahar ka frame
    area.setOutlineThickness(3.f);
    area.setOutlineColor(sf::Color(200, 200, 220));
    win.draw(area);
}

void drawNextPiece(sf::RenderWindow& win, int kind) {
    const Matrix& shape = SHAPES[kind];
    const float size = 24.f;
    int minR = 99, maxR = -1, minC = 99, maxC = -1;      // asli blocks ka chhota se chhota dabba
    for (int r = 0; r < static_cast<int>(shape.size()); ++r)
        for (int c = 0; c < static_cast<int>(shape[r].size()); ++c)
            if (shape[r][c]) {
                minR = std::min(minR, r); maxR = std::max(maxR, r);
                minC = std::min(minC, c); maxC = std::max(maxC, c);
            }
    float w = (maxC - minC + 1) * size, h = (maxR - minR + 1) * size;

    sf::RectangleShape box(sf::Vector2f(150, 90));
    box.setPosition({ static_cast<float>(PANEL_X), static_cast<float>(NEXT_Y) });
    box.setFillColor(sf::Color(28, 28, 42));
    box.setOutlineThickness(-2.f);
    box.setOutlineColor(sf::Color(200, 200, 220));
    win.draw(box);

    float ox = PANEL_X + (150 - w) / 2.f, oy = NEXT_Y + (90 - h) / 2.f;      // dabbe ke beech me
    for (int r = minR; r <= maxR; ++r)
        for (int c = minC; c <= maxC; ++c)
            if (shape[r][c]) drawCell(win, ox + (c - minC) * size, oy + (r - minR) * size, kind, size);
}

void drawPanel(sf::RenderWindow& win, const sf::Font& f, const Game& g) {
    const sf::Color grey(150, 150, 170);
    drawText(win, f, "HARD MODE", 30, sf::Color(255, 70, 70), PANEL_X, 14);

    int secs = g.playMs / 1000;
    char timeBuf[16];
    std::snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", secs / 60, secs % 60);

    const std::pair<std::string, std::string> stats[4] = {
        { "SCORE", std::to_string(g.score) },{ "LEVEL", std::to_string(g.level()) },
        { "LINES", std::to_string(g.lines) },{ "TIME", timeBuf } };
    float y = 58;
    for (const auto& s : stats) {
        drawText(win, f, s.first, 13, grey, PANEL_X, y);
        drawText(win, f, s.second, 24, sf::Color::White, PANEL_X, y + 14);
        y += 50;
    }

    drawText(win, f, "NEXT", 13, grey, PANEL_X, NEXT_Y - 22);
    drawNextPiece(win, g.nextKind);

    int left = g.garbageEvery() - g.sinceGarbage;       // ganda row aane me kitne pieces baqi
    sf::Color c = left <= 2 ? sf::Color(255, 90, 90) : sf::Color(255, 190, 80);
    drawText(win, f, "Row rises in: " + std::to_string(left), 18, c, PANEL_X, NEXT_Y + 102);

    for (int i = 0; i < 4; ++i)
        drawText(win, f, HELP[i], 13, sf::Color(130, 130, 150), PANEL_X, NEXT_Y + 146.f + i * 20);
}

void dimBoard(sf::RenderWindow& win, std::uint8_t alpha) {
    sf::RectangleShape shade(sf::Vector2f(COLS * CELL, ROWS * CELL));
    shade.setPosition({ static_cast<float>(BOARD_X), static_cast<float>(BOARD_Y) });
    shade.setFillColor(sf::Color(0, 0, 0, alpha));
    win.draw(shade);
}

void drawMenu(sf::RenderWindow& win, const sf::Font& f) {
    const float cx = WIDTH / 2.f;
    drawText(win, f, "TETRIS", 80, sf::Color(0, 230, 230), cx, 20, true);
    drawText(win, f, "HARD MODE", 38, sf::Color(255, 70, 70), cx, 115, true);
    for (int i = 0; i < 4; ++i)
        drawText(win, f, RULES[i], 18, sf::Color(210, 210, 225), cx, 190.f + i * 28, true);

    drawText(win, f, "CONTROLS", 28, sf::Color(255, 220, 80), cx, 335, true);
    for (int i = 0; i < 4; ++i)
        drawText(win, f, HELP[i], 18, sf::Color(170, 170, 190), cx, 385.f + i * 28, true);

    drawText(win, f, "Press ENTER to play   |   Esc to quit", 20, sf::Color(0, 230, 120), cx, 570, true);
}

enum class State { Menu, Playing, Paused, GameOver };

void drawOverlay(sf::RenderWindow& win, const sf::Font& f, State state, const Game& g) {
    const float cx = BOARD_X + COLS * CELL / 2.f;
    if (state == State::Paused) {
        dimBoard(win, 255);                          // poora kala: rukk kar board dekhna mana
        drawText(win, f, "PAUSED", 50, sf::Color::White, cx, 245, true);
        drawText(win, f, "Press P to continue", 20, sf::Color(180, 180, 200), cx, 305, true);
    }
    else if (state == State::GameOver) {
        dimBoard(win, 190);
        drawText(win, f, "GAME OVER", 50, sf::Color(255, 70, 70), cx, 205, true);
        drawText(win, f, "Score: " + std::to_string(g.score), 28, sf::Color::White, cx, 275, true);
        drawText(win, f, "Level " + std::to_string(g.level()) + "  |  Lines " + std::to_string(g.lines),
            18, sf::Color(200, 200, 220), cx, 312, true);
        drawText(win, f, "R / ENTER = play again", 20, sf::Color(0, 230, 120), cx, 365, true);
        drawText(win, f, "M / Esc = menu", 20, sf::Color(150, 150, 170), cx, 395, true);
    }
    else if (state == State::Playing && g.messageMs > 0) {
        drawText(win, f, g.message, 30, sf::Color(255, 255, 120), cx, 200, true);
    }
}

// ============================================================
// 5. MAIN LOOP
// ============================================================
int main() {
    sf::Font font;
    if (!loadFont(font)) {
        std::cerr << "Font nahi mila! Koi .ttf file (jaise arial.ttf) 'font.ttf' naam se\n"
            "game ke folder me rakh do.\n";
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({ static_cast<unsigned>(WIDTH), static_cast<unsigned>(HEIGHT) }),
        "Tetris - HARD MODE", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(FPS);
    window.setKeyRepeatEnabled(false);        // repeat hum khud (DAS) sambhalenge

    Game game;
    State state = State::Menu;
    int heldDir = 0, dasTimer = 0;
    sf::Clock clock;

    auto startGame = [&] { game.reset(); state = State::Playing; heldDir = 0; };

    while (window.isOpen()) {
        int dt = static_cast<int>(clock.restart().asMilliseconds());
        if (dt > 100) dt = 100;               // window drag karne par bada jump na aaye

        // ---------- events ----------
        while (const auto ev = window.pollEvent()) {
            if (ev->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = ev->getIf<sf::Event::KeyPressed>()) {
                const auto key = keyPressed->code;
                using K = sf::Keyboard::Key;

                switch (state) {
                case State::Menu:
                    if (key == K::Enter) startGame();
                    else if (key == K::Escape) window.close();
                    break;
                case State::Playing:
                    if (key == K::P || key == K::Escape) state = State::Paused;
                    else if (key == K::Left) { game.move(-1, 0); heldDir = -1; dasTimer = DAS_DELAY; }
                    else if (key == K::Right) { game.move(1, 0);  heldDir = 1;  dasTimer = DAS_DELAY; }
                    else if (key == K::Up || key == K::X) game.rotate(true);
                    else if (key == K::Z) game.rotate(false);
                    else if (key == K::Space) game.hardDrop();
                    break;
                case State::Paused:
                    if (key == K::P) { state = State::Playing; heldDir = 0; }
                    else if (key == K::Escape) state = State::Menu;
                    break;
                case State::GameOver:
                    if (key == K::R || key == K::Enter) startGame();
                    else if (key == K::M || key == K::Escape) state = State::Menu;
                    break;
                }
            }
        }
        if (!window.isOpen()) break;

        // ---------- update ----------
        if (state == State::Playing) {
            int direction = (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ? 1 : 0) -
                (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ? 1 : 0);
            if (direction == 0) {
                heldDir = 0;
            }
            else if (direction == heldDir) {        // key dabaye rakhi hai = auto repeat
                dasTimer -= dt;
                if (dasTimer <= 0) {
                    game.move(direction, 0);
                    dasTimer = DAS_REPEAT;
                }
            }
            game.update(dt, sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down));
            if (game.over) state = State::GameOver;
        }

        // ---------- draw ----------
        window.clear(sf::Color(10, 10, 18));
        if (state == State::Menu) {
            drawMenu(window, font);
        }
        else {
            drawBoard(window, game);
            drawPanel(window, font, game);
            drawOverlay(window, font, state, game);
        }
        window.display();
    }
    return 0;
} 