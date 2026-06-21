//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrBasicNode
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrBasicNode.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrBasicNode::StrBasicNode()
{
	m_pkParent = NULL;
	m_pkNext = NULL;
}

StrBasicNode::StrBasicNode(const char *pcNodeName)
{
	m_pkParent = NULL;
	m_pkNext = NULL;
	m_kName = pcNodeName;
}


StrBasicNode::~StrBasicNode()
{
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////

TStrBasicNode *StrBasicNode::Parent()
{
	return m_pkParent;
}

TStrBasicNode *StrBasicNode::Next()
{
	return m_pkNext;
}

void StrBasicNode::SetParent(TStrBasicNode *pkNode)
{
	m_pkParent = pkNode;
}
void StrBasicNode::SetNext(TStrBasicNode *pkNode)
{
	m_pkNext = pkNode;
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

const char *StrBasicNode::Name() const
{
	return m_kName.c_str();
}

void StrBasicNode::SetName(const char *pcNodeName)
{
	m_kName = pcNodeName;
}
