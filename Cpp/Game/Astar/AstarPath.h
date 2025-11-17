#ifndef ASTAR_PATH_H
#define ASTAR_PATH_H

#pragma warning(disable:4786)

#include "AstarGraph.h"

class AstarPath
{
	private:
	float
		m_fCost,		//g - goal
		m_fHeuristic;	//h - heuristic
						//f = g + h - fitness
	AstarGraphNode
		*m_pkToNode;
	AstarPath
		*m_pkNext;

	public:
		AstarPath(AstarGraphNode *toNode = NULL, AstarPath *next = NULL, float fCost = 0.0f, float fHeuristic = 0.0f);
		~AstarPath();

		float cost();
		float heuristic();
		float fitness();
		AstarPath *next();
		AstarGraphNode *toNode();

		void setCost(float fCost);
		void setHeuristic(float fHeuristic);
		void setNext(AstarPath * pkPath);
		void setNode(AstarGraphNode *pkNode);

		// less fitness is MORE extreme/important in the priority-queue
		bool operator < (AstarPath &kPath);  
		bool operator > (AstarPath &kPath);  
		bool operator <= (AstarPath &kPath);  
		bool operator >= (AstarPath &kPath);  
			
		// compare by node index
		bool operator == (AstarPath &kPath);
};


#endif
