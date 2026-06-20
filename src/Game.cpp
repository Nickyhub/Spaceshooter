#include "Game.h"

#include <raymath.h>
#include <vector>

#define CLAMP(value, min, max) value<min ? min : value> max ? max : value

void updateEnemies(Game *g, float deltaTime);
void updatePlayer(Game *game, float deltaTime);

void updateCoins(Game *game, float deltaTime, Vector2 coinTarget);
void spawnCoin(Game *game, Enemy e);

void initializeGame(Game *g, int width, int height,
					int currentlyChoseShipIndex) {
	// Initialize player
	g->player.rect.x = width / 2;
	g->player.rect.y = height / 2;
	g->player.rect.width = 64.0f;
	g->player.rect.height = 64.0f;
	g->player.speed = 500.0f;
	g->player.health = 100;
	g->player.origin = {g->player.rect.width / 2, g->player.rect.height / 2};
	g->player.rotation = 0.0f;
	g->width = width;
	g->height = height;

	g->enemyWaveCount = 10;
	g->timeToNextWave = 15.0f;
	g->timeToNexWaveDisplay = 15.0f;
	g->initialWave = true;
	g->money = 0;

	// Initialize render data
	RenderData *rd = &g->renderData;
	rd->backgroundTex = LoadTexture("assets/SpaceBackground.png");
	rd->spacehipsTex = LoadTexture("assets/spaceships.png");
	rd->choosableSpaceshipsTex = LoadTexture("assets/choosableShips.png");
	rd->projectilesTex = LoadTexture("assets/Projectiles.png");
	rd->healthBarTex = LoadTexture("assets/HealthBar.png");
	rd->coinTex = LoadTexture("assets/Coin.png");
	rd->shipAtlas = TextureAtlas(128, 128);
	rd->projectileAtlas = TextureAtlas(32, 32);
	rd->backGroundSource.x = 0;
	rd->backGroundSource.y = 0;
	rd->backGroundSource.width = width / 5;
	rd->backGroundSource.height = height / 5;
	rd->backGroundDest.x = 0;
	rd->backGroundDest.y = 0;
	rd->backGroundDest.width = width;
	rd->backGroundDest.height = height;
	rd->playerSource = g->renderData.shipAtlas.extractRectangle(
		currentlyChoseShipIndex, 0, 1, 1);
	// rd->playerSource.x += 3; // Little offset to avoid artifacts
	rd->enemyProjectileSource =
		rd->projectileAtlas.extractRectangle(0, 2, 1, 1);
	rd->playerProjectileSource =
		rd->projectileAtlas.extractRectangle(0, 0, 2, 1);

	char buf[256];
	snprintf(buf, sizeof(buf), "assets/%s", "AllProjectilesRed.png");
	g->animationTextureAtlas = LoadTexture(buf);
	TextureAtlas allProjectilesRed(32, 32);

	// Initialize animations
	// Player Enemy Collision
	createAnimation(&g->playerEnemyCollision, allProjectilesRed, 6, 5, 4, 1, 4,
					0.1f);

	// Player Projectile with Enemy Collision
	createAnimation(&g->pProjectileCollision, allProjectilesRed, 2, 10, 3, 1, 3,
					0.1f);

	// Enemy Projectile with Player Collision
	createAnimation(&g->eProjectileCollision, allProjectilesRed, 11, 14, 4, 1,
					4, 0.1f);

	// Player Game over Animation
	createAnimation(&g->playerDeath, allProjectilesRed, 16, 7, 4, 1, 4, 0.1f);

	g->state = IN_MENU;
}

void handleGameInput(Game *game, float delta) {
	Game *g = game;
	if (IsKeyDown(KEY_W)) {
		g->player.rect.y -= g->player.speed * delta;
		g->renderData.backGroundSource.y -= g->backgroundScrollSpeed * delta;
	}
	if (IsKeyDown(KEY_A)) {
		g->player.rect.x -= g->player.speed * delta;
		g->renderData.backGroundSource.x -= g->backgroundScrollSpeed * delta;
	}
	if (IsKeyDown(KEY_S)) {
		g->player.rect.y += g->player.speed * delta;
		g->renderData.backGroundSource.y += g->backgroundScrollSpeed * delta;
	}
	if (IsKeyDown(KEY_D)) {
		g->player.rect.x += g->player.speed * delta;
		g->renderData.backGroundSource.x += g->backgroundScrollSpeed * delta;
	}
	if (IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		Vector2 mousePos = GetMousePosition();

		Projectile p;
		p.dest.x = g->player.rect.x;
		p.dest.y = g->player.rect.y;
		p.dest.width = 32.0f;
		p.dest.height = 16.0f;

		p.speed = 500.0f;
		p.rotation = atan2f(mousePos.y - g->player.rect.y,
							mousePos.x - g->player.rect.x) *
					 (180.0f / 3.141f);
		p.direction = Vector2Normalize(
			{mousePos.x - g->player.rect.x, mousePos.y - g->player.rect.y});
		g->playerProjectiles.push_back(p);
	}
}

