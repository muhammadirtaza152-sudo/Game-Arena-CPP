#include "back.h"
#include <vector>
#include <iostream>

/*
*
* Basic struct
*  -uses background as a sprite
*  -two sprites same texture but inverted
*  -three parallel layers
*
*/

struct ParallelLayer
{
    sf::Texture texture;
    sf::Sprite back1;
    sf::Sprite back2;
    float speed;
    float scrolling;
    float scaledwidth;

    ParallelLayer(const sf::Texture& tex, float spd)
        : back1(tex), back2(tex), speed(spd), scrolling(0.0f), scaledwidth(0.0f)
    {
    }
};

std::vector<ParallelLayer> layers;

/*
*
*  A check placed
*   -checks if the files of texture load or not
*   -error in case of loading
*
*/


bool addcroppedlayer(
    const std::string& filename,
    sf::IntRect cropArea,
    sf::Color maskColor,
    float speed,
    sf::Vector2u windowSize
)
{
    sf::Image img;
    if (!img.loadFromFile(filename))
    {
        std::cout << "Error loading " << filename << std::endl;
        return false;
    }


    /*
    *
    * Changes the sorite sheet background
    *
    */

    if (maskColor != sf::Color::Transparent)
    {
        img.createMaskFromColor(maskColor);
    }

    /*
    * finds the index of layers
    * there are three and loads them from the sheet in order
    * also a check to see if loaded or not
    * add texture to both sprites do there scalling and sizing
    */
    layers.push_back(ParallelLayer(sf::Texture(), speed));
    int index = layers.size() - 1;

    if (!layers[index].texture.loadFromImage(img, false, cropArea))
    {
        std::cout << "Error cropping texture from " << filename << std::endl;
        return false;
    }

    layers[index].back1.setTexture(layers[index].texture, true);
    layers[index].back2.setTexture(layers[index].texture, true);

    float scale = (float)windowSize.y / (float)cropArea.size.y;
    layers[index].scaledwidth = (float)cropArea.size.x * scale;

    layers[index].back1.setScale({ scale, scale });
    layers[index].back1.setPosition({ 0.0f, 0.0f });

    layers[index].back2.setScale({ -scale, scale });
    layers[index].back2.setPosition({ layers[index].scaledwidth * 2.0f, 0.0f });

    return true;
}

/*
* three layers there rectangles from spritesheet and there speeds using the earlier struct
*/

bool initbackground(sf::Vector2u windowSize, int mission)
{
    layers.clear();
    layers.reserve(5);

    if (mission == 1)
    {
        // MISSION 1: DESERT & TOWN
        if (!addcroppedlayer
        (
            "Mission 1.png",
            sf::IntRect({ 1272, 512 }, { 509, 93 }),
            sf::Color::Transparent, 20.0f,
            windowSize))
            return false;

        if (!addcroppedlayer
        ("Mission 1.png",
            sf::IntRect({ 0, 512 }, { 1020, 93 }),
            sf::Color::White, 70.0f,
            windowSize))
            return false;


        if (!addcroppedlayer
        ("Mission 1.png",
            sf::IntRect({ 0, 16 }, { 1849, 240 }),
            sf::Color::White,
            140.0f, windowSize))
            return false;

    }
    else
    {
        // MISSION 2: FOREST & TRAIN TRACKS 
        // 1. Far Sky & Distant Hills 
        if (!addcroppedlayer
        ("Mission 2.png",
            sf::IntRect({ 1, 620 }, { 298, 125 }),
            sf::Color::White, 20.0f, windowSize))
            return false;


        // 2. Midground Misty Mountains 
        if (!addcroppedlayer
        ("Mission 2.png",
            sf::IntRect({ 5, 161 }, { 594, 157 }),
            sf::Color::White, 70.0f,
            windowSize))
            return false;


        // 3. Foreground Train, Trees & Wooden Bridge 
        if (!addcroppedlayer
        ("Mission 2.png",
            sf::IntRect({ 5, 0 }, { 892, 160 }),
            sf::Color::White, 140.0f,
            windowSize))
            return false;
    }

    return true;
}


void updatebackground(float dt, bool scrollActive)
{
    if (scrollActive == false)
    {
        return;
    }

    for (int i = 0; i < (int)layers.size(); i++)
    {
        layers[i].scrolling = layers[i].scrolling - (layers[i].speed * dt);

        float fullloopwidth = layers[i].scaledwidth * 2.0f;

        if (layers[i].scrolling <= -fullloopwidth)
        {
            layers[i].scrolling = layers[i].scrolling + fullloopwidth;
        }

        layers[i].back1.setPosition({ layers[i].scrolling, 0.0f });
        layers[i].back2.setPosition({ layers[i].scrolling + fullloopwidth, 0.0f });
    }
}



void drawbackground(sf::RenderWindow& window)
{
    for (int i = 0; i < (int)layers.size(); i++)
    {
        window.draw(layers[i].back1);
        window.draw(layers[i].back2);
    }
}
