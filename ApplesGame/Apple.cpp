#include "Apple.h"
#include "Player.h"

namespace ApplesGame
{
    void InitApple(Apple& apple, const sf::Texture& texture)
    {
        apple.position = GetRandomPositionInScreen(
            SCREEN_WIDTH,
            SCREEN_HEIGHT
        );

        apple.sprite.setTexture(texture);

        SetSpriteSize(
            apple.sprite,
            APPLE_SIZE,
            APPLE_SIZE
        );

        SetSpriteRelativeOrigin(
            apple.sprite,
            0.5f,
            0.5f
        );

        apple.sprite.setPosition(
            apple.position.x,
            apple.position.y
        );
    }

    void DrawApple(Apple& apple, sf::RenderWindow& window)
    {
        apple.sprite.setPosition(
            apple.position.x,
            apple.position.y
        );

        window.draw(apple.sprite);
    }

    bool IsAppleEatenByPlayer(
        const Apple& apple,
        const Player& player)
    {
        return IsCirclesCollide(
            apple.position,
            APPLE_SIZE / 2.f,
            player.position,
            PLAYER_SIZE / 2.f
        );
    }
}