void updateGame(Game *g, float delta) {
	updateEnemies(g, delta);
	updatePlayer(g, delta);
	updateCoins(g, delta, {10, 80});

	// Animations
	updateAnimation(&g->playerEnemyCollision, delta);
	updateAnimation(&g->eProjectileCollision, delta);
	updateAnimation(&g->pProjectileCollision, delta);
	updateAnimation(&g->playerDeath, delta);
	Rectangle dest;
	dest.x = 0.0f;
	dest.y = 0.0f;
	dest.width = 32.0f;
	dest.height = 32.0f;
	// Animations end

	g->waveAccumulator += delta;

	// Start from the end because some projectiles may be deleted
	// Update player projectiles
	for (int i = g->playerProjectiles.size() - 1; i >= 0; i--) {
		Projectile &p = g->playerProjectiles[i];

		if (Vector2Distance({p.dest.x, p.dest.y},
							{g->player.rect.x, g->player.rect.y}) > 1000.0f) {
			g->playerProjectiles.erase(g->playerProjectiles.begin() + i);
			continue;
		}

		p.dest.x += p.direction.x * p.speed * delta;
		p.dest.y += p.direction.y * p.speed * delta;
	}

	// Update enemy projectiles
	for (int i = g->enemyProjectiles.size() - 1; i >= 0; i--) {
		Projectile &p = g->enemyProjectiles[i];

		if (Vector2Distance({p.dest.x, p.dest.y},
							{g->player.rect.x, g->player.rect.y}) > 1000.0f) {
			g->enemyProjectiles.erase(g->enemyProjectiles.begin() + i);
			continue;
		}

		p.dest.x += p.direction.x * p.speed * delta;
		p.dest.y += p.direction.y * p.speed * delta;
	}

	// Check player projectiles vs enemy ships
	for (int i = g->enemies.size() - 1; i >= 0; i--) {
		// Check player colliding with enemies
		if (CheckCollisionRecs(g->enemies[i].dest, g->player.rect)) {
			dest.x = g->player.rect.x - 64.0f / 2.0f;
			dest.y = g->player.rect.y - 64.0f / 2.0f;
			dest.width = 64.0;
			dest.height = 64.0;
			g->playerEnemyCollision.dest = dest;
			g->playerEnemyCollision.isActive = true;

			// Need to continue because otherwise enemies[i] getsf
			// accessed which no longer exists
			g->player.health -= 5.0f;
			for (int j = 0; j < g->enemies[i].maxHealth / 2; j++) {
				spawnCoin(g, g->enemies[i]);
			}
			g->enemies.erase(g->enemies.begin() + i);
			continue;
		}

		for (int j = g->playerProjectiles.size() - 1; j >= 0; j--) {
			if (CheckCollisionRecs(g->enemies[i].dest,
								   g->playerProjectiles[j].dest)) {

				dest.x = g->enemies[i].dest.x - 32.0f / 2.0f;
				dest.y = g->enemies[i].dest.y - 32.0f / 2.0f;

				dest.width = 32.0;
				dest.height = 32.0;
				g->pProjectileCollision.dest = dest;
				g->pProjectileCollision.isActive = true;

				g->enemies[i].health--;
				g->playerProjectiles.erase(g->playerProjectiles.begin() + j);
			}
		}
	}

	// Check enemy projectiles with player
	for (int i = g->enemyProjectiles.size() - 1; i >= 0; i--) {
		if (CheckCollisionRecs(g->enemyProjectiles[i].dest, g->player.rect)) {
			dest.x = g->enemyProjectiles[i].dest.x;
			dest.y = g->enemyProjectiles[i].dest.y;
			dest.width = 48.0;
			dest.height = 48.0;
			g->eProjectileCollision.dest = dest;
			g->eProjectileCollision.isActive = true;

			g->player.health -= 1.0f;
			g->enemyProjectiles.erase(g->enemyProjectiles.begin() + i);
		}
	}

	if (g->player.health <= 0) {
		g->state = GAME_OVER;
	}
}

