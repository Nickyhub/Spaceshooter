#pragma once

#include "TextureAtlas.h"
#include <raylib.h>

// This assumes the animation fills the whole texture atlas
typedef struct Animation {
	TextureAtlas atlas;

	Rectangle source;
	Rectangle dest;

	unsigned int atlasWidth;
	unsigned int atlasHeight;
	unsigned int numberOfSprites;
	unsigned int currentSpriteIndex;

	unsigned int xCurrentSprite;
	unsigned int yCurrentSprite;

	unsigned int xInitialSprite;
	unsigned int yInitialSprite;

	bool isActive;
	float timePerSprite;
	float timeAccumulator;

} Animation;

void createAnimation(Animation *animation, TextureAtlas atlas,
					 unsigned int xInitialSprite, unsigned int yInitialSprite,
					 unsigned int atlasWidth, unsigned int atlasHeight,
					 unsigned int numberOfSprites, float timePerSprite);

void setAnimationActive(Animation *animation, bool active);

void updateAnimation(Animation *animation, float delta);

void renderAnimation(Animation *animation, Texture2D *atlasTexture);