#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

#define WIN32_LEAN_AND_MEAN //skip rarely-used stuff from Windows headers
#define NOMINMAX //skip min/max macros (conflict with c++ std::min/std::max)
#include <windows.h> //required for opening EXE files

using namespace std;

struct Game
{
    string name;     // sirf yaad rakhne ke liye (ab screen par nahi dikhta)
    string path;     // EXE ka path
    string workDir;  // optional: khali ("") ho to EXE ka folder use hoga
};

const int GAME_COUNT = 3;

Game games[GAME_COUNT] = {
	{ "TIK TAC TOE",       "C:/Users/TORA/source/repos/TIK TAC TOE/Debug/TIK TAC TOE.exe", "" }, //path of the game executable
    { "2D TACTICAL SHOOTER", "C:/Users/TORA/source/repos/game/Debug/game.exe",             "" },
    { "TETRIS",            "C:/Users/TORA/source/repos/tetrise/Debug/tetrise.exe",         "" }
};


//  MENU BUTTONS (PNG ke upar nazar na aane wale click areas)
//  Format: FloatRect({x, y}, {chorai, unchai})
//  gameIndex: 0,1,2 = games[] ka number,  EXIT_BUTTON = band karo

const int EXIT_BUTTON = -1; //program band karne ke liye

struct MenuButton
{
	sf::FloatRect area; // button ka rectangle area (x,y,chorai,unchai)
	int gameIndex; // 0,1,2 = games[] ka number,  EXIT_BUTTON = band karo
};

const int BUTTON_COUNT = 4; // 3 games + EXIT button

MenuButton buttons[BUTTON_COUNT] = {                                   // size of the button is 440x83 pixels
    { sf::FloatRect({ 222.f, 202.f },{ 440.f, 83.f }), 0 },            // TIK TAC TOE
    { sf::FloatRect({ 222.f, 309.f },{ 440.f, 83.f }), 1 },            // 2D TACTICAL SHOOTER
    { sf::FloatRect({ 222.f, 415.f },{ 440.f, 83.f }), 2 },            // TETRIS
    { sf::FloatRect({ 222.f, 524.f },{ 440.f, 83.f }), EXIT_BUTTON }   // EXIT
};


//  GLOBALS

sf::Texture menuTexture;   // menu ki PNG image
sf::Font font;             // sirf neeche ke error message ke liye
string statusMessage = ""; // empty = koi message nahi, non-empty = dikhao
sf::Clock statusClock;     //clock for how long to show the message

const sf::Color PINK(255, 60, 170); //text color for error/status message

// Show a message at the bottom for a few seconds
void setStatus(const string& msg)
{
    statusMessage = msg;
    statusClock.restart();
}

// Launch an EXE, hide the launcher while it runs, show it again when it closes
void launchGame(sf::RenderWindow& window, const Game& g) //launchGame(window, games[1]);
{
    // Convert to full path
	// not used string because windows ke liye char array chahiye tha, aur string ka c_str() use karna tha
	char fullPath[MAX_PATH]; //MAX_PATH = 260 characters, Windows ka limit hai and predefined hai
    
	DWORD len = GetFullPathNameA(g.path.c_str(), MAX_PATH, fullPath, nullptr); // fullPath mein EXE ka full path aa gaya, len = length of the full path

	if (len == 0 || len >= MAX_PATH) // agar path invalid ho ya bahut lamba ho to error dikhao
    {
        setStatus("Invalid path: " + g.path);
        return;
    }

    // Check that the file exists
	DWORD attr = GetFileAttributesA(fullPath);// agar file exist nahi karti to INVALID_FILE_ATTRIBUTES return hota hai, aur agar file directory hai to FILE_ATTRIBUTE_DIRECTORY return hota hai

    if (attr == INVALID_FILE_ATTRIBUTES ||
        (attr & FILE_ATTRIBUTE_DIRECTORY))
    {
        setStatus("EXE not found: " + g.path);
        return;
    }

    string full = fullPath;

    // Game ke EXE wala folder = working directory
    // (taake "assets/..." jaisay relative paths game ke andar sahi chalein)
    // Harf:   C  :  \  G  a  m  e  s  "\"  g  a  m  e  .  e  x  e
    //Number: 0  1  2  3  4  5  6  7  " 8 " 9  10 11 12 13 14 15 16
	// "//" is liye use ki ha kiyo ke c++me / ek sepcial symbol ha is liye "//" ko single / ke liye use kiya ha
	// size_t position find karta ha last "\" ya "/" ka, aur uske baad ka sab hata ke folder ka path return karta ha 
    size_t slash = full.find_last_of("\\/");
	string folder = (slash == string::npos) ? "." : full.substr(0, slash); // agar slash nahi mila to "." (current folder) use karo, warna slash se pehle ka sab folder ka path hai
	// cmd ko  path ke saath double quotes mein rakhna hai, taake agar path mein space ho to bhi sahi chale
    string cmd = "\"" + full + "\"";

    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};

    if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0,
        nullptr, folder.c_str(), &si, &pi))
    {
        setStatus("Could not start game (error " +
            to_string(GetLastError()) + ")");
        return;
    }

    // Launcher hide karo aur game band hone ka wait karo
    window.setVisible(false);

    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    // Game band hone ke baad launcher wapis dikhao
    window.setVisible(true);
	window.requestFocus(); // taake mouse aur keyboard launcher ke liye kaam karein
    setStatus("");
}

