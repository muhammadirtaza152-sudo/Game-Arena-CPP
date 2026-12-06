#include "sniper.h"
#include <iostream>
#include <cmath>
/*Struct area
it has health and it only moves in the direction of player
*/
guard_2_sniper::guard_2_sniper()
    : sprite(texture)
{
    spawnY = 300.0f;
    detectionrange = 800.0f;
    facingleft = true;
    isalive = false;
    isspawned = false;
    hp = 2;
    shoottimer = 0.0f;
}

bool guard_2_sniper::init(string filename, float startX, float startY)
{
    Image image;
    if (!image.loadFromFile(filename))
    {
        cout << "Sniper image not found: " << filename << endl;
        return false;
    }

    Vector2u size = image.getSize();
    Color bg = image.getPixel({ size.x - 20, size.y / 2 });
    int tolerance = 40;

    for (unsigned int y = 0; y < size.y; y++)
    {
        for (unsigned int x = 0; x < size.x; x++)
        {
            Color px = image.getPixel({ x, y });
            if (abs((int)px.r - (int)bg.r) < tolerance &&
                abs((int)px.g - (int)bg.g) < tolerance &&
                abs((int)px.b - (int)bg.b) < tolerance)
            {
                image.setPixel({ x, y }, Color::Transparent);
            }
        }
    }

    if (!texture.loadFromImage(image))
    {
        cout << "Failed to create sniper texture!" << endl;
        return false;
    }

    texture.setSmooth(false);

    sprite.setTexture(texture, true);
    IntRect sniperBox({ 4, 490 }, { 37, 23 });
    sprite.setTextureRect(sniperBox);

    sprite.setScale({ 3.0f, 3.0f });

    FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({ bounds.size.x / 2.0f, bounds.size.y / 2.0f });

    spawnY = startY;
    sprite.setPosition({ startX, spawnY });

    return true;
}

void guard_2_sniper::spawnguard()
{
    isalive = true;
    isspawned = true;
    shoottimer = 0.5f;
}

void guard_2_sniper::update(float dt, float playerX, float playerY, bool worldScrolling, float scrollSpeed)
{
    Vector2f pos = sprite.getPosition();
    /*Sniper functions
    Sniper is synced with the screen
    Sniper is only directed towards the player
    It shoots slower than every other unit*/

    if (worldScrolling == true)
    {
        pos.x = pos.x - (scrollSpeed * dt);
        sprite.setPosition(pos);
    }

    if (isalive == false)
    {
        return;
    }


    float dx = playerX - pos.x;
    float dy = playerY - pos.y;
    float distance = sqrt((dx * dx) + (dy * dy));

    float currentScaleY = sprite.getScale().y;

    if (distance <= detectionrange && pos.x > 0.0f && pos.x < 960.0f)
    {
        float angleradian = atan2(dy, dx);
        float angledegree = angleradian * (180.0f / 3.14159f);

        if (playerX < pos.x)
        {
            facingleft = true;
            sprite.setScale({ currentScaleY, currentScaleY });
            sprite.setRotation(degrees(angledegree - 180.0f));
        }
        else
        {
            facingleft = false;
            sprite.setScale({ -currentScaleY, currentScaleY });
            sprite.setRotation(degrees(180.0f - angledegree));
        }
    }
    else
    {
        sprite.setRotation(degrees(0.0f));
    }

    sprite.setPosition(pos);
}

void guard_2_sniper::draw(RenderWindow& window)
{
    if (isalive == true)
    {
        window.draw(sprite);
    }
}