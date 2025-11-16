#include "SdlApplication.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SdlApplication::SdlApplication()
{
	m_pkApp = this;
	// run(); 
}

SdlApplication::~SdlApplication()
{
	SDL_Quit();
}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////

bool SdlApplication::initVideo()
{
	SDL_Init(SDL_INIT_VIDEO);
	m_pkScreen = SDL_SetVideoMode(m_uiHRes, m_uiVRes, m_uiColDepth, m_uiVideoFlags);
	return (m_pkScreen != NULL);
}

void SdlApplication::run()
{
	m_pkApp->onInit();
	m_bClose = !initVideo();
	if (!m_bClose)
		m_pkApp->onInitDone();
	else
		m_pkApp->onInitFail();
	while (!m_bClose)
	{
		m_uiNow = SDL_GetTicks();
		m_pkApp->onIdle(m_uiNow);

		while (SDL_PollEvent(&m_kEvent))
		{	
			switch (m_kEvent.type)
			{
			// System events
			case SDL_QUIT:
				m_pkApp->onQuitRequest(m_bClose);
				break;
			case SDL_MOUSEBUTTONUP:
				m_pkApp->onMouseButtonUp(m_kEvent.button.button, m_kEvent.button.x, m_kEvent.button.y);
				break;
			}
		}
	}
	m_pkApp->onClose();
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////


void SdlApplication::onInit()
{
}

void SdlApplication::onInitFail()
{
}

void SdlApplication::onInitDone()
{
}

void SdlApplication::onIdle(unsigned int uiTime)
{
}

void SdlApplication::onQuitRequest(bool &bAllowClose)
{
}

void SdlApplication::onClose()
{
}

int SdlApplication::exitCode()
{
	return m_iExitCode;
}


void SdlApplication::onMouseButtonUp(unsigned int uiButton, unsigned int uiX, unsigned int uiY)
{
}