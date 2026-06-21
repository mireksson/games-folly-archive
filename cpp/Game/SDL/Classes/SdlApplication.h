#ifndef SDL_APPLICATION_H
#define SDL_APPLICATION_H

#include "..\Include\SDL.h"

typedef class SdlApplication TSdlApplication;

class SdlApplication  
{
private:
	bool
		m_bClose;
	SDL_Event 
		m_kEvent;
	unsigned int
		m_uiNow;
protected:

	SdlApplication
		*m_pkApp;
	int
		m_iExitCode;

	unsigned int
		m_uiHRes, 
		m_uiVRes, 
		m_uiColDepth, 
		m_uiVideoFlags;

	SDL_Surface
		*m_pkScreen;

	bool initVideo();
	void run();

public:
	SdlApplication();
	virtual ~SdlApplication();

	virtual void onInit();
	virtual void onInitFail();
	virtual void onInitDone();
	virtual void onIdle(unsigned int uiTime);
	virtual void onQuitRequest(bool &bAllowClose);
	virtual void onClose();

	virtual void onMouseButtonUp(unsigned int uiButton, unsigned int uiX, unsigned int uiY);

	int exitCode();

};

#endif
