#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

/*
* player frames work in a loop
* use an act variable to determine what is player doing 0 idle 1 walk 2 jump
* updates player
*/

class Player
{
private:
    Texture texture;
    Sprite topSprite;
    Sprite legsSprite;


    vector<IntRect> idleLegFrames;
    vector<IntRect> walkLegFrames;
    vector<IntRect> jumpLegFrames;


    vector<IntRect> idleTopFrames;
    vector<IntRect> walkTopFrames;
    vector<IntRect> jumpTopFrames;


    int currentframe;
    float timer;
    float frametime;


    float speed;
    float velocityY;
    float downspeed;
    float jumpspeed;
    float groundY;
    bool onground;
    bool facingright;

    float hp;
    int lives;

    int action;

public:
    Player();

    bool init(string filename, float startX, float groundLevel);
    bool update(float dt, float windowWidth);
    void draw(RenderWindow& window);

    float getX()
    {
        return legsSprite.getPosition().x;
    }
    float getY()
    {
        return legsSprite.getPosition().y - 55.0f;
    }
    bool isfacingright()
    {
        return facingright;
    }


    FloatRect getbounds()
    {
        return legsSprite.getGlobalBounds();
    }


    bool isonground()
    {
        return onground;
    }



    void resetForNewPlaythrough()
    {
        hp = 3.0f;
        lives = 3;
        legsSprite.setPosition({ 200.0f, groundY });
        topSprite.setPosition({ 200.0f, groundY - 35.0f });
    }

    void setStats(float savedHp, int savedLives)
    {
        hp = savedHp;
        lives = savedLives;
        legsSprite.setPosition({ 200.0f, groundY });
        topSprite.setPosition({ 200.0f, groundY - 35.0f });
    }

    bool takeDamage(float amount)
    {
        hp = hp - amount;
        if (hp <= 0.0f)
        {
            lives = lives - 1;
            if (lives > 0)
            {
                hp = 3.0f;
                legsSprite.setPosition({ 200.0f, groundY });
                topSprite.setPosition({ 200.0f, groundY - 35.0f });
                return false;
            }
            else
            {
                hp = 0.0f;
                lives = 0;
                return true;
            }
        }
        return false;
    }

    float getHP() { return hp; }
    int getLives() { return lives; }

};