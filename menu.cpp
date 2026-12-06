#include "menu.h"
#include <fstream>
#include <iostream>

MenuSystem::MenuSystem()
    : sprMain(texMain), sprName(texName), sprOptions(texOptions),
    sprScore(texScore), sprStage1(texStage1), sprStage2(texStage2),
    sprGameOver(texGameOver)
{
    totalsavedplayers = 0;
    currentname[0] = '\0';
    namecharcount = 0;

    currentstate = STATE_MAIN_MENU;
    selectedmission = 1;
    musicon = true;
    practicemode = false;
    wasmousedown = false;
    showhover = false;

    for (int i = 0; i < MAX_SAVES; i++)
    {
        savednames[i][0] = '\0';
        for (int j = 0; j < 6; j++)
        {
            savedstats[i][j] = 0;
        }
    }
}

bool MenuSystem::init(Vector2u windowSize)
{
    if (!font.openFromFile("arial.ttf"))
    {
        cout << "Could not load arial.ttf! Copy it from C:/Windows/Fonts/" << endl;
        return false;
    }

    // Loading screen
    if (!texMain.loadFromFile("menu_main.png")) return false;
    if (!texName.loadFromFile("menu_name.png")) return false;
    if (!texOptions.loadFromFile("menu_options.png")) return false;
    if (!texScore.loadFromFile("menu_score_empty.png")) return false;
    if (!texStage1.loadFromFile("menu_stage1.png")) return false;
    if (!texStage2.loadFromFile("menu_stage2.png")) return false;
    if (!texGameOver.loadFromFile("menu_gameover.png")) return false;

    Sprite* allSprites[7] = { &sprMain, &sprName, &sprOptions, &sprScore, &sprStage1, &sprStage2, &sprGameOver };
    Texture* allTextures[7] = { &texMain, &texName, &texOptions, &texScore, &texStage1, &texStage2, &texGameOver };

    for (int i = 0; i < 7; i++)
    {
        allSprites[i]->setTexture(*allTextures[i], true);
        Vector2u texSize = allTextures[i]->getSize();
        float scaleX = (float)windowSize.x / (float)texSize.x;
        float scaleY = (float)windowSize.y / (float)texSize.y;
        allSprites[i]->setScale({ scaleX, scaleY });
    }
    /*Hover box*/
    hoverbox.setFillColor(Color(255, 255, 0, 35));
    hoverbox.setOutlineColor(Color(255, 215, 0, 200));
    hoverbox.setOutlineThickness(3.0f);

    loadfromfile();
    return true;
}

void MenuSystem::loadfromfile()
{
    ifstream inFile("savegame.txt");
    totalsavedplayers = 0;

    if (!inFile.is_open())
    {
        return;
    }

    while (totalsavedplayers < MAX_SAVES &&
        inFile >> savednames[totalsavedplayers]
        >> savedstats[totalsavedplayers][0]
        >> savedstats[totalsavedplayers][1]
        >> savedstats[totalsavedplayers][2]
        >> savedstats[totalsavedplayers][3]
        >> savedstats[totalsavedplayers][4]
        >> savedstats[totalsavedplayers][5])
    {
        totalsavedplayers++;
    }

    inFile.close();
    sortscoreboard();
}

void MenuSystem::savetofile()
{
    ofstream outFile("savegame.txt");
    if (!outFile.is_open())
    {
        cout << "Error saving file!" << endl;
        return;
    }

    for (int i = 0; i < totalsavedplayers; i++)
    {
        outFile << savednames[i] << " "
            << savedstats[i][0] << " "
            << savedstats[i][1] << " "
            << savedstats[i][2] << " "
            << savedstats[i][3] << " "
            << savedstats[i][4] << " "
            << savedstats[i][5] << endl;
    }

    outFile.close();
}

// Manages scoreboard 
void MenuSystem::sortscoreboard()
{
    for (int i = 0; i < totalsavedplayers - 1; i++)
    {
        for (int j = 0; j < totalsavedplayers - i - 1; j++)
        {
            if (savedstats[j][0] < savedstats[j + 1][0])
            {
                for (int col = 0; col < 6; col++)
                {
                    int tempstat = savedstats[j][col];
                    savedstats[j][col] = savedstats[j + 1][col];
                    savedstats[j + 1][col] = tempstat;
                }

                char tempname[NAME_LEN];
                strcpy_s(tempname, savednames[j]);
                strcpy_s(savednames[j], savednames[j + 1]);
                strcpy_s(savednames[j + 1], tempname);
            }
        }
    }
}

int MenuSystem::findplayerindex(const char* searchName)
{
    for (int i = 0; i < totalsavedplayers; i++)
    {
        if (strcmp(savednames[i], searchName) == 0)
        {
            return i;
        }
    }
    return -1;
}

