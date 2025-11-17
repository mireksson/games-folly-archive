#ifndef SDL_SPRITE_H
#define SDL_SPRITE_H

#include "..\Include\SDL.h"

typedef class SdlSprite TSdlSprite;

class SdlSpritesDraw;

class SdlSprite  
{
private:
	TSdlSprite
		*m_pkNext;
	SDL_Surface
		*m_pkDestinationSurface,
		*m_pkSelfSurface,
		*m_pkBackgroundSurface;
	SDL_Rect
		m_kPosition,
		m_kLastPosition,
		m_kTargetPos;
	bool
		m_bIsTransparent,
		m_bInitFlag,
		m_bHasMoved,
		m_bDestinationSurfaceRefresh;
	unsigned int
		m_uiColorKeyR,
		m_uiColorKeyG,
		m_uiColorKeyB,
		m_uiX,
		m_uiY;

protected:

		
public:
	SdlSprite();
	virtual ~SdlSprite();

	// SDL_Rect *position() { return &m_kPosition; }

	unsigned int x() { return m_kPosition.x; }
	unsigned int y() { return m_kPosition.y; }
	unsigned int width() { return m_kPosition.w; }
	unsigned int height() { return m_kPosition.h; }

	unsigned int midX() { return m_uiX; }
	unsigned int midY() { return m_uiY; }

	bool loadBmp(const char *pcBmpFile, bool bTransparent = false, unsigned int uiR = 0, unsigned int uiG = 0, unsigned int uiB = 0);
	bool init(SDL_Surface *pkDestinationSurface);
	
	void setSpritePos(unsigned int uiX, unsigned int uiY);
	void setMidPos(unsigned int uiX, unsigned int uiY);

	void resetLastPos();
	
	void draw(bool bDestinationSurfaceRefresh);

	TSdlSprite *next() { return m_pkNext; }

	friend SdlSpritesDraw;
};

#endif
