#ifndef SDL_CAMERA_H
#define SDL_CAMERA_H

#include "..\Include\SDL.h"

typedef class SdlCamera TSdlCamera;

class SdlCamera  
{
private:
	SDL_Rect
		m_kPos,
		m_kSelfRec;
	SDL_Surface
		*m_pkSelfSurface,
		*m_pkWorldSurface;
	bool
		m_bAttached;
protected:

public:
	SdlCamera();
	virtual ~SdlCamera();

	unsigned int x() { return m_kPos.x; };
	unsigned int y() { return m_kPos.y; };
	unsigned int w() { return m_kPos.w; };
	unsigned int h() { return m_kPos.h; };

	void attach(SDL_Surface *pkSelfSurface, SDL_Surface *pkWorldSurface);
	void update(unsigned int uiWorldXPos, unsigned int uiWorldYPos, bool bRefresh = true);
	void refresh();

};

#endif
