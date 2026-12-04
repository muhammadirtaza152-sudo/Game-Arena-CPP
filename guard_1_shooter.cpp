#include "guard_1_shooter.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

/*
    guard_1_shooter() initializes default guard properties and connects sprite to texture
    init() loads the guard image, removes background color, and sets up the texture
*/
guard_1_shooter::guard_1_shooter()
    : sprite(texture)
{
    ground = 640.0f;
    speed = 80.0f;
    stopdistance = 300.0f;
    facingleft = true;
    isalive = false;
    shoottimer = 0.0f;
}

bool guard_1_shooter::init(string filename, float startX, float groundLevel)
{
    Image image;
    if (!image.loadFromFile(filename))
    {
        cout << "Enemy image not found: " << filename << endl;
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
    /*
        Create the texture from the processed image, crop the guard sprite and
        scale it, and set its origin to the feet so it stands on the ground
    */
    if (!texture.loadFromImage(image))
    {
        cout << "Failed to create enemy texture!" << endl;
        return false;
    }
    texture.setSmooth(false);

    sprite.setTexture(texture, true);
    IntRect guardbox({ 28, 93 }, { 93, 119 });
    sprite.setTextureRect(guardbox);
    sprite.setScale({ 1.0f, 1.0f });

    FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({ bounds.size.x / 2.0f, bounds.size.y });

    ground = groundLevel;
    sprite.setPosition({ startX, ground });

    return true;
}
/*
    spawn() activates a guard at startX with a random stop distance (220-420)
    update() runs every frame to adjust for scrolling, calculate player distance,
    and move the guard toward the player until reaching stopdistance
*/
void guard_1_shooter::spawn(float startX)
{
    isalive = true;
    shoottimer = 0.0f;
    stopdistance = (float)(rand() % 201 + 220);
    sprite.setPosition({ startX, ground });
}

void guard_1_shooter::update(float dt, float playerX, bool worldScrolling, float scrollSpeed)
{
    if (isalive == false)
    {
        return;
    }

    Vector2f pos = sprite.getPosition();

    if (worldScrolling == true)
    {
        pos.x = pos.x - (scrollSpeed * dt);
    }

    float distance = abs(playerX - pos.x);
    float currentscaleY = sprite.getScale().y;

    if (playerX < pos.x)
    {
        facingleft = true;
        sprite.setScale({ currentscaleY, currentscaleY });

        if (distance > stopdistance)
        {
            pos.x = pos.x - (speed * dt);
        }
    }
    else
    {
        facingleft = false;
        sprite.setScale({ -currentscaleY, currentscaleY });

        if (distance > stopdistance)
        {
            pos.x = pos.x + (speed * dt);
        }
    }

    sprite.setPosition(pos);
}

void guard_1_shooter::draw(RenderWindow& window)
{
    if (isalive == true)
    {
        window.draw(sprite);
    }
}