#include "SdlSprite.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SdlSprite::SdlSprite()
{
	m_pkNext = NULL;
	m_pkDestinationSurface = NULL;
	m_pkSelfSurface = NULL;
	m_pkBackgroundSurface = NULL;
	m_bIsTransparent = false;
	m_bInitFlag = false;
	m_bHasMoved = false;
	m_bDestinationSurfaceRefresh = false;
}

SdlSprite::~SdlSprite()
{
	SDL_FreeSurface(m_pkSelfSurface);
	SDL_FreeSurface(m_pkBackgroundSurface);
}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

bool SdlSprite::loadBmp(const char *pcBmpFile, bool bTransparent, unsigned int uiR, unsigned int uiG, unsigned int uiB)
{
	m_pkSelfSurface = SDL_LoadBMP(pcBmpFile);
	m_bIsTransparent = bTransparent;
	m_uiColorKeyR = uiR;
	m_uiColorKeyG = uiG;
	m_uiColorKeyB = uiB;
	return (m_pkSelfSurface != NULL);
}

bool SdlSprite::init(SDL_Surface *pkDestinationSurface)
{
	m_pkDestinationSurface = pkDestinationSurface;
	m_bInitFlag = (m_pkSelfSurface != NULL && m_pkDestinationSurface != NULL);
	if (m_bInitFlag)
	{
		m_kPosition.w = m_pkSelfSurface->w;
		m_kPosition.h = m_pkSelfSurface->h;
		m_pkSelfSurface = SDL_ConvertSurface(m_pkSelfSurface, m_pkDestinationSurface->format, SDL_SRCCOLORKEY);
		m_bInitFlag = (m_pkSelfSurface != NULL);
		if (m_bInitFlag && m_bIsTransparent)
		{
			m_bInitFlag = (SDL_SetColorKey(
								m_pkSelfSurface, 
								(SDL_SRCCOLORKEY | SDL_RLEACCEL), 
								SDL_MapRGB(m_pkSelfSurface->format, m_uiColorKeyR, m_uiColorKeyG, m_uiColorKeyB)) != -1);
		}
	}
	return m_bInitFlag;
}


void SdlSprite::setSpritePos(unsigned int uiX, unsigned int uiY)
{
	m_kPosition.x = uiX;
	m_kPosition.y = uiY;
	m_uiX = m_kPosition.x + m_kPosition.w / 2;
	m_uiY = m_kPosition.y + m_kPosition.h / 2;
}

void SdlSprite::setMidPos(unsigned int uiX, unsigned int uiY)
{
	m_uiX = uiX;
	m_uiY = uiY;
	m_kPosition.x = m_uiX - m_kPosition.w / 2;
	m_kPosition.y = m_uiY - m_kPosition.h / 2;
}

void SdlSprite::resetLastPos()
{
	m_kLastPosition.x = m_kPosition.x;
	m_kLastPosition.y = m_kPosition.y;
}


void SdlSprite::draw(bool bDestinationSurfaceRefresh)
{
	bool bHasMoved = ( (m_kPosition.x != m_kLastPosition.x ) ||
					   (m_kPosition.y != m_kLastPosition.y ) );
	if (bHasMoved)
		bDestinationSurfaceRefresh = true;

	// restore background
	if (bHasMoved &&  m_pkBackgroundSurface != NULL )
	{
		SDL_BlitSurface(m_pkBackgroundSurface, NULL, m_pkDestinationSurface, &m_kLastPosition);
		if (bDestinationSurfaceRefresh)
			SDL_UpdateRects(m_pkDestinationSurface, 1, &m_kLastPosition);
	}
	if (bDestinationSurfaceRefresh)
	{
		// create background (tricky way)
		if (m_pkBackgroundSurface == NULL)
			m_pkBackgroundSurface = SDL_ConvertSurface(m_pkSelfSurface, m_pkSelfSurface->format, SDL_SRCCOLORKEY);
		// save background
		SDL_BlitSurface(m_pkDestinationSurface, &m_kPosition, m_pkBackgroundSurface, NULL);
		// show
		SDL_BlitSurface(m_pkSelfSurface, NULL, m_pkDestinationSurface, &m_kPosition);
		if (bDestinationSurfaceRefresh)
			SDL_UpdateRects(m_pkDestinationSurface, 1, &m_kPosition);
		// update last location

		m_kLastPosition.x = m_kPosition.x;
		m_kLastPosition.y = m_kPosition.y;
		//m_bForceUpdate = false;
	}
}