void renderGame(Game *g) {
	BeginDrawing();

	ClearBackground(BLACK);

	DrawTexturePro(g->renderData.backgroundTex, g->renderData.backGroundSource,
				   g->renderData.backGroundDest, {0.0f, 0.0f}, 0, WHITE);

	// Draw player projectiles
	for (int i = g->playerProjectiles.size() - 1; i >= 0; i--) {
		Projectile &p = g->playerProjectiles[i];
		DrawTexturePro(
			g->renderData.projectilesTex, g->renderData.playerProjectileSource,
			p.dest, {p.dest.width / 2, p.dest.height / 2}, p.rotation, WHITE);
	}

	// Draw enemies
	for (int i = g->enemies.size() - 1; i >= 0; i--) {
		Enemy &e = g->enemies[i];
		DrawTexturePro(g->renderData.spacehipsTex, e.source, e.dest,
					   {e.dest.width / 2, e.dest.height / 2}, e.rotation,
					   WHITE);

		// Enemy health bar
		DrawRectangle(e.dest.x - e.dest.width / 2, e.dest.y - 32.0f,
					  e.dest.width, 5, WHITE);
		float width = e.health / e.maxHealth * e.dest.width;
		DrawRectangle(e.dest.x - e.dest.width / 2, e.dest.y - 32.0f, width, 5,
					  RED);
	}

	for (int i = g->enemyProjectiles.size() - 1; i >= 0; i--) {
		Projectile &p = g->enemyProjectiles[i];
		DrawTexturePro(
			g->renderData.projectilesTex, g->renderData.enemyProjectileSource,
			p.dest, {p.dest.width / 2, p.dest.height / 2}, p.rotation, WHITE);
	}
	DrawTexturePro(g->renderData.choosableSpaceshipsTex,
				   g->renderData.playerSource, g->player.rect, g->player.origin,
				   g->player.rotation, WHITE);

	// Smoke
	for (int i = g->particles.size() - 1; i >= 0; i--) {
		Particle *p = &g->particles[i];
		float alpha = p->life / p->maxLife;

		Color smoke = {180, 180, 180, (unsigned char)(alpha * 180)};

		DrawCircleV(p->position, p->size, smoke);
	}

	// Health bar
	Rectangle rect;
	rect.x = 950;
	rect.y = 20;
	rect.width = 256;
	rect.height = 32;
	Rectangle source;
	source.x = 0;
	source.y = 0;
	source.width = g->renderData.healthBarTex.width;
	source.height = g->renderData.healthBarTex.height;
	DrawTexturePro(g->renderData.healthBarTex, source, rect, {0.0f, 0.0f}, 0,
				   WHITE);

	float width =
		((float)g->player.health / g->player.maxHealth) * (rect.width - 55);
	DrawRectangle(995, 29, width, 14, RED);

	char buf[32];
	snprintf(buf, sizeof(buf), "Projectiles: %d",
			 (int)g->playerProjectiles.size() + g->enemyProjectiles.size());
	DrawText(buf, 10, 10, 20, WHITE);
	snprintf(buf, sizeof(buf), "Enemies: %d", (int)g->enemies.size());
	DrawText(buf, 10, 30, 20, WHITE);
	snprintf(buf, sizeof(buf), "Next Wave: %.1f ", g->timeToNexWaveDisplay);
	DrawText(buf, 10, 50, 20, WHITE);

	// Draw coin
	DrawTextureEx(g->renderData.coinTex, {10, 80}, 0, 0.6, WHITE);
	snprintf(buf, sizeof(buf), ": %d", g->money);
	DrawText(buf, 42, 80, 20, WHITE);
	for (const Coin &c : g->coins) {
		DrawTextureEx(g->renderData.coinTex, c.position, 0.0f,
					  0.25f, // Scale anpassen
					  WHITE);
	}

	renderAnimation(&g->playerEnemyCollision, &g->animationTextureAtlas);
	renderAnimation(&g->eProjectileCollision, &g->animationTextureAtlas);
	renderAnimation(&g->pProjectileCollision, &g->animationTextureAtlas);
	renderAnimation(&g->playerDeath, &g->animationTextureAtlas);
	EndDrawing();
}

