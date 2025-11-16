//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrNode
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrNode.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrNode::StrNode()
{
	m_pkParent = NULL;
	m_pkNext = NULL;
	m_bReadOnly = false;
}

StrNode::StrNode(const char *pcName, const char *pcValue) : StrBasicNode(pcName)
{
	m_pkParent = NULL;
	m_pkNext = NULL;
	m_kValue = pcValue;
	m_bReadOnly = false;
}

StrNode::~StrNode()
{

}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

const char *StrNode::Name() const
{
	return TStrBasicNode::Name();
}

void StrNode::SetName(const char *pcValue)
{
	if (!m_bReadOnly)
		TStrBasicNode::SetName(pcValue);
}

const char *StrNode::Value() const
{
	return m_kValue.c_str();

}

void StrNode::SetValue(const char *pcValue)
{
	if (!m_bReadOnly)
		m_kValue = pcValue;
}

const char *StrNode::Key()
{
	m_kKey = TStrBasicNode::Name();
	m_kKey = m_kKey + STR_NODE_KEY_VALUE_SEPERATOR;
	m_kKey = m_kKey + m_kValue.c_str();
	return m_kKey.c_str();
}


TStrNode *StrNode::Parent()
{
	return m_pkParent;
}

TStrNode *StrNode::Next()
{
	return m_pkNext;
}

void StrNode::SetParent(TStrNode *pkNode)
{
	TStrBasicNode::SetParent(pkNode);
	m_pkParent = pkNode;
}

void StrNode::SetNext(TStrNode *pkNode)
{
	TStrBasicNode::SetNext(pkNode);
	m_pkNext = pkNode;
}

bool StrNode::ReadOnly()
{
	return m_bReadOnly;
}

void StrNode::SetReadOnly(bool bReadOnly)
{
	m_bReadOnly = bReadOnly;
}

//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////

ostream & operator << (ostream &kOstream, const TStrNode &kStrNode)
{
	kOstream << kStrNode.Name() << STR_NODE_KEY_VALUE_SEPERATOR << kStrNode.Value() << endl;
	return kOstream;
}
