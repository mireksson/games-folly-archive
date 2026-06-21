//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrRootNode
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrRootNode.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrRootNode::StrRootNode()
{
	m_pkOpened = this;
	m_pkLast = this;
	m_bNameOverload = true;
	m_uiItems = 0;
}

 
StrRootNode::~StrRootNode()
{
	Clear();
	if (m_uiItems != 0)
		m_uiItems = 0;
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////

TStrNode *StrRootNode::Find(const char *pcNodeName)
{
	TStrNode *pkResult = NULL;
	TStrNode *pkNode = this;
	m_pkFindResultParent = pkNode;
	while ( (pkResult == NULL) && (pkNode != NULL))
	{
		if ( strcmp(pkNode->Name(), pcNodeName) == 0 )
			pkResult = pkNode;
		else
		{
			m_pkFindResultParent = pkNode;
			pkNode = pkNode->Next();
		}
	}  
	return pkResult;
}

TStrNode *StrRootNode::Add(const char *pcNodeName, const char *pcNodeValue, bool bCreate)
{
	TStrNode *pkNode = NULL;
	if ( m_bNameOverload )
		pkNode = Find( pcNodeName );
	if (pkNode == NULL)
	{
		pkNode = new TStrNode( pcNodeName, pcNodeValue );
		if (pkNode != NULL)
		{
			m_uiItems++;
			pkNode->SetParent(this);
			this->m_pkLast->SetNext( pkNode );
			this->m_pkLast = this->m_pkLast->Next();
			pkNode = this->m_pkLast;
		}
	}
	else
	{
		pkNode->SetValue(pcNodeValue);
	}
	return pkNode;
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

const char *StrRootNode::Key()
{
	return m_pkOpened->Key();
}

void StrRootNode::NameOverload(bool bNameOverload)
{
	m_bNameOverload = bNameOverload;
}

const char *StrRootNode::Read(const char *pcNodeName)
{
	TStrNode *pkNode = Find(pcNodeName);
	if (pkNode != NULL)
	{
		m_pkOpened = pkNode;
		return pkNode->Value();	
	}
	else

		return m_kEmpty.c_str();
}

void StrRootNode::Write(const char *pcNodeName, const char *pcNodeValue)
{
	Add(pcNodeName, pcNodeValue, true);
}

void StrRootNode::Delete(const char *pcNodeName)
{
	TStrNode *pkNode = Find(pcNodeName);
	if (pkNode != NULL)
	{
		m_pkFindResultParent->SetNext( pkNode->Next() );
		delete pkNode;
		m_uiItems--;
	}
}
	
bool StrRootNode::Exists(const char *pcNodeName)
{
	return ( Find(pcNodeName) != NULL );
}

bool StrRootNode::IsEmpty()
{
	return (m_pkLast == this);
}

void StrRootNode::Clear()
{ 
	TStrNode *pkNode = this;
	TStrNode *pkDelete = NULL;
	while (pkNode->Next() != NULL)
	{
		pkDelete = pkNode->Next();
		pkNode->SetNext( pkDelete->Next() );
		delete pkDelete;
		m_uiItems--;
	}
	m_pkLast = this;
}

//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////

ostream & operator << (ostream &kOstream, TStrRootNode &kStrRootNode)
{
	TStrNode *pkNode = kStrRootNode.Next();
	while (pkNode != NULL)
	{
		kOstream << *pkNode;
		pkNode = pkNode->Next();
	}
	return kOstream;
}

TStrNode *StrRootNode::operator + (const string &kString)
{
	int iPos = kString.find(STR_NODE_KEY_VALUE_SEPERATOR);
	if (iPos != -1)
	{
		string kName = kString.substr(0, iPos);
		string kValue = kString.substr(iPos+1, kString.size());
		if (kName.size() != 0)
			return Add(kName.c_str(), kValue.c_str(), true);
		else
			return NULL;
	}
	else 
		return NULL;
}