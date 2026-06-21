#include "SdlSpritesDraw.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SdlSpritesDraw::SdlSpritesDraw()
{
	m_pkSprites = NULL;
	m_pkLastSprite = NULL;
}

SdlSpritesDraw::~SdlSpritesDraw()
{

}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void SdlSpritesDraw::add(TSdlSprite *pkSprite)
{
	if (m_pkSprites == NULL)
	{
		m_pkSprites = pkSprite;
		m_pkLastSprite = m_pkSprites;
	}
	else
	{
		m_pkLastSprite->m_pkNext = pkSprite;
		m_pkLastSprite = m_pkLastSprite->m_pkNext;
	}
}

void SdlSpritesDraw::draw(TSdlCamera *pkCamera)
{
	TSdlSprite
		*pkSprite = m_pkSprites;

	/*
	while (pkSprite != NULL)
	{

		pkSprite->m_bHasMoved = 
			( (pkSprite->m_kPosition.x != pkSprite->m_kLastPosition.x ) ||
			  (pkSprite->m_kPosition.y != pkSprite->m_kLastPosition.y ) );
		if (pkSprite->m_bHasMoved)
			pkSprite->m_bDestinationSurfaceRefresh = true;
		pkSprite = pkSprite->m_pkNext;
	}

	// restore background
	pkSprite = m_pkSprites;
	while (pkSprite != NULL)
	{
		if (pkSprite->m_bHasMoved &&  (pkSprite->m_pkBackgroundSurface != NULL) )
		{
			SDL_BlitSurface(pkSprite->m_pkBackgroundSurface, NULL, pkSprite->m_pkDestinationSurface, &(*pkSprite).m_kLastPosition);
			//if (pkSprite->m_bDestinationSurfaceRefresh)
			SDL_UpdateRect(pkSprite->m_pkDestinationSurface, pkSprite->m_kLastPosition.x, pkSprite->m_kLastPosition.y, pkSprite->m_kPosition.w, pkSprite->m_kPosition.h );
		}
		pkSprite = pkSprite->m_pkNext;
	}
	
	// (create) and save
	pkSprite = m_pkSprites;
	while (pkSprite != NULL)
	{
		if ((pkSprite->m_bDestinationSurfaceRefresh) || (pkSprite->m_pkBackgroundSurface == NULL) )
		{
			// create background (tricky way)
			if (pkSprite->m_pkBackgroundSurface == NULL)
				pkSprite->m_pkBackgroundSurface = SDL_ConvertSurface(pkSprite->m_pkSelfSurface, pkSprite->m_pkSelfSurface->format, SDL_SRCCOLORKEY);
			// save background
			SDL_BlitSurface(pkSprite->m_pkDestinationSurface, &(*pkSprite).m_kPosition, pkSprite->m_pkBackgroundSurface, NULL);
		}
		pkSprite = pkSprite->m_pkNext;
	}
		
	// show
	pkSprite = m_pkSprites;
	while (pkSprite != NULL)
	{
		if (pkSprite->m_bDestinationSurfaceRefresh)
		{
			SDL_BlitSurface(pkSprite->m_pkSelfSurface, NULL, pkSprite->m_pkDestinationSurface, &(*pkSprite).m_kPosition);
			SDL_UpdateRect(pkSprite->m_pkDestinationSurface,  pkSprite->m_kLastPosition.x, pkSprite->m_kLastPosition.y, pkSprite->m_kPosition.w, pkSprite->m_kPosition.h );
			// update last location

			pkSprite->m_kLastPosition.x = pkSprite->m_kPosition.x;
			pkSprite->m_kLastPosition.y = pkSprite->m_kPosition.y;
			//m_bForceUpdate = false;
		}
		pkSprite = pkSprite->m_pkNext;
	}
	*/

	pkSprite = m_pkSprites;
	while (pkSprite != NULL)
	{
		// world-camera transformation
		pkSprite->m_kTargetPos.x = pkSprite->m_kPosition.x -pkCamera->x();
		pkSprite->m_kTargetPos.y = pkSprite->m_kPosition.y -pkCamera->y();
		//
		SDL_BlitSurface(pkSprite->m_pkSelfSurface, NULL, pkSprite->m_pkDestinationSurface, &(*pkSprite).m_kTargetPos);
		//SDL_UpdateRect(pkSprite->m_pkDestinationSurface,  pkSprite->m_kPosition.x, pkSprite->m_kPosition.y, pkSprite->m_kPosition.w, pkSprite->m_kPosition.h );
		pkSprite = pkSprite->m_pkNext;
	}
}