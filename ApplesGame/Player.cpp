#include "Player.h"
#include "Game.h"

namespace ApplesGame
{
	void InitPlayer(Player& player, const Game& game)
	{
		// Init player state
		player.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
		player.speed = INITIAL_SPEED;
		player.direction = PlayerDirection::Right;

		// Init player sprite
		player.sprite.setRotation(0.f);
		player.sprite.setTexture(game.playerTexture);
		SetSpriteSize(player.sprite, PLAYER_SIZE, PLAYER_SIZE);
		SetSpriteRelativeOrigin(player.sprite, 0.5f, 0.5f);
	}

	void DrawPlayer(Player& player, sf::RenderWindow& window)
	{
		player.sprite.setPosition(player.position.x, player.position.y);
		window.draw(player.sprite);
	}

	void UpdatePlayerRotation(Player& player)
	{
		switch (player.direction)
		{
		case PlayerDirection::Right:
			player.sprite.setRotation(0.f);
			break;

		case PlayerDirection::Up:
			player.sprite.setRotation(270.f);
			break;

		case PlayerDirection::Left:
			player.sprite.setRotation(180.f);
			break;

		case PlayerDirection::Down:
			player.sprite.setRotation(90.f);
			break;
		}
	}

	void UpdatePlayer(Player& player, float deltaTime)
	{
		// Handle input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			player.direction = PlayerDirection::Right;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			player.direction = PlayerDirection::Up;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			player.direction = PlayerDirection::Left;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			player.direction = PlayerDirection::Down;
		}

		// Update rotation
		UpdatePlayerRotation(player);

		// Update movement
		switch (player.direction)
		{
		case PlayerDirection::Right:
			player.position.x += player.speed * deltaTime;
			break;

		case PlayerDirection::Up:
			player.position.y -= player.speed * deltaTime;
			break;

		case PlayerDirection::Left:
			player.position.x -= player.speed * deltaTime;
			break;

		case PlayerDirection::Down:
			player.position.y += player.speed * deltaTime;
			break;
		}
	}

	bool IsPlayerOutsideScreen(const Player& player)
	{
		return
			player.position.x - PLAYER_SIZE / 2.f < 0.f ||
			player.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
			player.position.y - PLAYER_SIZE / 2.f < 0.f ||
			player.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT;
	}
}

