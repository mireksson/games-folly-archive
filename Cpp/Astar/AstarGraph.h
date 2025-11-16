#ifndef ASTAR_GRAPH_H
#define ASTAR_GRAPH_H

#pragma warning(disable:4786)

#include <list>
#include "math.h"

using namespace std;

typedef list <struct AstarGraphNode*> TAstarGraphNodeNeighboors;

struct AstarGraphNode
{
	unsigned int
		m_uiX,
		m_uiY,
		m_uiI,
		m_uiID;
	TAstarGraphNodeNeighboors
		m_kNeighboors;
	float
		m_fCost;
	bool
		m_bEnabled;

	bool operator == (AstarGraphNode &kNode) 
			{ return (this->m_uiI == kNode.m_uiI); }
};

class AstarGraph 
{
private:

protected:
	AstarGraphNode
		*m_kMap;
	unsigned int
		m_uiXsize,
		m_uiYsize,
		m_uiSize,
		m_uiFindOperations;
public:
	
	AstarGraph();
	virtual ~AstarGraph();

	void create(unsigned int uiXLen, unsigned int uiYLen);
	void linkNeighboors();

	unsigned int Xsize() { return m_uiXsize; }
	unsigned int Ysize() { return m_uiYsize; }
	unsigned int size()  { return m_uiSize; }

	unsigned int index(unsigned int uiX, unsigned int uiY);

	// neighboorhood layout, vector
	//	0	1	2
	//	7	X	3
	//	6	5	4
	int getNeighboorIndex(AstarGraphNode *pkNode, unsigned int uiNeighboor);

	AstarGraphNode *get(unsigned int uiX, unsigned int uiY);
	AstarGraphNode *get(unsigned int uiIndex);

	float distance(AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode);

	AstarGraphNode *operator[] (unsigned int uiIndex);

};

#endif