void renderGameOverScreen(Game *g) {
	BeginDrawing();
	ClearBackground(BLACK);
	DrawTexturePro(g->renderData.backgroundTex, g->renderData.backGroundSource,
				   g->renderData.backGroundDest, {0.0f, 0.0f}, 0, WHITE);
	const char *gameOver = "GAME OVER";
	const char *pressSpace = "Press space to reset";

	DrawText(gameOver, g->width / 2 - MeasureText(gameOver, 40) / 2,
			 g->height / 2 - 80, 40, WHITE);
	DrawText(pressSpace, g->width / 2 - MeasureText(pressSpace, 40) / 2,
			 g->height / 2 - 40, 40, WHITE);
	if (IsKeyPressed(KEY_SPACE)) {
		resetGame(g);
	}
	EndDrawing();
}

void updateEnemies(Game *g, float delta) {
	for (int i = g->enemies.size() - 1; i >= 0; i--) {
		Enemy &e = g->enemies[i];
		if (e.health <= 0) {
			for (int j = 0; j < e.maxHealth / 2; j++) {
				spawnCoin(g, e);
			}
			g->enemies.erase(g->enemies.begin() + i);
			continue;
		}
		Vector2 direction = Vector2Normalize(
			{e.dest.x - g->player.rect.x, e.dest.y - g->player.rect.y});
		direction *= -1;
		e.direction = direction;
		e.dest.x += direction.x * e.speed * delta;
		e.dest.y += direction.y * e.speed * delta;

		e.rotation = atan2(direction.y, direction.x);
		e.enemyShootAccumulator += delta;
		if (e.enemyShootAccumulator >= e.enemyShootTimer) {
			Projectile p;
			p.dest.x = e.dest.x;
			p.dest.y = e.dest.y;
			p.dest.width = 16.0f;
			p.dest.height = 16.0f;
			p.speed = 500.0f;

			Vector2 direction = {g->player.rect.x - e.dest.x,
								 g->player.rect.y - e.dest.y};

			p.rotation = atan2f(direction.y, direction.x) * (180.0f / 3.141f);
			p.direction = Vector2Normalize(direction);
			g->enemyProjectiles.push_back(p);
			e.enemyShootAccumulator = 0.0f;
		}
	}

	// Handle enemy waves
	g->timeToNexWaveDisplay -= delta;
	if (g->waveAccumulator >= g->timeToNextWave || g->initialWave) {
		g->initialWave = false;
		int side = GetRandomValue(0, 3); // 0=oben, 1=unten, 2=links, 3 = rechts

		for (int i = 0; i < g->enemyWaveCount; i++) {

			Enemy e;
			int randX = GetRandomValue(0, 2);
			int randY = GetRandomValue(0, 1);
			e.source =
				g->renderData.shipAtlas.extractRectangle(randX, randY, 1, 1);
			e.direction = {1.0f, 1.0f};
			e.dest.width = 64.0f;
			e.dest.height = 64.0f;
			e.health = GetRandomValue(2, 8);
			e.maxHealth = e.health;
			e.enemyShootAccumulator = 0.0f;

			e.dest.x = 100.0f;
			e.dest.y = 100.0f;

			// Spwawn enemy outside the screen
			switch (side) {
				case 0:
					e.dest.x = GetRandomValue(0, g->width);
					e.dest.y = -64.0f;
					break;
				case 1:
					e.dest.x = GetRandomValue(0, g->width);
					e.dest.y = g->height;
					break;
				case 2:
					e.dest.x = -64.0f;
					e.dest.y = GetRandomValue(0, g->height);
					break;
				case 3:
					e.dest.x = g->width;
					e.dest.y = GetRandomValue(0, g->height);
					break;
			}
			e.rotation = 0.0f;
			e.speed = 250.0f;
			g->enemies.push_back(e);
		}

		// Update for the next wave
		g->waveAccumulator = 0;
		g->timeToNextWave -= 0.5;
		g->timeToNexWaveDisplay = g->timeToNextWave;
		g->enemyWaveCount += 2;
	}
}

