#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;
using namespace std;

class guard_2_sniper
{
private:
    Texture texture;
    Sprite sprite;

    float spawnY;
    float detectionrange;
    bool facingleft;
    bool isalive;
    bool isspawned;
    int hp;
    float shoottimer;

public:
    guard_2_sniper();

    bool init(string filename, float startX, float startY);
    void spawnguard();
    void update(float dt, float playerX, float playerY, bool worldScrolling, float scrollSpeed);
    void draw(RenderWindow& window);

    float getX() { return sprite.getPosition().x; }
    float getY() { return sprite.getPosition().y; }
    bool getisalive() { return isalive; }
    bool getspawned() { return isspawned; }
    FloatRect getbounds() { return sprite.getGlobalBounds(); }

    void takedamage()
    {
        hp = hp - 1;
        if (hp <= 0)
        {
            isalive = false;
        }
    }

    void addshoottime(float dt) { shoottimer = shoottimer + dt; }
    bool canshoot(float fireRate) { return shoottimer >= fireRate; }
    void resetshoottimer() { shoottimer = 0.0f; }
};