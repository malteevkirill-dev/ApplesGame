#pragma once
#include "SFML/Graphics.hpp"
#include <SFML/Audio.hpp>
#include "Constants.h"
#include "Math.h"
#include "Player.h"
#include "Apple.h"
#include "Rock.h"

namespace ApplesGame
{
	enum class GameState
	{
		SelectingMode,
		Playing,
		GameOver,
		Victory
	};

	// Game mode flags
	enum GameMode
	{
		Apples50 = 1 << 0,
		InfiniteApples = 1 << 1,
		AcceleratePlayer = 1 << 2
	};

	struct Game
	{
		Player player;
		Apple* apples = nullptr;
		int numApples = 0;
		int applesCapacity = 0;
		Rock rocks[NUM_ROCKS];
		
		// Game modes
		unsigned int gameMode = 0;

		// Global game data
		int numEatenApples = 0;
		GameState state = GameState::Playing;
		float timeSinceGameFinish = 0.f;
		sf::RectangleShape background;

		// Resources
		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::Texture rockTexture;

		// Sound buffers
		sf::SoundBuffer appleSoundBuffer;
		sf::SoundBuffer collisionSoundBuffer;

		// Sounds
		sf::Sound appleSound;
		sf::Sound collisionSound;

		// UI
		sf::Font font;
		sf::Text scoreText;
		sf::Text controlsText;
		sf::Text gameOverText;
		sf::Text victoryText;
	};

	void RestartGame(Game& game);
	void InitGame(Game& game);
	void UpdateGame(Game& game, float deltaTime);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void DeinializeGame(Game& game);
	void FinishGame(Game& game);
	void InitUI(Game& game);
	void UpdateUI(Game& game);
	void DrawUI(Game& game, sf::RenderWindow& window);
	void StartGame(Game& game);
	void HandleModeSelection(Game& game, sf::Keyboard::Key key);
}