void updatePlayer(Game *g, float deltaTime) {
	g->player.rect.y = CLAMP(g->player.rect.y, 32, g->height - 32);
	g->player.rect.x = CLAMP(g->player.rect.x, 32, g->width - 32);

	float maxX = g->renderData.backgroundTex.width -
				 g->renderData.backGroundSource.width;
	float maxY = g->renderData.backgroundTex.height -
				 g->renderData.backGroundSource.height;

	g->renderData.backGroundSource.x =
		CLAMP(g->renderData.backGroundSource.x, 0, maxX);
	g->renderData.backGroundSource.y =
		CLAMP(g->renderData.backGroundSource.y, 0, maxY);
	Vector2 mousePos = GetMousePosition();

	Vector2 shipPos = {g->player.rect.x, g->player.rect.y};
	float dx = mousePos.x - shipPos.x;
	float dy = mousePos.y - shipPos.y;
	g->player.rotation = atan2f(dy, dx) * (180.0f / 3.141f) + 90.0f;

	// Calculate normalized forward direction
	Vector2 forward = Vector2Normalize({dx, dy});

	// Spawn smoke particles at the engine position
	float exhaustDistance = 30.0f;

	Vector2 exhaustPos = {shipPos.x - forward.x * exhaustDistance,
						  shipPos.y - forward.y * exhaustDistance};
	// Spawn one particle every frame
	Particle p;
	p.life = 2.0f;
	p.maxLife = 2.0f;

	p.position = exhaustPos;

	// Shoot particles backwards
	p.velocity = {-forward.x * (float)GetRandomValue(400, 800),
				  -forward.y * (float)GetRandomValue(400, 800)};

	// Add random spread
	p.velocity.x += (float)GetRandomValue(-20, 20);
	p.velocity.y += (float)GetRandomValue(-20, 20);

	p.size = (float)GetRandomValue(2, 5);

	g->particles.push_back(p);

	// Update all particles
	for (auto it = g->particles.begin(); it != g->particles.end();) {
		it->life -= deltaTime;

		if (it->life <= 0.0f) {
			it = g->particles.erase(it);
			continue;
		}

		// Move particle
		it->position.x += it->velocity.x * deltaTime;
		it->position.y += it->velocity.y * deltaTime;

		// Smoke expands over time
		it->size += 15.0f * deltaTime;

		// Slow down particle movement
		it->velocity.x *= 0.98f;
		it->velocity.y *= 0.98f;

		++it;
	}
}

void resetGame(Game *g) {
	g->enemies.clear();
	g->enemyProjectiles.clear();
	g->playerProjectiles.clear();
	g->waveAccumulator = 0;

	g->money = 0;
	g->player.rect.x = g->width / 2;
	g->player.rect.y = g->height / 2;
	g->player.rect.width = 64.0f;
	g->player.rect.height = 64.0f;
	g->player.speed = 500.0f;
	g->player.health = 100;
	g->player.maxHealth = 100.0f;
	g->player.origin = {g->player.rect.width / 2, g->player.rect.height / 2};
	g->player.rotation = 0.0f;
	g->state = IN_MENU;
}

void resetPlayer(Game *g, int tileIndex) {
	g->renderData.playerSource =
		g->renderData.shipAtlas.extractRectangle(tileIndex, 0, 1, 1);
}

void spawnCoin(Game *game, Enemy e) {
	Coin coin;
	coin.position = {e.dest.x, e.dest.y};

	float angle = GetRandomValue(0, 360) * DEG2RAD;
	coin.speed = GetRandomValue(50, 150);

	coin.velocity = {cosf(angle) * coin.speed, sinf(angle) * coin.speed};

	coin.life = 0.0f;
	coin.flyingToUI = false;
	game->coins.push_back(coin);
}

void updateCoins(Game *game, float deltaTime, Vector2 coinTarget) {
	for (int i = game->coins.size() - 1; i >= 0; i--) {
		Coin *c = &game->coins[i];

		c->life += deltaTime;

		if (c->life < 0.5f) {
			c->position.x += c->velocity.x * deltaTime;
			c->position.y += c->velocity.y * deltaTime;
		} else {
			Vector2 dir =
				Vector2Normalize(Vector2Subtract(coinTarget, c->position));

			c->position.x += dir.x * c->speed * deltaTime;
			c->position.y += dir.y * c->speed * deltaTime;

			c->speed += 1000.0f * deltaTime;

			if (Vector2Distance(c->position, coinTarget) < 25.0f) {
				game->money++;
				game->coins.erase(game->coins.begin() + i);
			}
		}
	}
}