void MenuSystem::saveplayerprogress(const PlayerSaveData& data)
{
    if (practicemode == true)
    {
        return;
    }

    int slot = findplayerindex(data.name);

    if (slot == -1)
    {
        if (totalsavedplayers < MAX_SAVES)
        {
            slot = totalsavedplayers;
            totalsavedplayers++;
        }
        else
        {
            sortscoreboard();
            slot = MAX_SAVES - 1;
        }
        strcpy_s(savednames[slot], data.name);
    }

    savedstats[slot][0] = data.score;
    savedstats[slot][1] = (int)(data.hp * 10.0f);
    savedstats[slot][2] = data.lives;
    savedstats[slot][3] = data.mission;
    savedstats[slot][4] = (int)data.distancewalked;
    savedstats[slot][5] = data.guardsspawned;

    sortscoreboard();
    savetofile();
}

void MenuSystem::handletextevent(char32_t unicode)
{
    if (currentstate != STATE_ENTER_NAME)
    {
        return;
    }

    if (unicode == 8)
    {
        if (namecharcount > 0)
        {
            namecharcount--;
            currentname[namecharcount] = '\0';
        }
    }

    else if ((unicode >= 'a' && unicode <= 'z') ||
        (unicode >= 'A' && unicode <= 'Z') ||
        (unicode >= '0' && unicode <= '9'))
    {
        if (namecharcount < NAME_LEN - 1)
        {
            char letter = (char)unicode;

            if (letter >= 'a' && letter <= 'z')
            {
                letter = letter - 32;
            }
            currentname[namecharcount] = letter;
            namecharcount++;
            currentname[namecharcount] = '\0';
        }
    }
}

