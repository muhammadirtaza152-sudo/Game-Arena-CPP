#include <iostream>
#include <SFML/Audio.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include "back.h"
#include "p1.h"
#include "guard_1_shooter.h"
#include "sniper.h"
#include "fire.h"
#include "menu.h"

using namespace sf;
using namespace std;

int main()
{
    RenderWindow mainwindow(VideoMode({ 960, 720 }), "Tactical Shooter", Style::Default | Style::Close);
    mainwindow.setFramerateLimit(60);
    srand((unsigned int)time(0));

    /*
    * initialize area
    */
    MenuSystem menu;
    if (!menu.init(mainwindow.getSize())) {
        return -1;
    }

    Font hudfont;
    if (!hudfont.openFromFile("arial.ttf")) {
        return -1;
    }

    if (!initbackground(mainwindow.getSize(), 1)) {
        return -1;
    }

    Player player;
    if (!player.init("player.png", 200.0f, 640.0f)) {
        return -1;
    }

    Texture bulletTex;
    if (!loadbullettexture(bulletTex, "bullet.png", Color::White)) {
        return -1;
    }

    vector<Bullet> bullets;
    float playershoottimer = 0.0f;
    float playerfirerate = 0.25f;
    bool mousepressed = false;

    Clock clock;

    /*
    * guard 1 area is max 30 for Mission 2, uses 20 for Mission 1
    */
    const int maxguards = 30;
    guard_1_shooter guards[maxguards];
    int activelevelguards = 20;
    int totalspawned = 0;

    for (int i = 0; i < maxguards; i++)
    {
        if (!guards[i].init("guard1.png", 1050.0f, 640.0f))
        {
            return -1;
        }
    }

    float distancewalked = 0.0f;
    float spawndistance = (float)(rand() % 401 + 350);

    /*
    * sniper area is max 14 for Mission 2 and 7 for Mission 1
    */
    const int maxsnipers = 14;
    guard_2_sniper snipers[maxsnipers];
    int activelevelsnipers = 7;

    float m1SniperX[] = { 2040.0f, 2420.0f, 3200.0f, 3310.0f, 4200.0f, 4790.0f, 6230.0f };
    float m1SniperY[] = { 480.0f, 510.0f, 330.0f, 330.0f, 370.0f, 365.0f, 360.0f };

    float m2SniperX[] = { 1600.0f, 2100.0f, 2650.0f, 3150.0f, 3700.0f, 4250.0f, 4800.0f,
                                    5350.0f, 5900.0f, 6450.0f, 7000.0f, 7550.0f, 8100.0f, 8650.0f };
    float m2SniperY[] = { 340.0f, 310.0f, 360.0f, 320.0f, 350.0f, 310.0f, 340.0f,
                                    320.0f, 360.0f, 310.0f, 340.0f, 320.0f, 350.0f, 330.0f };

    for (int i = 0; i < maxsnipers; i++)
    {
        if (!snipers[i].init("guard2.png", 2000.0f, 350.0f))
        {
            return -1;
        }
    }

    PlayerSaveData currentsession;
    strcpy_s(currentsession.name, "PRACTICE");
    currentsession.score = 0;
    currentsession.hp = 3.0f;
    currentsession.lives = 3;
    currentsession.mission = 1;
    currentsession.distancewalked = 0.0f;
    currentsession.guardsspawned = 0;

    Music bgmusic;
    if (bgmusic.openFromFile("music.wav"))
    {
        bgmusic.setLooping(true);
        bgmusic.setVolume(40.0f);
        bgmusic.play();
    }
    else
    {
        cout << "Could not load background music!" << endl;
    }

    while (mainwindow.isOpen())
    {
        while (const optional event = mainwindow.pollEvent())
        {
            if (event->is<Event::Closed>())
            {
                mainwindow.close();
            }
            else if (const auto* textEntered = event->getIf<Event::TextEntered>())
            {
                menu.handletextevent(textEntered->unicode);
            }
            else if (const auto* keypressed = event->getIf<Event::KeyPressed>())
            {
                if (keypressed->scancode == Keyboard::Scancode::Escape)
                {
                    if (menu.getstate() == STATE_PLAYING)
                    {
                        currentsession.hp = player.getHP();
                        currentsession.lives = player.getLives();
                        currentsession.distancewalked = distancewalked;
                        currentsession.guardsspawned = totalspawned;
                        menu.saveplayerprogress(currentsession);
                        menu.setstate(STATE_MAIN_MENU);
                    }
                    else
                    {
                        mainwindow.close();
                    }
                }
            }
        }

        float dt = clock.restart().asSeconds();

        // Music part 
        if (menu.ismusicon() == true && bgmusic.getStatus() != SoundSource::Status::Playing)
        {
            bgmusic.play();
        }
        else if (menu.ismusicon() == false && bgmusic.getStatus() == SoundSource::Status::Playing)
        {
            bgmusic.pause();
        }

        /*
        * menu screens area
        */
        if (menu.getstate() != STATE_PLAYING)
        {
            bool startnewlevel = false;
            bool resumeloadedlevel = false;
            menu.update(mainwindow, currentsession, startnewlevel, resumeloadedlevel);

            if (startnewlevel == true || resumeloadedlevel == true)
            {
                bullets.clear();
                initbackground(mainwindow.getSize(), currentsession.mission);

                if (currentsession.mission == 1)
                {
                    activelevelguards = 20;
                    activelevelsnipers = 7;
                }
                else
                {
                    activelevelguards = 30;
                    activelevelsnipers = 14;
                }

                if (startnewlevel == true)
                {
                    player.resetForNewPlaythrough();
                    totalspawned = 0;
                    distancewalked = 0.0f;
                }
                else
                {
                    player.setStats(currentsession.hp, currentsession.lives);
                    totalspawned = currentsession.guardsspawned;
                    distancewalked = currentsession.distancewalked;
                }

                for (int i = 0; i < maxguards; i++)
                {
                    guards[i].kill();
                }

                if (totalspawned < activelevelguards)
                {
                    guards[totalspawned].spawn(1300.0f);
                    totalspawned++;
                }
                /*Spawns sipers on the selected coordinates */
                for (int i = 0; i < maxsnipers; i++)
                {
                    if (i < activelevelsnipers)
                    {
                        if (currentsession.mission == 1)
                            snipers[i].init("guard2.png", m1SniperX[i], m1SniperY[i]);
                        else
                            snipers[i].init("guard2.png", m2SniperX[i], m2SniperY[i]);
                    }
                    else
                    {
                        snipers[i].init("guard2.png", 99999.0f, 350.0f);
                    }
                }
            }

            mainwindow.clear();
            menu.draw(mainwindow);
            mainwindow.display();
            continue;
        }

        /*
         * Update area
         */
        bool scrollworld = player.update(dt, (float)mainwindow.getSize().x);
        updatebackground(dt, scrollworld);

        // Player shooting
        playershoottimer = playershoottimer + dt;
        bool ismousedown = Mouse::isButtonPressed(Mouse::Button::Left);

        if (ismousedown == true && mousepressed == false && playershoottimer >= playerfirerate)
        {
            playershoottimer = 0.0f;

            Vector2i mousepixel = Mouse::getPosition(mainwindow);
            Vector2f mousepos((float)mousepixel.x, (float)mousepixel.y);

            Vector2f gunpos(player.getX(), player.getY());
            Vector2f directionoffire(0.0f, -1.0f);

            if (player.getbounds().contains(mousepos))
            {
                directionoffire = { 0.0f, -1.0f };
            }
            else
            {
                directionoffire.x = mousepos.x - gunpos.x;
                directionoffire.y = mousepos.y - gunpos.y;

                if (directionoffire.y > 0.0f)
                {
                    directionoffire.y = 0.0f;
                }

                if (player.isfacingright() == true && directionoffire.x < 0.0f)
                {
                    directionoffire = { 0.0f, -1.0f };
                }
                else if (player.isfacingright() == false && directionoffire.x > 0.0f)
                {
                    directionoffire = { 0.0f, -1.0f };
                }
            }

            Bullet newbullet(bulletTex);
            newbullet.fire(gunpos, directionoffire, 700.0f, true);
            bullets.push_back(newbullet);
        }

        mousepressed = ismousedown;

        if (scrollworld == true)
        {
            distancewalked = distancewalked + (140.0f * dt);
        }

        // Count active guards
        int alivecount = 0;
        for (int i = 0; i < activelevelguards; i++)
        {
            if (guards[i].getisalive() == true)
            {
                alivecount++;
            }
        }

        // Uses random function to spwan random guards 
        if (alivecount < 3 && totalspawned < activelevelguards && distancewalked >= spawndistance)
        {
            int spawncount = rand() % 2 + 1;

            for (int s = 0; s < spawncount; s++)
            {
                if (alivecount < 3 && totalspawned < activelevelguards)
                {
                    float spawnX = 1050.0f + (s * 180.0f);
                    guards[totalspawned].spawn(spawnX);

                    totalspawned++;
                    alivecount++;
                }
            }

            distancewalked = 0.0f;
            spawndistance = (float)(rand() % 401 + 350);
        }

        // Update alive guards
        for (int i = 0; i < activelevelguards; i++)
        {
            if (guards[i].getisalive() == true)
            {
                guards[i].update(dt, player.getX(), scrollworld, 140.0f);
                guards[i].addshoottime(dt);

                float distofguard = abs(player.getX() - guards[i].getX());

                if (distofguard <= 450.0f && guards[i].canshoot(1.5f))
                {
                    guards[i].resetshoottimer();
                    Vector2f enemygunpos(guards[i].getX(), guards[i].getY() + 20.0f);
                    Vector2f dir(-1.0f, 0.0f);

                    if (player.getX() > guards[i].getX())
                    {
                        dir = { 1.0f, 0.0f };
                    }

                    Bullet enemybullet(bulletTex);
                    enemybullet.fire(enemygunpos, dir, 250.0f, false);

                    bullets.push_back(enemybullet);
                }
            }
        }

        int remainingsnipers = 0;
        for (int i = 0; i < activelevelsnipers; i++)
        {
            if (snipers[i].getisalive() == true)
            {
                remainingsnipers++;
            }
        }
        for (int i = 0; i < activelevelsnipers; i++)
        {
            if (snipers[i].getspawned() == false && snipers[i].getX() <= 940.0f && remainingsnipers < 3)
            {
                snipers[i].spawnguard();
                remainingsnipers++;
            }

            snipers[i].update(dt, player.getX(), player.getY(), scrollworld, 140.0f);

            if (snipers[i].getisalive() == true && snipers[i].getX() > 0.0f && snipers[i].getX() < 960.0f)
            {
                snipers[i].addshoottime(dt);
                float dx = player.getX() - snipers[i].getX();
                float dy = player.getY() - snipers[i].getY();
                float distofsniper = sqrt((dx * dx) + (dy * dy));

                if (distofsniper <= 800.0f && snipers[i].canshoot(2.2f))
                {
                    snipers[i].resetshoottimer();
                    Vector2f snipergunpos(snipers[i].getX(), snipers[i].getY());
                    Vector2f dir(dx, dy);
                    Bullet sniperbullet(bulletTex);
                    sniperbullet.fire(snipergunpos, dir, 480.0f, false);
                    bullets.push_back(sniperbullet);
                }
            }
        }
        /*changes missions*/
        int deadguards = 0;
        for (int i = 0; i < activelevelguards; i++)
        {
            if (guards[i].getisalive() == false) deadguards++;
        }
        int deadsnipers = 0;
        for (int i = 0; i < activelevelsnipers; i++)
        {
            if (snipers[i].getisalive() == false && snipers[i].getspawned() == true) deadsnipers++;
        }
        if (totalspawned >= activelevelguards && deadguards == activelevelguards && deadsnipers == activelevelsnipers)
        {
            if (currentsession.mission == 1 && menu.ispracticemode() == false)
            {
                // Move to Mission 2 
                currentsession.mission = 2;
                currentsession.distancewalked = 0.0f;
                currentsession.guardsspawned = 0;
                menu.saveplayerprogress(currentsession);
                bullets.clear();
                initbackground(mainwindow.getSize(), 2);
                activelevelguards = 30;
                activelevelsnipers = 14;
                totalspawned = 0;
                distancewalked = 0.0f;
                guards[0].spawn(1300.0f);
                totalspawned = 1;
                for (int i = 0; i < activelevelsnipers; i++)
                {
                    snipers[i].init("guard2.png", m2SniperX[i], m2SniperY[i]);
                }
            }
            else
            {
                menu.saveplayerprogress(currentsession);
                menu.setstate(STATE_MAIN_MENU);
            }
        }
        // Bullet collision checks
        for (int i = 0; i < (int)bullets.size(); i++)
        {
            bullets[i].update(dt, (float)mainwindow.getSize().x, (float)mainwindow.getSize().y);
            if (bullets[i].isactive() == false)
            {
                continue;
            }
            FloatRect bulletbox = bullets[i].getbounds();
            if (bullets[i].isfromplayer() == true)
            {
                for (int s = 0; s < activelevelsnipers; s++)
                {
                    if (snipers[s].getisalive() == true && bulletbox.findIntersection(snipers[s].getbounds()).has_value())
                    {
                        bullets[i].destroy();
                        snipers[s].takedamage();
                        if (snipers[s].getisalive() == false && menu.ispracticemode() == false)
                        {
                            currentsession.score = currentsession.score + 250;
                            menu.saveplayerprogress(currentsession);
                        }
                        break;
                    }
                }
                for (int g = 0; g < activelevelguards; g++)
                {
                    if (guards[g].getisalive() == true && bulletbox.findIntersection(guards[g].getbounds()).has_value())
                    {
                        bullets[i].destroy();
                        guards[g].kill();
                        if (menu.ispracticemode() == false)
                        {
                            currentsession.score = currentsession.score + 100;
                            menu.saveplayerprogress(currentsession);
                        }
                        break;
                    }
                }
            }
            else
            {
                if (bulletbox.findIntersection(player.getbounds()).has_value())
                {
                    bullets[i].destroy();
                    float damage = 0.5f;
                    if (bullets[i].getSpeed() > 350.0f)
                    {
                        damage = 1.0f;
                    }
                    bool gameover = player.takeDamage(damage);
                    currentsession.hp = player.getHP();
                    currentsession.lives = player.getLives();
                    menu.saveplayerprogress(currentsession);
                    if (gameover == true)
                    {
                        menu.setstate(STATE_GAME_OVER);
                    }
                }
            }
        }
        for (int i = (int)bullets.size() - 1; i >= 0; i--)
        {
            if (bullets[i].isactive() == false)
            {
                bullets.erase(bullets.begin() + i);
            }
        }
        /*
        * render area
        */
        mainwindow.clear();
        drawbackground(mainwindow);
        player.draw(mainwindow);
        for (int i = 0; i < (int)bullets.size(); i++)
        {
            bullets[i].draw(mainwindow);
        }
        for (int i = 0; i < activelevelguards; i++)
        {
            guards[i].draw(mainwindow);
        }
        for (int i = 0; i < activelevelsnipers; i++)
        {
            snipers[i].draw(mainwindow);
        }

        Text hudtext(hudfont);
        string activeplayer = menu.ispracticemode() ? "PRACTICE" : string(currentsession.name);
        hudtext.setString(
            "MISSION " + to_string(currentsession.mission) +
            "   PLAYER: " + activeplayer +
            "   HP: " + to_string(player.getHP()).substr(0, 3) + "/3.0" +
            "   LIVES: " + to_string(player.getLives()) +
            "   SCORE: " + to_string(currentsession.score)
        );
        hudtext.setCharacterSize(19);
        hudtext.setFillColor(Color::Yellow);
        hudtext.setOutlineColor(Color::Black);
        hudtext.setOutlineThickness(2.0f);
        hudtext.setPosition({ 20.0f, 15.0f });
        mainwindow.draw(hudtext);
        mainwindow.display();
    }
    return 0;
}