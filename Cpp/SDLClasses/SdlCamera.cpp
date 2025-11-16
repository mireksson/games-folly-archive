#include "SdlCamera.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SdlCamera::SdlCamera()
{
	m_pkSelfSurface = NULL;
	m_pkWorldSurface = NULL;
	m_bAttached = false;
}

SdlCamera::~SdlCamera()
{
	
}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void SdlCamera::attach(SDL_Surface *pkSelfSurface, SDL_Surface *pkWorldSurface)
{
	m_pkSelfSurface = pkSelfSurface;
	m_pkWorldSurface = pkWorldSurface;
	m_bAttached = (m_pkSelfSurface != NULL && m_pkWorldSurface != NULL);
	if (m_bAttached)
	{
		m_kPos.w = m_pkSelfSurface->w;
		m_kPos.h = m_pkSelfSurface->h;
		m_kSelfRec.x = 0;
		m_kSelfRec.y = 0;
		m_kSelfRec.w = m_pkSelfSurface->w;
		m_kSelfRec.h = m_pkSelfSurface->h;
	}
}

void SdlCamera::update(unsigned int uiWorldXPos, unsigned int uiWorldYPos, bool bRefresh)
{
	if (m_bAttached)
	{
		m_kPos.x = uiWorldXPos - m_kPos.w / 2; 
		m_kPos.y = uiWorldYPos - m_kPos.h / 2;
	
		if (m_kPos.x < 0)
			m_kPos.x = 0;
		if (m_kPos.y < 0)
			m_kPos.y = 0;
		if (m_kPos.x + m_kPos.w > m_pkWorldSurface->w)
			m_kPos.x = m_pkWorldSurface->w - m_pkSelfSurface->w;
		if (m_kPos.y + m_kPos.h > m_pkWorldSurface->h)
			m_kPos.y = m_pkWorldSurface->h - m_pkSelfSurface->h;

		SDL_BlitSurface(m_pkWorldSurface, &m_kPos, m_pkSelfSurface, NULL);
		if (bRefresh)
			SDL_UpdateRect(m_pkSelfSurface, 0, 0, m_pkSelfSurface->w, m_pkSelfSurface->h );
	}
}

void SdlCamera::refresh()
{
	SDL_UpdateRect(m_pkSelfSurface, 0, 0, m_pkSelfSurface->w, m_pkSelfSurface->h );
}