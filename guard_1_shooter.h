#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;
using namespace std;

class guard_1_shooter
{
private:
    Texture texture;
    Sprite sprite;

    float ground;
    float speed;
    float stopdistance;
    bool facingleft;
    bool isalive;
    float shoottimer;

public:
    guard_1_shooter();

    bool init(string filename, float startX, float groundLevel);
    void spawn(float startX);
    void update(float dt, float playerX, bool worldScrolling, float scrollSpeed);
    void draw(RenderWindow& window);


    float getX() { return sprite.getPosition().x; }
    float getY() { return sprite.getPosition().y - 55.0f; }
    bool getisalive() { return isalive; }
    FloatRect getbounds() { return sprite.getGlobalBounds(); }
    void kill() { isalive = false; }


    void addshoottime(float dt) { shoottimer = shoottimer + dt; }
    bool canshoot(float fireRate) { return shoottimer >= fireRate; }
    void resetshoottimer() { shoottimer = 0.0f; }
};