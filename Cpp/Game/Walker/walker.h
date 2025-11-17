#ifndef WALKER_H
#define WALKER_H

#include "..\SDL\Classes\SdlSprite.h"
#include "..\Terrain\terrain.h"
#include "..\Astar\Astar.h"

struct TCheckPoint
{
	unsigned int
		m_uiX,
		m_uiY;
};

typedef list<TCheckPoint> TwalkerCheckPoints;

typedef class walker Twalker;

class walker : public SdlSprite
{
private:
	unsigned int
		m_uiLastTime;

	float
		m_fX,
		m_fY,
		m_fTotalVel,
		m_fXVel,
		m_fYVel,
		m_fXvector,
		m_fYvector,
		m_fLastDistance;

	AstarPath
		*m_pkPath;

	TterrainNode
		*m_pkLastVisited,
		*m_pkCurrentDestination,
		*m_pkWaitingDestination,
		*m_pkHuntNode;

	TwalkerCheckPoints
		m_kCheckPoints;
	//TwalkerCheckPoints::iterator
		//m_itrCheckPoint;

	bool
		m_bCheckPointsEnbled,
		m_bHuntingEnabled;

protected:

public:
	walker();
	virtual ~walker();

	float fX() { return m_fX; }
	float fY() { return m_fY; }
	float speed() { return m_fTotalVel; }

	TterrainNode
		*nodeLastVisited() { return m_pkLastVisited; }

	float distance(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2);

	void setSpeed(float fSpeed);
	void setDirection(int iXvector, int iYvector);

	void moveToInd(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY);
	void moveToPos(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY);
	
	void updateOnFrame(Tterrain *pkTerrain, unsigned int uiFrameTime);

	void navigate( Tterrain *pkTerrain );

	void setHuntingNode(Tterrain *pkTerrain, TterrainNode *pkNode);

	void setDestination(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY);

	TwalkerCheckPoints *checkPoints() { return &m_kCheckPoints; }
	void checkPointsEnabled(bool bFlag) { m_bCheckPointsEnbled = bFlag; }

	Astar
		m_kAstar;


};

#endif 
