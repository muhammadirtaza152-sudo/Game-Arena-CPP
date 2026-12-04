#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;
using namespace std;

class Bullet
{
private:
    Sprite sprite;
    Vector2f velocity;
    float speed;
    bool active;
    bool fromplayer;

public:
    Bullet(const Texture& tex);

    void fire(Vector2f startPos, Vector2f direction, float bulletSpeed, bool isPlayer);
    void update(float dt, float windowWidth, float windowHeight);
    void draw(RenderWindow& window);

    bool isactive()
    {
        return active;
    }
    bool isfromplayer() {
        return fromplayer;
    }
    void destroy()
    {
        active = false;
    }
    FloatRect getbounds()
    {
        return sprite.getGlobalBounds();
    }

    float getSpeed()
    {
        return speed;
    }

};


bool loadbullettexture(Texture& tex, string filename, Color maskColor);
