#include "walker.h"
#include "math.h"
#include "time.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

walker::walker()
{
	m_fX = 0.0f;
	m_fY = 0.0f;
	m_fTotalVel = 0.0f;
	m_fXVel = 0.0f;
	m_fYVel = 0.0f;
	m_fXvector = 0.0f;
	m_fYvector = 0.0f;
	m_uiLastTime = 0;
	m_pkLastVisited = NULL;
	m_pkCurrentDestination = NULL;
	m_pkWaitingDestination = NULL;
	m_bCheckPointsEnbled = false;
	m_bHuntingEnabled = false;
	//m_itrCheckPoint = NULL;

	m_pkPath = NULL;
}

walker::~walker()
{

}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////
	
void walker::setDirection(int iXvector, int iYvector)
{
	/*
	m_fXvector = iXvector;
	m_fYvector = iYvector;

	if (iXvector != 0)
		if (iXvector > 0)
			m_fXvector = iXvector / iXvector;
		else
			m_fXvector = iXvector / -iXvector;

	if (iYvector != 0)
		if (iYvector > 0)
			m_fYvector = iYvector / iYvector;
		else
			m_fYvector = iYvector / -iYvector;

	if (iXvector * iYvector != 0)
	{
		m_fXVel = m_fTotalVel * cos( 0.785398f );
		m_fYVel = m_fXVel;
	}
	else
	{
		m_fXVel = abs(m_fXvector) * m_fTotalVel;
		m_fYVel = abs(m_fYvector) * m_fTotalVel;
	}
	*/
}

void walker::setSpeed(float fSpeed)
{
	m_fTotalVel = fSpeed;
	//setDirection(m_fXvector, m_fYvector);
}

float walker::distance(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2)
{
	return sqrt( float((x2-x1)*(x2-x1)) + float((y2-y1)*(y2-y1)) );
}

void walker::moveToPos(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY)
{
	TterrainNode *pkTerrainNode = pkTerrain->atPosition(uiX, uiY);
	if (pkTerrainNode != NULL)
	{
		m_pkLastVisited = pkTerrainNode;
		m_fX = pkTerrainNode->m_kTerrainPos.x + this->width() / 2;
		m_fY = pkTerrainNode->m_kTerrainPos.y + this->height() / 2;
	}
}

void walker::moveToInd(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY)
{
	TterrainNode *pkTerrainNode = pkTerrain->operator [](pkTerrain->index(uiX,uiY));
	if (pkTerrainNode != NULL)
	{
		m_pkLastVisited = pkTerrainNode;
		m_fX = pkTerrainNode->m_kTerrainPos.x + this->width() / 2;
		m_fY = pkTerrainNode->m_kTerrainPos.y + this->height() / 2;
	}
}

void walker::updateOnFrame(Tterrain *pkTerrain, unsigned int uiFrameTime)
{
	terrainNode *pkTerrainNode = pkTerrain->atPosition(m_fX, m_fY);
	//m_pkLastVisited = pkTerrainNode;
	
	if (m_pkPath != NULL)
	{
		m_pkCurrentDestination = pkTerrain->operator[]( m_pkPath->toNode()->m_uiI );
		bool bDestinationRiched = ( this->midX() == m_pkCurrentDestination->m_uiMidX && this->midY() == m_pkCurrentDestination->m_uiMidY );
		if ( bDestinationRiched )
		{
			m_pkPath = m_pkPath->next();
			m_pkLastVisited = m_pkCurrentDestination;
		}
		else
		{
			int uiXvector = m_pkCurrentDestination->m_uiMidX - midX(),
				uiYvector = m_pkCurrentDestination->m_uiMidY - midY();

			float tilePixelSize = 48.0f;
			float desiredPixelMovePerFrame = (m_fTotalVel * tilePixelSize) * (float(uiFrameTime) / 1000.0f);

			// current move vector, formula: sqrt(x^2 + y^2)
			float currentDirectionLength = sqrt(uiXvector * uiXvector + uiYvector * uiYvector);

			// normalize vector and scale to desired move per frame
			m_fXvector = desiredPixelMovePerFrame * (uiXvector / currentDirectionLength);
			m_fYvector = desiredPixelMovePerFrame * (uiYvector / currentDirectionLength);
			
			m_fX += m_fXvector;
			m_fY += m_fYvector;
		}
	}

	setMidPos(m_fX, m_fY);
}

void walker::navigate( Tterrain *pkTerrain )
{

	if ( m_kAstar.hasNewPath() )
		m_pkPath = m_kAstar.path();

	if (m_pkWaitingDestination != NULL)
	{
		if (m_pkCurrentDestination != NULL)
			m_kAstar.find(pkTerrain, m_pkCurrentDestination->m_pkMapNode, m_pkWaitingDestination->m_pkMapNode);
		else
			m_kAstar.find(pkTerrain, m_pkLastVisited->m_pkMapNode, m_pkWaitingDestination->m_pkMapNode);
		m_pkWaitingDestination = NULL;
	}

	if (m_pkPath == NULL)
	{
		if (m_bCheckPointsEnbled)
		{
			unsigned int 
				uiX = rand() % (pkTerrain->Xsize()-1),
				uiY = rand() % (pkTerrain->Xsize()-1);
			setDestination(pkTerrain, pkTerrain->nodeSize()*uiX, pkTerrain->nodeSize()*uiY);
		}
	}
}

void walker::setHuntingNode(Tterrain *pkTerrain, TterrainNode *pkNode)
{
	if ( m_pkHuntNode != pkNode )
	{
		//terrainNode 
			//*pkNodeSelf = pkTerrain->atPosition(midX(), midY()),
			//*pkNodeTarget = pkTerrain->atPosition(uiX, uiY);
		
		float fDistance = pkTerrain->distance( m_pkLastVisited->m_pkMapNode ,pkNode->m_pkMapNode);
		m_bHuntingEnabled = (
			(fDistance <= 10) && 
			(pkNode->m_pkMapNode->m_uiID != 1) && 
			(pkNode->m_pkMapNode->m_bEnabled) );
		
		if (m_bHuntingEnabled)
		{
			m_pkHuntNode = pkNode;
			m_bCheckPointsEnbled = false;
			m_pkWaitingDestination = m_pkHuntNode;
		}
		else
		{
			m_pkHuntNode = NULL;
			m_bCheckPointsEnbled = true;
		}
	}
}


void walker::setDestination(Tterrain *pkTerrain, unsigned int uiX, unsigned int uiY)
{
	terrainNode *pkDestination = pkTerrain->atPosition(uiX, uiY);
	if ( (pkDestination != NULL) && (pkDestination->m_pkMapNode->m_bEnabled) )
	{
		m_pkWaitingDestination = pkDestination;
	}
}