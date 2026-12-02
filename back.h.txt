#pragma once

#include <SFML/Graphics.hpp>

bool initbackground(sf::Vector2u windowSize, int mission);
void updatebackground(float dt, bool scrollActive);
void drawbackground(sf::RenderWindow& window);

