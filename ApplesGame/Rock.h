#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
    struct Rock
    {
        Position2D position;
        sf::Sprite sprite;
    };

    void InitRock(Rock& rock, const sf::Texture& texture);
    void DrawRock(Rock& rock, sf::RenderWindow& window);

    struct Player;

    bool IsRockCollideWithPlayer(
        const Rock& rock,
        const Player& player
    );
}

