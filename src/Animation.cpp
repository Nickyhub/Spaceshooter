#include "Animation.h"
#include <stdio.h>

void createAnimation(Animation *animation, TextureAtlas atlas,
					 unsigned int xInitialSprite, unsigned int yInitialSprite,
					 unsigned int atlasWidth, unsigned int atlasHeight,
					 unsigned int numberOfSprites, float timePerSprite) {
	animation->atlas = atlas;
	animation->isActive = false;
	animation->atlasWidth = atlasWidth;
	animation->atlasHeight = atlasHeight;
	animation->xCurrentSprite = 0;
	animation->yCurrentSprite = 0;
	animation->xInitialSprite = xInitialSprite;
	animation->yInitialSprite = yInitialSprite;
	animation->numberOfSprites = numberOfSprites;

	animation->source.x = xInitialSprite * animation->atlas.tilewidth;
	animation->source.y = yInitialSprite * animation->atlas.tileheight;
	animation->source.width = animation->atlas.tilewidth;
	animation->source.height = animation->atlas.tileheight;

	animation->timeAccumulator = 0;
	animation->timePerSprite = timePerSprite;
}

void updateAnimation(Animation *animation, float delta) {
	if (animation->isActive) {
		animation->timeAccumulator += delta;
		if (animation->timeAccumulator >= animation->timePerSprite) {
			animation->timeAccumulator = 0;

			// Advance indices to the next animation frame
			animation->xCurrentSprite =
				(animation->xCurrentSprite + 1) % animation->atlasWidth;

			// Shift the row if x wraps around to zero again
			if (animation->xCurrentSprite % animation->atlasWidth == 0) {
				animation->yCurrentSprite += 1;
				animation->yCurrentSprite %= animation->atlasHeight;
			}

			animation->source = animation->atlas.extractRectangle(
				animation->xCurrentSprite, animation->yCurrentSprite, 1, 1);

			animation->source.x +=
				animation->atlas.tilewidth * animation->xInitialSprite;
			animation->source.y +=
				animation->atlas.tileheight * animation->yInitialSprite;

			animation->currentSpriteIndex++;
			if (animation->currentSpriteIndex >= animation->numberOfSprites) {
				animation->isActive = false;
				animation->currentSpriteIndex = 0;
				// TODO Set inactive if the animation should only play once
			}
		}
	}
}

void renderAnimation(Animation *animation, Texture2D *atlasTexture) {
	if (animation->isActive) {
		DrawTexturePro(*atlasTexture, animation->source, animation->dest,
					   Vector2{0.0f, 0.0f}, 0, WHITE);
	}
}
