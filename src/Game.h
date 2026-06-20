#pragma once

#include "Animation.h"
#include "Enemy.h"
#include "Particle.h"
#include "Player.h"
#include "TextureAtlas.h"

#include <stdio.h>
#include <vector>

struct Projectile {
	Rectangle dest;
	Vector2 direction;

	float rotation = 0.0f;
	float speed = 700.0f;
};

enum GameState {
	IN_MENU,
	PLAYING,
	GAME_OVER,
	CHOOSE_SHIP_MENU,
};

struct Coin {
	Vector2 position;
	Vector2 velocity;

	float speed;

	float life;
	bool flyingToUI;
};

struct RenderData {
	Texture2D backgroundTex;
	Texture2D spacehipsTex;
	Texture2D projectilesTex;
	Texture2D choosableSpaceshipsTex;
	Texture2D healthBarTex;
	Texture2D coinTex;

	TextureAtlas shipAtlas;
	TextureAtlas projectileAtlas;

	Rectangle playerSource;
	Rectangle enemyProjectileSource;
	Rectangle playerProjectileSource;
	Rectangle backGroundSource;
	Rectangle backGroundDest;
};

typedef struct Game {
	GameState state;

	Player player;

	float backgroundScrollSpeed = 40.0f;

	const float enemySpawnTimer = 1.2f;
	float waveAccumulator = 0.0f;

	int width, height;

	std::vector<Projectile> playerProjectiles;
	std::vector<Projectile> enemyProjectiles;
	std::vector<Enemy> enemies;
	std::vector<Particle> particles;
	std::vector<Coin> coins;

	Texture2D animationTextureAtlas;
	Animation playerEnemyCollision;
	Animation pProjectileCollision;
	Animation eProjectileCollision;
	Animation playerDeath;

	int money;
	int enemyWaveCount;
	float timeToNextWave;
	float timeToNexWaveDisplay;
	bool initialWave;

	RenderData renderData;
} Game;

void initializeRenderData(RenderData *renderData);

void initializeGame(Game *game, int width, int height,
					int currentlyChoseShipIndex);
void handleGameInput(Game *game, float delta);
void updateGame(Game *game, float delta);

void resetGame(Game *game);

void resetPlayer(Game *g, int tileIndex);

void renderGame(Game *game);
void renderGameOverScreen(Game *game);