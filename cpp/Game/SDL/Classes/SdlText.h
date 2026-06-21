#ifndef SDL_TEXT_H
#define SDL_TEXT_H

#include "..\Include\SDL.h"
#include "..\Include\Tff\SDL_ttf.h"
#include <string>

using namespace std;

class SdlText
{
private:
	string
		m_kText;
	SDL_Surface 
		*m_pkSelf;
	SDL_Rect
		m_kPos;
	SDL_Color
		m_kColor;
	TTF_Font 
		*m_pkFont;

protected:
		
public:
	SdlText();
	virtual ~SdlText();

	void setPos(unsigned int uiX, unsigned int uiY);
	void setColors(unsigned int uiRcolor, unsigned int uiGcolor, unsigned int uiBcolor);
	void setFont(TTF_Font *pkFont);
	void setText(const char *pcText);
	void show(SDL_Surface *pkSurface);
};

#endif
