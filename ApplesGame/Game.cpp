#include "Game.h"
#include <cassert>
#include <string>
#include <iostream>

namespace ApplesGame
{
	void RestartGame(Game& game)
	{
		InitPlayer(game.player, game);

		game.numApples = game.applesCapacity;

		// Init apples
		for (int i = 0; i < game.numApples; ++i)
		{
			InitApple(game.apples[i], game.appleTexture);
		}

		// Init rocks
		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			InitRock(game.rocks[i], game.rockTexture);
		}

		game.numEatenApples = 0;
		game.state = GameState::Playing;
		game.timeSinceGameFinish = 0;
	}

	void InitGame(Game& game)
	{
		// Prepare game mode selection
		game.applesCapacity = 50;
		game.apples = new Apple[game.applesCapacity];

		game.numApples = 0;
		game.gameMode = 0;
		game.state = GameState::SelectingMode;

		assert(game.playerTexture.loadFromFile(
			RESOURCES_PATH + "Player.png"
		));

		assert(game.appleTexture.loadFromFile(
			RESOURCES_PATH + "Apple.png"
		));

		assert(game.rockTexture.loadFromFile(
			RESOURCES_PATH + "Rock.png"
		));

		game.background.setSize(
			sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT)
		);

		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);

		InitUI(game);

		assert(game.appleSoundBuffer.loadFromFile(
			RESOURCES_PATH + "AppleEat.wav"
		));

		assert(game.collisionSoundBuffer.loadFromFile(
			RESOURCES_PATH + "Death.wav"
		));

		game.appleSound.setBuffer(game.appleSoundBuffer);
		game.collisionSound.setBuffer(game.collisionSoundBuffer);
	}

	void StartGame(Game& game)
	{
		game.applesCapacity =
			(game.gameMode & Apples50) ? 50 : 20;

		game.numApples = game.applesCapacity;

		RestartGame(game);

		game.controlsText.setString("Controls: Arrow keys");
	}

	void HandleModeSelection(Game& game, sf::Keyboard::Key key)
	{
		if (game.state != GameState::SelectingMode)
		{
			return;
		}

		switch (key)
		{
		case sf::Keyboard::Num1:
			game.gameMode &= ~Apples50;
			break;

		case sf::Keyboard::Num2:
			game.gameMode |= Apples50;
			break;

		case sf::Keyboard::Num3:
			game.gameMode ^= InfiniteApples;
			break;

		case sf::Keyboard::Num4:
			game.gameMode ^= AcceleratePlayer;
			break;

		case sf::Keyboard::Enter:
			StartGame(game);
			return;
		}

		std::string appleMode =
			(game.gameMode & Apples50) ? "50 apples" : "20 apples";

		std::string infiniteMode =
			(game.gameMode & InfiniteApples) ? "ON" : "OFF";

		std::string accelerationMode =
			(game.gameMode & AcceleratePlayer) ? "ON" : "OFF";

		game.controlsText.setString(
			"CHOOSE GAME MODE\n\n"
			"1 - 20 apples\n"
			"2 - 50 apples\n"
			"3 - Infinite apples: " + infiniteMode + "\n"
			"4 - Acceleration: " + accelerationMode +
			"\n\nSelected: " + appleMode +
			"\n\nPress ENTER to start"
		);
	}

	void UpdateGame(Game& game, float deltaTime)
	{
		if (game.state == GameState::Playing)
		{
			UpdatePlayer(game.player, deltaTime);

			// Apples
			for (int i = 0; i < game.numApples; ++i)
			{
				if (IsAppleEatenByPlayer(
					game.apples[i],
					game.player))
				{
					// Check infinite apple mode
					if (game.gameMode & InfiniteApples)
					{
						InitApple(game.apples[i], game.appleTexture);
					}
					else
					{
						// Remove eaten apple
						game.apples[i] = game.apples[game.numApples - 1];
						--game.numApples;
						--i;
					}

					// Update score
					++game.numEatenApples;

					// Check victory condition
					if (!(game.gameMode & InfiniteApples) &&
						game.numApples == 0)
					{
						game.state = GameState::Victory;
						game.timeSinceGameFinish = 0.f;
						game.background.setFillColor(sf::Color::Green);
					}

					// Check acceleration mode
					if (game.gameMode & AcceleratePlayer)
					{
						game.player.speed += ACCELERATION;
					}

					game.appleSound.play();
					UpdateUI(game);
				}
			}

			// Rocks
			if (game.state == GameState::Playing)
			{
				for (int i = 0; i < NUM_ROCKS; ++i)
				{
					if (IsRockCollideWithPlayer(
						game.rocks[i],
						game.player))
					{
						FinishGame(game);
						break;
					}
				}
			}

			// Screen borders
			if (game.state == GameState::Playing &&
				IsPlayerOutsideScreen(game.player))
			{
				FinishGame(game);
			}
		}
		else if (game.state == GameState::GameOver)
		{
			game.timeSinceGameFinish += deltaTime;
			game.background.setFillColor(sf::Color::Red);

			if (game.timeSinceGameFinish >= PAUSE_LENGTH)
			{
				game.background.setFillColor(sf::Color::Black);
				RestartGame(game);
			}
		}
		else if (game.state == GameState::Victory)
		{
			game.timeSinceGameFinish += deltaTime;

			if (game.timeSinceGameFinish >= PAUSE_LENGTH)
			{
				game.background.setFillColor(sf::Color::Black);
				RestartGame(game);
			}
		}

		UpdateUI(game);
	}

	void FinishGame(Game& game)
	{
		if (game.state == GameState::GameOver)
		{
			return;
		}

		game.state = GameState::GameOver;
		game.timeSinceGameFinish = 0.f;

		game.collisionSound.play();
	}

	void DrawGame(Game& game, sf::RenderWindow& window)
	{
		window.draw(game.background);

		// Select game
		if (game.state == GameState::SelectingMode)
		{
			window.draw(game.controlsText);
			return;
		}

		DrawPlayer(game.player, window);

		for (int i = 0; i < game.numApples; ++i)
		{
			DrawApple(game.apples[i], window);
		}

		for (int i = 0; i < NUM_ROCKS; ++i)
		{
			DrawRock(game.rocks[i], window);
		}

		DrawUI(game, window);
	}

	void InitUI(Game& game)
	{
		assert(game.font.loadFromFile(
			RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"
		));

		// Score
		game.scoreText.setFont(game.font);
		game.scoreText.setCharacterSize(24);
		game.scoreText.setFillColor(sf::Color::White);

		// Controls
		game.controlsText.setFont(game.font);
		game.controlsText.setCharacterSize(18);
		game.controlsText.setFillColor(sf::Color::White);
		game.controlsText.setString(
			"CHOOSE GAME MODE\n\n"
			"1 - 20 apples\n"
			"2 - 50 apples\n"
			"3 - Infinite apples: OFF\n"
			"4 - Acceleration: OFF\n\n"
			"Selected: 20 apples\n\n"
			"Press ENTER to start"
		);

		game.controlsText.setPosition(80.f, 80.f);
		game.controlsText.setCharacterSize(22);

		// Game Over
		game.gameOverText.setFont(game.font);
		game.gameOverText.setCharacterSize(64);
		game.gameOverText.setFillColor(sf::Color::White);
		game.gameOverText.setString("GAME OVER");

		sf::FloatRect bounds =
			game.gameOverText.getLocalBounds();

		game.gameOverText.setOrigin(
			bounds.left + bounds.width / 2.f,
			bounds.top + bounds.height / 2.f
		);

		game.gameOverText.setPosition(
			SCREEN_WIDTH / 2.f,
			SCREEN_HEIGHT / 2.f
		);

		// Victory
		game.victoryText.setFont(game.font);
		game.victoryText.setCharacterSize(64);
		game.victoryText.setFillColor(sf::Color::White);
		game.victoryText.setString("YOU WIN!");

		sf::FloatRect victoryBounds =
			game.victoryText.getLocalBounds();

		game.victoryText.setOrigin(
			victoryBounds.left + victoryBounds.width / 2.f,
			victoryBounds.top + victoryBounds.height / 2.f
		);

		game.victoryText.setPosition(
			SCREEN_WIDTH / 2.f,
			SCREEN_HEIGHT / 2.f
		);

		// Update score display
		UpdateUI(game);
	}

	void UpdateUI(Game& game)
	{
		game.scoreText.setString(
			"Apples: " + std::to_string(game.numEatenApples)
		);
	}

	void DrawUI(Game& game, sf::RenderWindow& window)
{
    window.draw(game.scoreText);
    window.draw(game.controlsText);

    if (game.state == GameState::GameOver)
    {
        window.draw(game.gameOverText);
    }

    if (game.state == GameState::Victory)
    {
        window.draw(game.victoryText);
    }
}

	void DeinializeGame(Game& game)
	{
		delete[] game.apples;

		game.apples = nullptr;
		game.numApples = 0;
		game.applesCapacity = 0;
	}
}