void MenuSystem::update(RenderWindow& window, PlayerSaveData& activeData, bool& startNewLevel, bool& resumeLoadedLevel)
{
    startNewLevel = false;
    resumeLoadedLevel = false;
    showhover = false;

    Vector2i mousePixel = Mouse::getPosition(window);
    Vector2f mousePos((float)mousePixel.x, (float)mousePixel.y);

    bool ismousedown = Mouse::isButtonPressed(Mouse::Button::Left);
    bool clicked = (ismousedown == true && wasmousedown == false);

    FloatRect btnTopScoreboard({ 22.0f, 22.0f }, { 190.0f, 52.0f });
    FloatRect btnTopExit({ 825.0f, 22.0f }, { 112.0f, 52.0f });
    FloatRect btnBottomBack({ 415.0f, 645.0f }, { 130.0f, 55.0f });

    switch (currentstate)
    {
    case STATE_MAIN_MENU:
    {
        FloatRect btnStart({ 340.0f, 225.0f }, { 280.0f, 115.0f });
        FloatRect btnOptions({ 340.0f, 365.0f }, { 280.0f, 115.0f });
        FloatRect btnMenuPractice({ 340.0f, 505.0f }, { 280.0f, 115.0f });

        int buttonID = 0;
        if (btnStart.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnStart.position);
            hoverbox.setSize(btnStart.size);
            showhover = true;
        }
        else if (btnOptions.contains(mousePos))
        {
            buttonID = 2;
            hoverbox.setPosition(btnOptions.position);
            hoverbox.setSize(btnOptions.size);
            showhover = true;
        }
        else if (btnMenuPractice.contains(mousePos))
        {
            buttonID = 3;
            hoverbox.setPosition(btnMenuPractice.position);
            hoverbox.setSize(btnMenuPractice.size);
            showhover = true;
        }
        else if (btnTopScoreboard.contains(mousePos))
        {
            buttonID = 4;
            hoverbox.setPosition(btnTopScoreboard.position);
            hoverbox.setSize(btnTopScoreboard.size);
            showhover = true;
        }
        else if (btnTopExit.contains(mousePos))
        {
            buttonID = 5;
            hoverbox.setPosition(btnTopExit.position);
            hoverbox.setSize(btnTopExit.size);;
            showhover = true;
        }

        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                practicemode = false;
                currentstate = STATE_ENTER_NAME;
                break;
            case 2:
                currentstate = STATE_OPTIONS;
                break;
            case 3:
                practicemode = true;
                selectedmission = 1;
                currentstate = STATE_STAGE_SELECT;
                break;
            case 4:
                loadfromfile();
                currentstate = STATE_SCOREBOARD;
                break;
            case 5:
                window.close();
                break;
            default:
                break;
            }
        }
        break;
    }
    case STATE_ENTER_NAME:
    {
        FloatRect btnNewGame({ 205.0f, 515.0f }, { 265.0f, 105.0f });
        FloatRect btnLoadGame({ 490.0f, 515.0f }, { 265.0f, 105.0f });
        int buttonID = 0;
        if (btnNewGame.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnNewGame.position);
            hoverbox.setSize(btnNewGame.size);
            showhover = true;
        }
        else if (btnLoadGame.contains(mousePos))
        {
            buttonID = 2;
            hoverbox.setPosition(btnLoadGame.position);
            hoverbox.setSize(btnLoadGame.size);
            showhover = true;
        }
        else if (btnBottomBack.contains(mousePos))
        {
            buttonID = 3;
            hoverbox.setPosition(btnBottomBack.position);
            hoverbox.setSize(btnBottomBack.size);
            showhover = true;
        }
        else if (btnTopScoreboard.contains(mousePos))
        {
            buttonID = 4;
            hoverbox.setPosition(btnTopScoreboard.position);
            hoverbox.setSize(btnTopScoreboard.size);
            showhover = true;
        }
        else if (btnTopExit.contains(mousePos))
        {
            buttonID = 5;
            hoverbox.setPosition(btnTopExit.position);
            hoverbox.setSize(btnTopExit.size);
            showhover = true;
        }
        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                if (namecharcount > 0)
                {
                    strcpy_s(activeData.name, currentname);
                    activeData.score = 0;
                    activeData.hp = 3.0f;
                    activeData.lives = 3;
                    activeData.mission = 1;
                    activeData.distancewalked = 0.0f;
                    activeData.guardsspawned = 0;

                    startNewLevel = true;
                    currentstate = STATE_PLAYING;
                }
                break;
            case 2:
                if (namecharcount > 0)
                {
                    int foundSlot = findplayerindex(currentname);
                    if (foundSlot != -1)
                    {

                        strcpy_s(activeData.name, savednames[foundSlot]);
                        activeData.score = savedstats[foundSlot][0];
                        activeData.hp = (float)savedstats[foundSlot][1] / 10.0f;
                        activeData.lives = savedstats[foundSlot][2];
                        activeData.mission = savedstats[foundSlot][3];
                        activeData.distancewalked = (float)savedstats[foundSlot][4];
                        activeData.guardsspawned = savedstats[foundSlot][5];
                        if (activeData.lives <= 0)
                        {
                            // If saved file had 0 lives left, reset fresh lives
                            activeData.lives = 3;
                            activeData.hp = 3.0f;
                        }
                        resumeLoadedLevel = true;
                        currentstate = STATE_PLAYING;
                    }
                    else
                    {
                        cout << "No save file found for " << currentname << ". Click NEW GAME!" << endl;
                    }
                }
                break;
            case 3:
                currentstate = STATE_MAIN_MENU;
                break;
            case 4:
                loadfromfile();
                currentstate = STATE_SCOREBOARD;
                break;
            case 5:
                window.close();
                break;
            default:
                break;
            }
        }
        break;
    }
    case STATE_OPTIONS:
    {
        FloatRect btnMusic({ 355.0f, 225.0f }, { 255.0f, 105.0f });
        int buttonID = 0;
        if (btnMusic.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnMusic.position);
            hoverbox.setSize(btnMusic.size);
            showhover = true;
        }
        else if (btnBottomBack.contains(mousePos))
        {
            buttonID = 2;
            hoverbox.setPosition(btnBottomBack.position);
            hoverbox.setSize(btnBottomBack.size);
            showhover = true;
        }
        else if (btnTopScoreboard.contains(mousePos))
        {
            buttonID = 3;
            hoverbox.setPosition(btnTopScoreboard.position);
            hoverbox.setSize(btnTopScoreboard.size);
            showhover = true;
        }
        else if (btnTopExit.contains(mousePos))
        {
            buttonID = 4;
            hoverbox.setPosition(btnTopExit.position);
            hoverbox.setSize(btnTopExit.size);
            showhover = true;
        }
        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                musicon = !musicon;
                break;
            case 2:
                currentstate = STATE_MAIN_MENU;
                break;
            case 3:
                loadfromfile();
                currentstate = STATE_SCOREBOARD;
                break;
            case 4:
                window.close();
                break;
            default:
                break;
            }
        }
        break;
    }
    case STATE_SCOREBOARD:
    {
        int buttonID = 0;
        if (btnBottomBack.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnBottomBack.position);
            hoverbox.setSize(btnBottomBack.size);
            showhover = true;
        }
        else if (btnTopExit.contains(mousePos))
        {
            buttonID = 2;
            hoverbox.setPosition(btnTopExit.position);
            hoverbox.setSize(btnTopExit.size);
            showhover = true;
        }
        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                currentstate = STATE_MAIN_MENU;
                break;
            case 2:
                window.close();
                break;
            default:
                break;
            }
        }
        break;
    }
    case STATE_STAGE_SELECT:
    {
        FloatRect btnMission1({ 105.0f, 240.0f }, { 210.0f, 45.0f });
        FloatRect btnMission2({ 105.0f, 290.0f }, { 210.0f, 45.0f });
        FloatRect btnStageBack({ 430.0f, 520.0f }, { 220.0f, 115.0f });
        FloatRect btnStageOk({ 670.0f, 520.0f }, { 220.0f, 115.0f });
        int buttonID = 0;
        if (btnMission1.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnMission1.position);
            hoverbox.setSize(btnMission1.size);
            showhover = true;
        }
        else if (btnMission2.contains(mousePos))
        {
            buttonID = 2;
            hoverbox.setPosition(btnMission2.position);
            hoverbox.setSize(btnMission2.size);
            showhover = true;
        }
        else if (btnStageBack.contains(mousePos))
        {
            buttonID = 3;
            hoverbox.setPosition(btnStageBack.position);
            hoverbox.setSize(btnStageBack.size);
            showhover = true;
        }
        else if (btnStageOk.contains(mousePos))
        {
            buttonID = 4;
            hoverbox.setPosition(btnStageOk.position);
            hoverbox.setSize(btnStageOk.size);
            showhover = true;
        }
        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                selectedmission = 1;
                break;
            case 2:
                selectedmission = 2;
                break;
            case 3:
                currentstate = STATE_MAIN_MENU;
                break;
            case 4:
                activeData.mission = selectedmission;
                startNewLevel = true;
                currentstate = STATE_PLAYING;
                break;
            default:
                break;
            }
        }
        break;
    }
    case STATE_GAME_OVER:
    {
        FloatRect btnRestart({ 325.0f, 495.0f }, { 310.0f, 130.0f });
        int buttonID = 0;
        if (btnRestart.contains(mousePos))
        {
            buttonID = 1;
            hoverbox.setPosition(btnRestart.position);
            hoverbox.setSize(btnRestart.size);
            showhover = true;
        }
        if (clicked == true)
        {
            switch (buttonID)
            {
            case 1:
                currentstate = STATE_MAIN_MENU;
                break;
            default:
                break;
            }
        }
        break;
    }
    default:
        break;
    }
    wasmousedown = ismousedown;
}
void MenuSystem::draw(RenderWindow& window)
{
    switch (currentstate)
    {
    case STATE_MAIN_MENU:
        window.draw(sprMain);
        break;
    case STATE_ENTER_NAME:
    {
        window.draw(sprName);

        Text nameText(font);
        string displayStr = string(currentname) + "_";
        nameText.setString(displayStr);
        nameText.setCharacterSize(32);
        nameText.setFillColor(Color(255, 200, 50));
        nameText.setPosition({ 390.0f, 400.0f });
        window.draw(nameText);
        break;
    }
    case STATE_OPTIONS:
    {
        window.draw(sprOptions);

        Text statusText(font);
        if (musicon == true)
            statusText.setString("CURRENT: ON");
        else
            statusText.setString("CURRENT: OFF");
        statusText.setCharacterSize(18);
        statusText.setFillColor(Color::Yellow);
        statusText.setPosition({ 415.0f, 305.0f });
        window.draw(statusText);
        break;
    }
    case STATE_SCOREBOARD:
    {
        window.draw(sprScore);

        const char* rankLabels[4] = { "1ST", "2ND", "3RD", "4TH" };
        for (int i = 0; i < totalsavedplayers; i++)
        {
            float rowY = 295.0f + (i * 62.0f);
            Text rankTxt(font);
            rankTxt.setString(rankLabels[i]);
            rankTxt.setCharacterSize(30);
            rankTxt.setFillColor(Color(255, 190, 50));
            rankTxt.setPosition({ 260.0f, rowY });
            window.draw(rankTxt);
            Text nameTxt(font);
            nameTxt.setString(savednames[i]);
            nameTxt.setCharacterSize(30);
            nameTxt.setFillColor(Color(255, 190, 50));
            nameTxt.setPosition({ 385.0f, rowY });
            window.draw(nameTxt);
            Text scoreTxt(font);
            scoreTxt.setString(to_string(savedstats[i][0]));
            scoreTxt.setCharacterSize(30);
            scoreTxt.setFillColor(Color(255, 190, 50));
            scoreTxt.setPosition({ 600.0f, rowY });
            window.draw(scoreTxt);
        }
        break;
    }
    case STATE_STAGE_SELECT:
        if (selectedmission == 1)
            window.draw(sprStage1);
        else
            window.draw(sprStage2);
        break;
    case STATE_GAME_OVER:
        window.draw(sprGameOver);
        break;
    default:
        break;
    }

    if (showhover == true && currentstate != STATE_PLAYING)
    {
        window.draw(hoverbox);
    }
}