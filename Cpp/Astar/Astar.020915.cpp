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
}

Astar::~Astar()
{

}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void Astar::setExludeNodeID(unsigned int uiID, bool bFlag)
{
	m_uiExludedNodeID = uiID;
	m_bExludedNodeID = bFlag;
}


AstarPath *Astar::find(AstarGraph *pkGraph, AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode)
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

	if ( (pkGraph == NULL) || (pkStartNode == NULL) || (pkDestNode == NULL))
		return NULL;
	swap( pkStartNode, pkDestNode );

	// clear previous paths
	m_kPendingPaths.clear();
	m_kVisitedPaths.clear();

	// update it's values
	pkCurPath->setNode( pkStartNode );
	pkCurPath->setHeuristic( pkGraph->distance(pkStartNode, pkDestNode) );

	m_kPendingPaths.push( pkCurPath );
	uiPushes++;

	if ( m_bExludedNodeID )
	{
		if (pkStartNode->m_uiID == m_uiExludedNodeID)
			m_kPendingPaths.clear();
	}

	while (!m_kPendingPaths.empty())
	{
		// get "best" path
		pkCurPath = m_kPendingPaths.top();
		// remove it
		m_kPendingPaths.pop(); 
		// uiPops++;

		//if (!m_kPendingPaths.isHeap())
			//uiPopErrors ++;

		// check if we have reached destination
		if ( pkCurPath->toNode()->m_uiI == pkDestNode->m_uiI )
			return pkCurPath;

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
				  pkNeighboorNode->m_fCost * pkGraph->distance(pkCurPath->toNode(), pkNeighboorNode) );
				kCompPath.setHeuristic( pkGraph->distance(pkNeighboorNode, pkDestNode) );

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
	return NULL;
}
