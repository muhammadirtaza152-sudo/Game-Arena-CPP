#pragma once
#include <SFML/Graphics.hpp>
#include <cstring>

using namespace sf;
using namespace std;

const int STATE_MAIN_MENU = 0;
const int STATE_ENTER_NAME = 1;
const int STATE_OPTIONS = 2;
const int STATE_SCOREBOARD = 3;
const int STATE_STAGE_SELECT = 4;
const int STATE_PLAYING = 5;
const int STATE_GAME_OVER = 6;

const int MAX_SAVES = 4;
const int NAME_LEN = 16;

struct PlayerSaveData
{
    char name[NAME_LEN];
    int score;
    float hp;
    int lives;
    int mission;
    float distancewalked;
    int guardsspawned;
};

class MenuSystem
{
private:
    Font font;

    Texture texMain, texName, texOptions, texScore, texStage1, texStage2, texGameOver;
    Sprite sprMain, sprName, sprOptions, sprScore, sprStage1, sprStage2, sprGameOver;

    char savednames[MAX_SAVES][NAME_LEN];

    int savedstats[MAX_SAVES][6];
    int totalsavedplayers;

    char currentname[NAME_LEN];
    int namecharcount;

    int currentstate;
    int selectedmission;
    bool musicon;
    bool practicemode;
    bool wasmousedown;

    RectangleShape hoverbox;
    bool showhover;

    void loadfromfile();
    void savetofile();
    void sortscoreboard();
    int findplayerindex(const char* searchName);

public:
    MenuSystem();

    bool init(Vector2u windowSize);
    void handletextevent(char32_t unicode);
    void update(RenderWindow& window, PlayerSaveData& activeData, bool& startNewLevel, bool& resumeLoadedLevel);
    void draw(RenderWindow& window);

    void saveplayerprogress(const PlayerSaveData& data);

    int getstate() { return currentstate; }
    void setstate(int newState) { currentstate = newState; }
    bool ispracticemode() { return practicemode; }
    bool ismusicon() { return musicon; }
};