#ifndef FOLLY_H
#define FOLLY_H

#include "SDL\Classes\SdlApplication.h"
#include "SDL\Classes\SdlCamera.h"
#include "SDL\Classes\SdlSpritesDraw.h"
#include "SDL\Classes\SdlText.h"
#include "Terrain\terrain.h"
#include "Walker\walker.h"

#include <string>
#include <fstream>

#include "SDL\Include\Tff\SDL_ttf.h"
#include "StrClasses\StrTree.h"

using namespace std;

typedef list <Twalker*> TWolfList;


class folly : public TSdlApplication
{
private:

	TStrTree 
		kConfig;

	unsigned int
		m_uiFrameTimeWait,
		m_uiTime,
		m_ui1SecTime,
		m_uiFPS;

	Tterrain
		m_kTerrain;

	TSdlCamera
		m_kCamera;

	SdlSpritesDraw
		m_kDrawSprites;

	Twalker
		m_kCheep;

	TWolfList
		m_kWolfList;


	TTF_Font
		*m_pkFont;
	char 
		m_pcText[255];
	string 
		m_kText;
	SdlText
		m_kFPS,
		m_kFollyPos,
		m_kCameraPos;

public:
	folly(int argc, char* argv[]);
	virtual ~folly();

	// events
	void onInit();
	void onInitFail();
	void onInitDone();
	void onIdle(unsigned int uiTime);
	void onQuitRequest(bool &bAllowClose);
	void onClose();
	void onMouseButtonUp(unsigned int uiButton, unsigned int uiX, unsigned int uiY);

};

#endif
