#include "p1.h"
#include <iostream>

Player::Player()
    : topSprite(texture), legsSprite(texture)
{
    currentframe = 0;
    timer = 0.0f;
    frametime = 0.18f;

    speed = 140.0f;
    velocityY = 0.0f;
    downspeed = 1300.0f;
    jumpspeed = -580.0f;
    groundY = 640.0f;
    onground = true;
    facingright = true;
    action = 0;
}

bool Player::init(string filename, float startX, float groundLevel)
{
    if (!texture.loadFromFile(filename))
    {
        cout << "Could not load player image: " << filename << endl;
        return false;
    }

    topSprite.setTexture(texture, true);
    legsSprite.setTexture(texture, true);

    /*
    * lower frames
    */
    idleLegFrames.push_back(IntRect({ 159, 274 }, { 23, 18 }));
    idleLegFrames.push_back(IntRect({ 159, 274 }, { 23, 18 }));
    idleLegFrames.push_back(IntRect({ 159, 274 }, { 23, 18 }));

    walkLegFrames.push_back(IntRect({ 0, 616 }, { 30, 20 }));
    walkLegFrames.push_back(IntRect({ 42, 616 }, { 30, 20 }));
    walkLegFrames.push_back(IntRect({ 84, 616 }, { 30, 20 }));
    walkLegFrames.push_back(IntRect({ 114, 616 }, { 30, 20 }));
    walkLegFrames.push_back(IntRect({ 147, 616 }, { 30, 20 }));


    jumpLegFrames.push_back(IntRect({ 10, 729 }, { 19, 25 }));
    jumpLegFrames.push_back(IntRect({ 45, 729 }, { 19, 25 }));
    jumpLegFrames.push_back(IntRect({ 82, 729 }, { 19, 25 }));
    jumpLegFrames.push_back(IntRect({ 115, 729 }, { 19, 25 }));
    jumpLegFrames.push_back(IntRect({ 151, 729 }, { 19, 25 }));
    jumpLegFrames.push_back(IntRect({ 185, 729 }, { 19, 25 }));

    /*
    * body frames
    */
    idleTopFrames.push_back(IntRect({ 5, 263 }, { 31, 30 }));
    idleTopFrames.push_back(IntRect({ 40, 263 }, { 31, 30 }));
    idleTopFrames.push_back(IntRect({ 75, 263 }, { 31, 30 }));

    walkTopFrames.push_back(IntRect({ 5, 580 }, { 31, 30 }));
    walkTopFrames.push_back(IntRect({ 45, 580 }, { 31, 30 }));
    walkTopFrames.push_back(IntRect({ 83, 580 }, { 31, 30 }));
    walkTopFrames.push_back(IntRect({ 119, 580 }, { 31, 30 }));
    walkTopFrames.push_back(IntRect({ 156, 580 }, { 31, 30 }));


    jumpTopFrames.push_back(IntRect({ 3, 688 }, { 30, 25 }));
    jumpTopFrames.push_back(IntRect({ 38, 688 }, { 30, 25 }));
    jumpTopFrames.push_back(IntRect({ 72, 688 }, { 30, 25 }));
    jumpTopFrames.push_back(IntRect({ 107, 688 }, { 30, 25 }));
    jumpTopFrames.push_back(IntRect({ 142, 688 }, { 30, 25 }));
    jumpTopFrames.push_back(IntRect({ 177, 688 }, { 30, 25 }));

    legsSprite.setTextureRect(idleLegFrames[0]);
    topSprite.setTextureRect(idleTopFrames[0]);

    legsSprite.setScale({ 3.0f, 3.0f });
    topSprite.setScale({ 3.0f, 3.0f });

    FloatRect legSize = legsSprite.getLocalBounds();
    legsSprite.setOrigin({ legSize.size.x / 2.0f, legSize.size.y });

    FloatRect topSize = topSprite.getLocalBounds();
    topSprite.setOrigin({ topSize.size.x / 2.0f, topSize.size.y });

    groundY = groundLevel;
    legsSprite.setPosition({ startX, groundY });
    topSprite.setPosition({ startX, groundY - 35.0f });

    return true;
}

