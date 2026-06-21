#include "AstarGraph.h"

#pragma warning(disable:4786)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

AstarGraph::AstarGraph()
{
	m_kMap = NULL;
}

AstarGraph::~AstarGraph()
{
	delete [] m_kMap;
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////

unsigned int AstarGraph::index(unsigned int uiX, unsigned int uiY)
{
	return m_uiYsize*uiY+uiX;
}


// neighboorhood layout
//	0	1	2
//	7	X	3
//	6	5	4
int AstarGraph::getNeighboorIndex(AstarGraphNode *pkNode, unsigned int uiNeighboor)
{
	unsigned int 
		uiX = pkNode->m_uiX,
		uiY = pkNode->m_uiY;
	switch (uiNeighboor)
	{
	case 0:
		uiX--;
		uiY--;
		break;
	case 1:
		uiX;
		uiY--;
		break;
	case 2:
		uiX++;
		uiY--;
		break;
	case 3:
		uiX++;
		uiY;
		break;
	case 4:
		uiX++;
		uiY++;
		break;
	case 5:
		uiX;
		uiY++;
		break;
	case 6:
		uiX--;
		uiY++;
		break;
	case 7:
		uiX--;
		uiY;
		break;
	default:
		return -1;
		break;
	}
	return index(uiX, uiY);
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void AstarGraph::create(unsigned int uiXLen, unsigned int uiYLen)
{
	m_uiXsize = uiXLen;
	m_uiYsize = uiYLen;
	m_uiSize = m_uiXsize * m_uiYsize;
	m_kMap = new AstarGraphNode[m_uiSize];
	for (unsigned int uiY=0; uiY<m_uiYsize; uiY++)
	{
		for (unsigned int uiX=0; uiX<m_uiXsize; uiX++)
		{
			unsigned int uiIndex = index(uiX,uiY);
			m_kMap[uiIndex].m_uiX = uiX;
			m_kMap[uiIndex].m_uiY = uiY;
			m_kMap[uiIndex].m_uiI = uiIndex;
			m_kMap[uiIndex].m_uiID = 0;
			m_kMap[uiIndex].m_fCost = 0.0f;
			m_kMap[uiIndex].m_bEnabled = true;
		}
	}

}

AstarGraphNode *AstarGraph::get(unsigned int uiX, unsigned int uiY)
{
	unsigned int uiIndex = index(uiX,uiY);
	if (uiIndex < m_uiSize)
		return &m_kMap[uiIndex];
	else
		return NULL;
}

AstarGraphNode *AstarGraph::get(unsigned int uiIndex)
{
	if (uiIndex < m_uiSize)
		return &m_kMap[uiIndex];
	else
		return NULL;
}

// neighboorhood layout
//	0	1	2
//	7	X	3
//	6	5	4
void AstarGraph::linkNeighboors()
{
	for (unsigned int uiY=0; uiY<m_uiYsize; uiY++)
	{
		for (unsigned int uiX=0; uiX<m_uiXsize; uiX++)
		{
			unsigned int 
				uiIndex = index(uiX, uiY),
				uiNeighboorIndex = 0;
			AstarGraphNode
				*pkNeighboor;
			// delete all neighboors
			m_kMap[uiIndex].m_kNeighboors.clear();
			//m_kMap[uiIndex].m_kNeighboors.reserve(8);
			// 1 3 5 7
			// for straight cross neighboors
			for (unsigned int uiN = 1; uiN<8; uiN += 2)
			{
				// get index
				uiNeighboorIndex = getNeighboorIndex(&m_kMap[uiIndex], uiN);
				// if neighboor "exists"
				if (uiNeighboorIndex < m_uiSize)
				{
					pkNeighboor = &m_kMap[uiNeighboorIndex];
					// if neighboor is "crossable", add it to the list
					if (pkNeighboor->m_bEnabled)
						m_kMap[uiIndex].m_kNeighboors.push_back(pkNeighboor);
				}
			}
			
			// 2 4 6
			// for diagonal neighboors, exept neigboor 0, see neigboorhood layout
			for (unsigned int uiN = 2; uiN<8; uiN += 2)
			{
				uiNeighboorIndex = getNeighboorIndex(&m_kMap[uiIndex], uiN);
				if (uiNeighboorIndex < m_uiSize)
				{
					pkNeighboor = &m_kMap[uiNeighboorIndex];
					if (pkNeighboor->m_bEnabled)
					{
						// get "neighboors" to the neighboor we want to add
						// if they are not crossable, neigher is the neighboor
						//	  -  -  -  	
						//    -  X  #
						//	  -	 #  "not reachable"
						AstarGraphNode
							*pkPrevNeighboor = &m_kMap[getNeighboorIndex(&m_kMap[uiIndex], uiN-1)],
							*pkNextNeighboor = &m_kMap[getNeighboorIndex(&m_kMap[uiIndex], uiN+1)];
						
						if (!((pkPrevNeighboor->m_bEnabled == false) && (pkNextNeighboor->m_bEnabled == false)))
							m_kMap[uiIndex].m_kNeighboors.push_back(pkNeighboor);
					}
				}
			}
			// 0
			uiNeighboorIndex = getNeighboorIndex(&m_kMap[uiIndex], 0);
			if (uiNeighboorIndex < m_uiSize)
			{
				pkNeighboor = &m_kMap[uiNeighboorIndex];
				if (pkNeighboor->m_bEnabled)
				{
					AstarGraphNode
						*pkPrevNeighboor = &m_kMap[getNeighboorIndex(&m_kMap[uiIndex], 7)],
						*pkNextNeighboor = &m_kMap[getNeighboorIndex(&m_kMap[uiIndex], 1)];
					
					if (!((pkPrevNeighboor->m_bEnabled == false) && (pkNextNeighboor->m_bEnabled == false)))
						//m_kMap[uiIndex].m_kNeighboors.insert(&pkNeighboor);
						m_kMap[uiIndex].m_kNeighboors.push_back(pkNeighboor);
				}
			}
		}
	}
}

float AstarGraph::distance(AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode)
{
	int 
		uiXDif = abs((int)(pkDestNode->m_uiX - pkStartNode->m_uiX)),
		uiYDif = abs((int)(pkDestNode->m_uiY - pkStartNode->m_uiY));
	return sqrt((float)(uiXDif*uiXDif + uiYDif*uiYDif));
}


AstarGraphNode *AstarGraph::operator[] (unsigned int uiIndex)
{
	if (uiIndex < m_uiSize)
		return &m_kMap[uiIndex];
	else
		return NULL;
}