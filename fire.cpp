#include "fire.h"
#include <iostream>
#include <cmath>

/*
* loading area
* laods bullets and check if not
*/

bool loadbullettexture(Texture& tex, string filename, Color maskColor)
{
    Image img;
    if (!img.loadFromFile(filename))
    {
        cout << "Failed to load bullet image: " << filename << endl;
        return false;
    }

    if (maskColor != Color::Transparent)
    {
        img.createMaskFromColor(maskColor);
    }

    if (!tex.loadFromImage(img))
    {
        cout << "Failed to create bullet texture!" << endl;
        return false;
    }

    return true;
}

/*
* determines metrics of bullet
* the rectnagle cut and scale is set
*/

Bullet::Bullet(const Texture& tex)
    : sprite(tex)
{

    speed = 700.0f;
    active = false;
    fromplayer = true;
    velocity = { 0.0f, 0.0f };


    sprite.setTextureRect(IntRect({ 155, 130 }, { 45, 85 }));

    sprite.setScale({ 0.5f, 0.35f });



    FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({ bounds.size.x / 2.0f, bounds.size.y / 2.0f });


}

//bullet points in direction of fire

void Bullet::fire(Vector2f startPos, Vector2f direction, float bulletSpeed, bool isPlayer)
{
    active = true;
    fromplayer = isPlayer;
    speed = bulletSpeed;
    sprite.setPosition(startPos);


    float length = sqrt((direction.x * direction.x) + (direction.y * direction.y));
    if (length > 0.0f)
    {
        direction.x = direction.x / length;
        direction.y = direction.y / length;
    }

    velocity.x = direction.x * speed;
    velocity.y = direction.y * speed;


    float angleradian = atan2(direction.y, direction.x);
    float angledegree = angleradian * (180.0f / 3.14159f);
    sprite.setRotation(degrees(angledegree + 90.0f));
}

void Bullet::update(float dt, float windowWidth, float windowHeight)
{
    if (active == false)
    {
        return;
    }

    Vector2f pos = sprite.getPosition();
    pos.x = pos.x + (velocity.x * dt);
    pos.y = pos.y + (velocity.y * dt);
    sprite.setPosition(pos);


    if (pos.x < -50.0f || pos.x > windowWidth + 50.0f || pos.y < -50.0f || pos.y > windowHeight + 50.0f)
    {
        active = false;
    }
}

void Bullet::draw(RenderWindow& window)
{
    if (active == true)
    {
        window.draw(sprite);
    }
}