/*
* bool to make back1 and back2 only move when player is a at center
* of the screen also removing the function of background going back
* hance just to make it real game accurate
*/

bool Player::update(float dt, float windowWidth)
{
    int lastAction = action;
    bool moving = false;
    bool shouldscroll = false;
    Vector2f pos = legsSprite.getPosition();

    float screenCenter = windowWidth / 2.0f;

    if (Keyboard::isKeyPressed(Keyboard::Key::D))
    {
        facingright = true;
        moving = true;

        if (pos.x < screenCenter)
        {
            pos.x = pos.x + speed * dt;
        }
        else
        {
            pos.x = screenCenter;
            shouldscroll = true;
        }
    }
    else if (Keyboard::isKeyPressed(Keyboard::Key::A))
    {
        pos.x = pos.x - speed * dt;
        facingright = false;
        moving = true;
    }


    if (pos.x < 50.0f)
    {
        pos.x = 50.0f;
    }

    if (pos.x > windowWidth - 50.0f)
    {
        pos.x = windowWidth - 50.0f;
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Space) && onground == true)
    {
        velocityY = jumpspeed;
        onground = false;
    }

    if (onground == false)
    {
        velocityY = velocityY + downspeed * dt;
        pos.y = pos.y + velocityY * dt;

        if (pos.y >= groundY)
        {
            pos.y = groundY;
            velocityY = 0.0f;
            onground = true;
        }
    }

    /*
    * the both body and legs not moving at same time so i hard coded it
    */

    legsSprite.setPosition(pos);
    topSprite.setPosition({ pos.x, pos.y - 36.0f });

    if (facingright == true)
    {
        legsSprite.setScale({ 3.0f, 3.0f });
        topSprite.setScale({ 3.0f, 3.0f });
    }
    else
    {
        legsSprite.setScale({ -3.0f, 3.0f });
        topSprite.setScale({ -3.0f, 3.0f });
    }

    if (onground == false)
    {
        action = 2;
    }
    else if (moving == true)
    {
        action = 1;
    }
    else
    {
        action = 0;
    }

    if (action != lastAction)
    {
        currentframe = 0;
        timer = 0.0f;
    }

    timer = timer + dt;
    if (timer >= frametime)
    {
        timer = 0.0f;
        currentframe = currentframe + 1;
    }

    if (action == 2)
    {
        if (currentframe >= (int)jumpLegFrames.size())
        {
            currentframe = 0;
        }
        legsSprite.setTextureRect(jumpLegFrames[currentframe]);
        topSprite.setTextureRect(jumpTopFrames[currentframe]);

    }
    else if (action == 1)
    {
        if (currentframe >= (int)walkLegFrames.size())
        {
            currentframe = 0;
        }
        legsSprite.setTextureRect(walkLegFrames[currentframe]);
        topSprite.setTextureRect(walkTopFrames[currentframe]);

    }
    else
    {
        if (currentframe >= (int)idleLegFrames.size())
        {
            currentframe = 0;
        }
        legsSprite.setTextureRect(idleLegFrames[currentframe]);
        topSprite.setTextureRect(idleTopFrames[currentframe]);

    }

    /*
    * to keep track of body and leg original position
    */


    FloatRect legSize = legsSprite.getLocalBounds();
    legsSprite.setOrigin({ legSize.size.x / 2.0f, legSize.size.y });

    FloatRect topSize = topSprite.getLocalBounds();
    topSprite.setOrigin({ topSize.size.x / 2.0f, topSize.size.y });

    return shouldscroll;
}

void Player::draw(RenderWindow& window)
{
    window.draw(legsSprite);
    window.draw(topSprite);
}