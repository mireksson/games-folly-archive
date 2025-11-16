#include "AstarPath.h"

#pragma warning(disable:4786)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

AstarPath::AstarPath(AstarGraphNode *toNode, AstarPath *next, float fCost, float fHeuristic)
{
	m_pkToNode = toNode;
	m_pkNext = next;
	m_fCost = fCost;
	m_fHeuristic = fHeuristic;
}

AstarPath::~AstarPath()
{

}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

float AstarPath::cost()
{
	return m_fCost;
}

float AstarPath::heuristic()
{
	return m_fHeuristic;
}

float AstarPath::fitness()
{
	return (m_fCost + m_fHeuristic);
}

AstarPath *AstarPath::next()
{
	return m_pkNext;
}


AstarGraphNode *AstarPath::toNode()
{
	return m_pkToNode;
}


void AstarPath::setCost(float fCost)
{
	m_fCost = fCost;
}

void AstarPath::setHeuristic(float fHeuristic)
{
	m_fHeuristic = fHeuristic;
}

void AstarPath::setNext(AstarPath * pkPath)
{
	m_pkNext = pkPath;
}

void AstarPath::setNode(AstarGraphNode *pkNode)
{
	m_pkToNode = pkNode;
}


//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////

// less fitness is MORE extreme/important in the priority-queue
bool AstarPath::operator < (AstarPath &kPath)
{
	float 
		f1 = this->fitness(),
		f2 = kPath.fitness();
//	if ( (f1 > f2) != (this->fitness() > kPath.fitness()) )
		//int debug = 1;
	return f1 > f2;
	//return this->fitness() > kPath.fitness();
}

bool AstarPath::operator > (AstarPath &kPath)
{
	float 
		f1 = this->fitness(),
		f2 = kPath.fitness();
//	if ( (f1 < f2) != (this->fitness() < kPath.fitness()) )
//		int debug = 1;
	return f1 < f2;
	//return this->fitness() < kPath.fitness();
}

bool AstarPath::operator <= (AstarPath &kPath)
{
	float 
		f1 = this->fitness(),
		f2 = kPath.fitness();
//	if ( (f1 >= f2) != (this->fitness() >= kPath.fitness()) )
//		int debug = 1;
	return f1 >= f2;
	//return this->fitness() >= kPath.fitness();
}

bool AstarPath::operator >= (AstarPath &kPath)
{
	float 
		f1 = this->fitness(),
		f2 = kPath.fitness();
//	if ( (f1 <= f2) != (this->fitness() <= kPath.fitness()) )
//		int debug = 1;
	return f1 <= f2;
	//return this->fitness() <= kPath.fitness();
}
 
// compare by node index
bool AstarPath::operator == (AstarPath &kPath)
{
	return this->toNode()->m_uiI == kPath.toNode()->m_uiI;
}




