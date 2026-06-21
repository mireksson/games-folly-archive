#ifndef ASTAR_H
#define ASTAR_H

#pragma warning(disable:4786)

#include <iostream>
#include "priorityQueue.h"
#include <vector>
#include <set>
#include "math.h"

#include "AstarGraph.h"
#include "AstarPath.h"

#include <windows.h>
#include <process.h>

using namespace std;

class Astar
{
private:
	static void __cdecl threadCallMethod( void *pClass );

	priorityQueue
		< vector<AstarPath*> > m_kPendingPaths;

	set
		<unsigned int> m_kVisitedPaths;

	bool
		m_bExludedNodeID;

	unsigned int
		m_uiExludedNodeID;

	// thread data
	bool
		m_bThreadAlive,
		m_bThreadIsDone,
		m_bThreadCancel,
		m_bThreadNewTask;

	AstarGraph 
		*m_pkGraph; 
	AstarGraphNode 
		*m_pkStartNode,
		*m_pkDestNode;

	//
	
	bool
		m_bHasNewPath;

	AstarPath
		*m_pkPath;

protected:
	void thread_main();
	void thread_astar();
	
public:
	Astar();
	~Astar();

	void setExludeNodeID(unsigned int uiID, bool bFlag);
	
	// "begin" thread
	void find(AstarGraph *pkGraph, AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode);
	// "begin" thread AND wait
	void findAndWait(AstarGraph *pkGraph, AstarGraphNode *pkStartNode, AstarGraphNode *pkDestNode);

	bool hasNewPath()		{ return m_bHasNewPath; }
	void cancel()			{ m_bThreadCancel = true; }
	void cancelAndWait();

	AstarPath *path();
};

#endif
