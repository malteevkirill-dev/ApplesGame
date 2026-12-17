#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Math.h"

namespace ApplesGame
{
	enum class PlayerDirection
	{
		Right = 0,
		Up,
		Left,
		Down
	};

	struct Player
	{
		Position2D position;
		float speed = INITIAL_SPEED;
		PlayerDirection direction = PlayerDirection::Right;
		sf::Sprite sprite;
	};

	struct Game;

	void UpdatePlayerRotation(Player& player);
	void InitPlayer(Player& player, const Game& game);
	void DrawPlayer(Player& plater, sf::RenderWindow& window);
	void UpdatePlayer(Player& player, float deltaTime);
	void UpdatePlayerMovement(Player& player, float deltaTime);

	bool IsPlayerOutsideScreen(const Player& player);
}

