#include "folly.h"
#include "time.h"

const char *pcConfigFile = "Folly.cfg";

//const unsigned int TIMER_INTERVAL = 16; // ~62 frame rate

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


folly::folly(int argc, char* argv[])
{
	run();
}

folly::~folly()
{

}

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Events / Public
//////////////////////////////////////////////////////////////////////

void folly::onInit()
{
	m_uiHRes = 800; //1024;
	m_uiVRes = 600; //768;
	m_uiFrameTimeWait = 1000 / 60;

	m_uiColDepth = 16;
	m_uiVideoFlags = SDL_HWSURFACE|SDL_ANYFORMAT;
	kConfig.LoadFromFile(pcConfigFile);

	kConfig.Open("Folly",false);
	string kFileName = kConfig.ReadKey("FontFile");
	TTF_Init();
	m_pkFont = NULL;
	m_pkFont = TTF_OpenFont(kFileName.c_str(), 10);

	//m_pkTerrain = NULL;
}	


//------------------------------------------------------------------------------------------------------//

void folly::onInitFail()
{
}

//------------------------------------------------------------------------------------------------------//

void folly::onInitDone()
{
	m_uiFPS = 0;

	m_kTerrain.loadTextures();

	kConfig.Open("Folly",false);
	string kFileName = kConfig.ReadKey("TerrainFile");

	m_kTerrain.init(kFileName.c_str(), m_pkScreen->format, 24);
	m_kTerrain.linkNeighboors();

	m_kCheep.loadBmp(".\\images\\folly.bmp", true, 0, 255, 0);
	m_kCheep.init( m_pkScreen );
	m_kCheep.moveToInd(&m_kTerrain, 1, 1);

	m_kCheep.setSpeed(1.2f); // tiles per second

	//m_kCheep.setPosition( m_kCheep.x()+ 10 , m_kCheep.y() + 10 );
	m_kCheep.resetLastPos();
	

	m_kDrawSprites.add( &m_kCheep );
	
	
	m_kWolfList.clear();
	unsigned int uiWolfs = atoi( kConfig.ReadKey("Wolfs") );

	srand( (unsigned)time( NULL ) );
	for (unsigned int ui=0; ui<uiWolfs; ui++)
	{
		Twalker *pkWalker = new Twalker;
		pkWalker->loadBmp(".\\images\\wolf.bmp", true, 0, 255, 0);
		pkWalker->init( m_pkScreen );
		pkWalker->setSpeed(1.0f);  // tiles per second
		pkWalker->checkPointsEnabled(true);
		
		/*
		kConfig.Open("", false);
		kConfig.Open(kWolfs[ui].c_str(), false);
		string kWolfConfig = kConfig.ReadKey("CheckPoints");
		TStrIndex kWolfsCheckPoints(kWolfConfig.c_str(),'#');

		for (unsigned int uiCPnum=0; uiCPnum<kWolfsCheckPoints.Count(); uiCPnum++)
		{
			TStrIndex kWolfsCheckPoint(kWolfsCheckPoints[uiCPnum].c_str(),',');
			TCheckPoint checkPoint;
			kWolfsCheckPoint.uiInt(0, checkPoint.m_uiX);
			kWolfsCheckPoint.uiInt(1, checkPoint.m_uiY);
			pkWalker->checkPoints()->push_back(checkPoint);
			//if (uiCPnum == 0)
				//pkWalker->moveToPos(&m_kTerrain, m_kTerrain.nodeSize() * checkPoint.m_uiX, m_kTerrain.nodeSize() * checkPoint.m_uiY);
		}
		*/

		m_kWolfList.push_back(pkWalker);

		bool bNotPlaced = true;
		
		while (bNotPlaced)
		{
		unsigned int 
			uiX = rand() % (m_kTerrain.Xsize()-1),
			uiY = rand() % (m_kTerrain.Ysize()-1);
			terrainNode *pkDestination = m_kTerrain.atIndex(uiX, uiY);
			if ( (pkDestination->m_pkMapNode->m_bEnabled) && (pkDestination->m_pkMapNode->m_uiID != 1) )
			{
				pkWalker->moveToInd(&m_kTerrain, uiX, uiY);
				bNotPlaced = false;
			}
		}
		m_kDrawSprites.add( pkWalker );

		// awoid water
		pkWalker->m_kAstar.setExludeNodeID(1, true);
	}

	m_kCamera.attach(m_pkScreen, m_kTerrain.surface());

	m_kFPS.setFont(m_pkFont);
	m_kFPS.setPos(10, 5);
	m_kFPS.setColors(255, 255, 255);
	m_kFollyPos.setFont(m_pkFont);
	m_kFollyPos.setPos(100, 5);
	m_kFollyPos.setColors(255, 255, 255);

	m_kCameraPos.setFont(m_pkFont);
	m_kCameraPos.setPos(200, 5);
	m_kCameraPos.setColors(255, 255, 255);
}

//------------------------------------------------------------------------------------------------------//

