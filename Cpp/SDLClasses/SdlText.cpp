#include "SdlText.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SdlText::SdlText()
{
	m_pkSelf = NULL;
	m_pkFont = NULL;
}

SdlText::~SdlText()
{

}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void SdlText::setPos(unsigned int uiX, unsigned int uiY)
{
	m_kPos.x = uiX;
	m_kPos.y = uiY;
}

void SdlText::setColors(unsigned int uiRcolor, unsigned int uiGcolor, unsigned int uiBcolor)
{
	m_kColor.r = uiRcolor;
	m_kColor.g = uiGcolor;
	m_kColor.b = uiBcolor;
}

void SdlText::setFont(TTF_Font *pkFont)
{
	m_pkFont = pkFont;
}

void SdlText::setText(const char *pcText)
{
	m_kText = pcText;
}
	
void SdlText::show(SDL_Surface *pkSurface)
{
	m_pkSelf = TTF_RenderText_Solid(m_pkFont, m_kText.c_str(), m_kColor);
	if (m_pkSelf != NULL)
	{
		m_kPos.w = m_pkSelf->w;
		m_kPos.h = m_pkSelf->h;
		SDL_FillRect(pkSurface, &m_kPos, 0);
		SDL_BlitSurface(m_pkSelf, NULL, pkSurface, &m_kPos);
		SDL_UpdateRect(pkSurface, m_kPos.x, m_kPos.y, m_kPos.w, m_kPos.h );
		SDL_FreeSurface(m_pkSelf);
		m_pkSelf = NULL;
	}
}