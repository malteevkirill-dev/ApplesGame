#include "Rock.h"
#include "Player.h"

namespace ApplesGame
{
    void InitRock(Rock& rock, const sf::Texture& texture)
    {
        rock.position = GetRandomPositionInScreen(
            SCREEN_WIDTH,
            SCREEN_HEIGHT
        );

        rock.sprite.setTexture(texture);

        SetSpriteSize(
            rock.sprite,
            ROCK_SIZE,
            ROCK_SIZE
        );

        SetSpriteRelativeOrigin(
            rock.sprite,
            0.5f,
            0.5f
        );

        rock.sprite.setPosition(
            rock.position.x,
            rock.position.y
        );
    }

    void DrawRock(Rock& rock, sf::RenderWindow& window)
    {
        rock.sprite.setPosition(
            rock.position.x,
            rock.position.y
        );

        window.draw(rock.sprite);
    }

    bool IsRockCollideWithPlayer(
        const Rock& rock,
        const Player& player)
    {
        return IsRectanglesCollide(
            rock.position,
            { ROCK_SIZE, ROCK_SIZE },
            player.position,
            { PLAYER_SIZE, PLAYER_SIZE }
        );
    }
}

