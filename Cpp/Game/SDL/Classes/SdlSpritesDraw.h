#ifndef SDL_SPRITE_DRAW_H
#define SDL_SPRITE_DRAW_H

#include "..\Include\SDL.h"
#include "SDLSprite.h"
#include "SDLCamera.h"

class SdlSpritesDraw
{
private:
	TSdlSprite
		*m_pkSprites,
		*m_pkLastSprite;

protected:
		
public:
	SdlSpritesDraw();
	virtual ~SdlSpritesDraw();
	void add(TSdlSprite *pkSprite);
	void draw(TSdlCamera *pkCamera);
};

#endif