void folly::onIdle(unsigned int uiTime)
{	
	TWolfList::iterator itr;

	if (m_uiFrameTimeWait == 0)
	{
		m_uiFrameTimeWait = 1000 / 60;
	}

	if (uiTime-m_uiTime >= m_uiFrameTimeWait)
	{
		m_uiTime = uiTime;
		m_uiFPS++;
		////////////////////////////////
		m_kCheep.updateOnFrame(&m_kTerrain, m_uiFrameTimeWait);
		
		for (itr = m_kWolfList.begin(); itr != m_kWolfList.end(); itr++)
		{
			(*itr)->updateOnFrame(&m_kTerrain, m_uiFrameTimeWait);
			(*itr)->setHuntingNode(&m_kTerrain, m_kCheep.nodeLastVisited() );
		}

		m_kCamera.update(m_kCheep.midX(), m_kCheep.midY(), false);
		m_kDrawSprites.draw(&m_kCamera);

		//
		if (uiTime-m_ui1SecTime >= 1000)
		{
			/*
			if ( (m_uiFPS < 50) && (m_uiFrameTimeWait > 0))
				m_uiFrameTimeWait--;
			else if (m_uiFPS > 53)
				m_uiFrameTimeWait++;
			*/

			itoa(m_uiFPS, m_pcText, 10);
			m_kText = "FPS=";
			m_kText += m_pcText;	
			m_kText += "(";
			itoa(m_uiFrameTimeWait, m_pcText, 10);
			m_kText += m_pcText;
			m_kText += ")";
			m_ui1SecTime = uiTime;
			m_uiFPS = 0;
			m_kFPS.setText(m_kText.c_str());
		}
		m_kFPS.show(m_pkScreen);
		
		// Folly x,y 
		m_kText = "Folly=";
		itoa(m_kCheep.midX(), m_pcText, 10);
		m_kText += m_pcText;
		m_kText += ",";
		itoa(m_kCheep.midY(), m_pcText, 10);
		m_kText += m_pcText;
		m_kFollyPos.setText(m_kText.c_str());
		m_kFollyPos.show(m_pkScreen);
		//

		// Camera
		m_kText = "Camera=";
		itoa(m_kCamera.x() + m_kCamera.w() / 2, m_pcText, 10);
		m_kText += m_pcText;
		m_kText += ",";
		itoa(m_kCamera.y() + m_kCamera.h() / 2, m_pcText, 10);
		m_kText += m_pcText;
		//m_kText += ",";
		m_kCameraPos.setText(m_kText.c_str());
		m_kCameraPos.show(m_pkScreen);
		//

		m_kCamera.refresh();
	}

	// path finding...
	m_kCheep.navigate( &m_kTerrain );
	for (itr = m_kWolfList.begin(); itr != m_kWolfList.end(); itr++)
	{
		(*itr)->navigate( &m_kTerrain );
	}
}

//------------------------------------------------------------------------------------------------------//

void folly::onQuitRequest(bool &bAllowClose)
{
	bAllowClose = true;
}

//------------------------------------------------------------------------------------------------------//

void folly::onClose()
{
	TWolfList::iterator itr;
	for (itr = m_kWolfList.begin(); itr != m_kWolfList.end(); itr++)
	{
		Twalker *pkWalker = (*itr);
		//delete pkWalker;
	}
}

//------------------------------------------------------------------------------------------------------//

void folly::onMouseButtonUp(unsigned int uiButton, unsigned int uiX, unsigned int uiY)
{
	uiX += m_kCamera.x();
	uiY += m_kCamera.y();
	// left button == 1, right buttun == 3
	if (uiButton == 1)
	{
		TterrainNode *pkTerrainNode = m_kTerrain.atPosition(uiX, uiY);
		if (pkTerrainNode != NULL && pkTerrainNode->m_pkMapNode->m_fCost > 0.0f)
			m_kCheep.setDestination(&m_kTerrain, uiX, uiY);
	}

	/*
	// left button == 1, right buttun == 3
	if (uiButton == 1)
	{
		unsigned int 
			uiCorX = (m_kCamera.x() + uiX) / m_pkTerrain[0].m_kPos.h,
			uiCorY = (m_kCamera.y() + uiY) / m_pkTerrain[0].m_kPos.w;
		if (uiCorX < m_uiTerrainLength && uiCorY < m_uiTerrainLength)
		{
			unsigned int uiInd = uiCorY*m_uiTerrainLength+uiCorX;
			if (m_pkTerrain[uiInd].m_pkMapNode->m_dTravelCost >= 0.0f)
			{
				//m_kFolly.m_pkDestination = &m_pkTerrain[uiInd];
				terrainNode *pkDestination = &m_pkTerrain[uiInd];
				// do the stuff !!!
				m_kFolly.m_pkPath = m_kMap.find(m_kFolly.m_pkLastVisited->m_pkMapNode, pkDestination->m_pkMapNode);


			}
		}
	}*/
}

//------------------------------------------------------------------------------------------------------//
// Events end
//------------------------------------------------------------------------------------------------------//


//------------------------------------------------------------------------------------------------------//
