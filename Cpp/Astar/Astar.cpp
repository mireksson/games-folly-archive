#include "Astar.h"

#pragma warning(disable:4786)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

Astar::Astar()
{
	m_kPendingPaths.pointerReferanceCompare( true );
	m_bExludedNodeID = false;
	m_uiExludedNodeID = 0;
	m_pkPath = NULL;

	m_bHasNewPath = false;

	m_bThreadAlive = true;
	m_bThreadIsDone = true;
	m_bThreadCancel = false;
	m_bThreadNewTask = false;

	_beginthread( threadCallMethod, 0, (void *)this );
}

Astar::~Astar()
{
	m_bThreadCancel = true;
	while ( !m_bThreadIsDone )
		Sleep( 1 );
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////

void __cdecl Astar::threadCallMethod( void *pClass )
{
	Astar *pkThis = (Astar *) pClass;
	pkThis->thread_main();
}

void Astar::thread_main()
{
	while ( m_bThreadAlive )
	{
		if ( m_bThreadIsDone && m_bThreadNewTask )
		{
			m_bThreadNewTask = false;

			m_bHasNewPath = false;
			m_bThreadIsDone = false;
			thread_astar();
			m_bThreadIsDone = true;
			m_bHasNewPath = true;
		}	
		else
			Sleep( 1 );
	}
}

void Astar::thread_astar()
{
	AstarPath
		*pkCurPath = new AstarPath,
		kCompPath,
		*pkNewPath = NULL,
		*pkExistingPath = NULL;

	unsigned int 
		uiPops = 0,
		uiPushes = 0,
		uiPopErrors = 0,
		uiPushErrors = 0;

	m_pkPath = NULL;

	if ( (m_pkGraph == NULL) || (m_pkStartNode == NULL) || (m_pkDestNode == NULL))
	{
		m_pkPath = pkCurPath;
		return;
	}

	swap( m_pkStartNode, m_pkDestNode );

	// clear previous paths
	m_kPendingPaths.clear();
	m_kVisitedPaths.clear();

	// update it's values
	pkCurPath->setNode( m_pkStartNode );
	pkCurPath->setHeuristic( m_pkGraph->distance(m_pkStartNode, m_pkDestNode) );

	m_kPendingPaths.push( pkCurPath );
	//uiPushes++;

	if ( m_bExludedNodeID )
	{
		if (m_pkStartNode->m_uiID == m_uiExludedNodeID)
			m_kPendingPaths.clear();
	}

	while (!m_kPendingPaths.empty())
	{
		// check if we should cancel
		if ( m_bThreadCancel )
			return;

		// get "best" path
		pkCurPath = m_kPendingPaths.top();
		// remove it
		m_kPendingPaths.pop(); 
		// uiPops++;

		//if (!m_kPendingPaths.isHeap())
			//uiPopErrors ++;

		// check if we have reached destination
		if ( pkCurPath->toNode()->m_uiI == m_pkDestNode->m_uiI )
		{
			m_pkPath = pkCurPath;
			return;
		}

		//if (uiPops >= 2000)
			//return NULL;

		// Cycle through valid neighboors
		TAstarGraphNodeNeighboors::iterator itrNeighboor;
		for (itrNeighboor = pkCurPath->toNode()->m_kNeighboors.begin(); 
			 itrNeighboor != pkCurPath->toNode()->m_kNeighboors.end();
			 itrNeighboor++)
		{
			AstarGraphNode *pkNeighboorNode = *itrNeighboor;

			if ( m_bExludedNodeID )
			{
				if (pkNeighboorNode->m_uiID == m_uiExludedNodeID)
					pkNeighboorNode = NULL;
			}

			if (pkNeighboorNode != NULL)
			{
				// set value to a compare path
				kCompPath.setNode( pkNeighboorNode );
				kCompPath.setNext( pkCurPath );
				kCompPath.setCost( pkCurPath->cost() + 
				  pkNeighboorNode->m_fCost * m_pkGraph->distance(pkCurPath->toNode(), pkNeighboorNode) );
				kCompPath.setHeuristic( m_pkGraph->distance(pkNeighboorNode, m_pkDestNode) );

				pkNewPath = &kCompPath;

				int uiI = m_kPendingPaths.index( pkNewPath );
				if ( uiI != -1 )
					pkExistingPath = m_kPendingPaths[ uiI ];
				else
					pkExistingPath = NULL;

				set < unsigned int >::iterator itrVisited = m_kVisitedPaths.find( pkNewPath->toNode()->m_uiI );
				
				bool bNodeAlreadyVisited = (itrVisited != m_kVisitedPaths.end());
				if (bNodeAlreadyVisited)
				{
					if ( (pkExistingPath != NULL) && (pkExistingPath->cost() > pkNewPath->cost()) )
					{
						bNodeAlreadyVisited = false;
						m_kVisitedPaths.erase( itrVisited );
					}
				}
				if (!bNodeAlreadyVisited)
				{
					if ( pkExistingPath != NULL )
					{
						if ( pkExistingPath->cost() > pkNewPath->cost() )
						{
							pkExistingPath->setCost( pkNewPath->cost() );
							pkExistingPath->setNext( pkCurPath );
							m_kPendingPaths.pushUpdate( uiI );
						}
					}
					else
					{
						pkNewPath = new AstarPath(pkNeighboorNode, pkCurPath, kCompPath.cost(), kCompPath.heuristic() );
						m_kPendingPaths.push( pkNewPath );
						//uiPushes++;
					}
				}
			}
		}
		m_kVisitedPaths.insert( pkCurPath->toNode()->m_uiI );
	}
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void Astar::setExludeNodeID(unsigned int uiID, bool bFlag)
{
	m_uiExludedNodeID = uiID;
	m_bExludedNodeID = bFlag;
}

void Astar::cancelAndWait()
{
	m_bThreadCancel = true;
	while ( !m_bThreadIsDone )
		Sleep( 1 );
	m_bThreadCancel = false;
}


void Astar::find(AstarGraph *pkGraph, AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode)
{
	cancelAndWait();

	m_pkGraph = pkGraph;
	m_pkStartNode = pkStartNode;
	m_pkDestNode = pkDestNode;

	m_bThreadNewTask = true;
}

void Astar::findAndWait(AstarGraph *pkGraph, AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode)
{
	find( pkGraph, pkStartNode, pkDestNode );

	while ( !m_bThreadIsDone )
		Sleep( 1 );
}

AstarPath *Astar::path()
{
	m_bHasNewPath = false;
	return m_pkPath;
}