// Kisi button par click hone par kya karna hai
void pressButton(sf::RenderWindow& window, const MenuButton& b)
{
    if (b.gameIndex == EXIT_BUTTON)
        window.close();
    else
        launchGame(window, games[b.gameIndex]);
}

int main() // Launcher ka main function 
{
    sf::RenderWindow window(
        sf::VideoMode({ 900u, 720u }),
        "GAME ARCADE"
    );

    window.setFramerateLimit(60);

    // Menu ki PNG load karo (assets folder mein game_menu.png rakho)
    if (!menuTexture.loadFromFile("game_menu.png"))
    {
        cout << "game_menu.png not found in assets folder!";
        return 1;
    }

    sf::Sprite menuSprite(menuTexture);

    // Font sirf error message ke liye hai. Na mile to bhi program chalega.
    bool fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");

    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Mouse controls
            if (auto mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f pos(mouse->position);

                    for (int i = 0; i < BUTTON_COUNT; i++)
                    {
                        if (buttons[i].area.contains(pos))
                        {
                            pressButton(window, buttons[i]);
                            break;
                        }
                    }
                }
            }

            // Keyboard controls
            if (auto key =
                event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Num1)
                    launchGame(window, games[0]);

                else if (key->code == sf::Keyboard::Key::Num2)
                    launchGame(window, games[1]);

                else if (key->code == sf::Keyboard::Key::Num3)
                    launchGame(window, games[2]);

                else if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
            }
        }

        // ---------------- DRAW ----------------
        window.clear();
        window.draw(menuSprite);   // poora menu (background + buttons) ek hi image se

        // Hover effect: mouse button ke upar ho to halka sa chamak wala rectangle
        // (agar ye nahi chahiye to is poore for loop ko delete kar do)
        sf::Vector2f mousePos(sf::Mouse::getPosition(window));

        for (int i = 0; i < BUTTON_COUNT; i++)
        {
            if (buttons[i].area.contains(mousePos))
            {
                // 6 pixel andar se, taake image ke gol kone se bahar na nikle
                sf::RectangleShape glow(buttons[i].area.size - sf::Vector2f(12.f, 12.f));
                glow.setPosition(buttons[i].area.position + sf::Vector2f(6.f, 6.f));
                glow.setFillColor(sf::Color(255, 255, 255, 35));
                window.draw(glow);
            }
        }

        // Error / status message neeche (10 second tak)
        if (fontLoaded && statusMessage != "" &&
            statusClock.getElapsedTime().asSeconds() < 10)
        {
            sf::Text t(font, statusMessage, 18);
            t.setFillColor(PINK);
            t.setPosition({ 20.f, 670.f });
            window.draw(t);
        }

        window.display();
    }

    return 0;
}