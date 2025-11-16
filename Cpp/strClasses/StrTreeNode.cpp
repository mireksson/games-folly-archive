//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrTreeNode
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrTreeNode.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

TreeNode::TreeNode()
{
	m_pkParent = this;
	m_pkSub = NULL;
	m_pkNext = NULL;
	m_pkLast = this;
	m_bRootTree = true;
	m_uiItems = 0;
}

TreeNode::TreeNode(const char *pcTreeName) : StrBasicNode(pcTreeName)
{
	m_pkParent = NULL;
	m_pkSub = NULL;
	m_pkNext = NULL;
	m_pkLast = NULL;
	m_bRootTree = false;
	m_uiItems = 0;
}

TreeNode::~TreeNode()
{
	Clear();
	if ( (m_bRootTree) && (m_uiItems != 0) )
		m_uiItems = 0;
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

TTreeNode *TreeNode::Parent()
{
	return m_pkParent;
}

TTreeNode *TreeNode::Next()
{
	return m_pkNext;
}

TTreeNode *TreeNode::Last()
{
	return m_pkLast;
}

void TreeNode::SetParent(TTreeNode *pkNode)
{
	TStrBasicNode::SetParent(pkNode);
	m_pkParent = pkNode;
}

void TreeNode::SetNext(TTreeNode *pkNode)
{
	TStrBasicNode::SetNext(pkNode);
	m_pkNext = pkNode;
}

void TreeNode::SetLast(TTreeNode *pkNode)
{
	m_pkLast = pkNode;
}

const char *TreeNode::Name() const
{
	return TStrBasicNode::Name();
}

void TreeNode::SetName(const char *pcTreeName)
{
	TStrBasicNode::SetName(pcTreeName);
}

const char *TreeNode::LongName()
{
	m_kLongName.erase();
	TTreeNode *pkNode = this;
	while ((pkNode->Parent() != NULL) && (pkNode->Parent() != pkNode))
	{
		if (pkNode->m_bRootTree)
			m_kLongName = TREE_NODE_LONGNAME_SEPERATOR + m_kLongName;
		else
			m_kLongName = pkNode->Name() + m_kLongName;
		pkNode = pkNode->Parent();
	}
	return m_kLongName.c_str();
}

TTreeNode *TreeNode::SubTree(bool bCreate)
{
	if (!m_bRootTree)
	{
		if ((m_pkSub == NULL) && (bCreate))
			m_pkSub = new TTreeNode;
		if (m_pkSub != NULL)
			m_pkSub->SetParent(this);
		return m_pkSub;
	}
	else
		return NULL;
}

bool TreeNode::IsRoot() const
{
	return m_bRootTree;
}

TTreeNode *TreeNode::FindPrevious(const char *pcTreeName)
{
	TTreeNode *pkResult = NULL;
	TTreeNode *pkPrevious = this;
	TTreeNode *pkNode = this;
	if (m_bRootTree)
	{
		while ( (pkResult == NULL) && (pkNode != NULL))
		{
			if ( strcmp(pkNode->Name(), pcTreeName) == 0 )
				pkResult = pkPrevious;
			else
			{
				pkPrevious = pkNode;
				pkNode = pkNode->Next();
			}
		}  
	}
	else if (m_pkSub != NULL)
		pkResult = m_pkSub->FindPrevious(pcTreeName);
	return pkResult;
}

TTreeNode *TreeNode::Add(const char *pcTreeName, bool bCreate)
{
	TTreeNode *pkNode = FindPrevious(pcTreeName);
	if ( (pkNode == NULL) && (bCreate))
	{
		if (m_bRootTree)
		{
			pkNode = new TTreeNode( pcTreeName );
			if (pkNode != NULL)
			{
				m_uiItems++;
				pkNode->SetParent(this);
				this->m_pkLast->SetNext( pkNode );
				this->m_pkLast = this->m_pkLast->Next();
			}
		}
		else 
		{
			pkNode = SubTree(bCreate);
			if (pkNode != NULL)
				pkNode = pkNode->Add(pcTreeName, bCreate);
		}
	}
	else if (pkNode != NULL)
		pkNode = pkNode->Next();
	return pkNode;
}

void TreeNode::Delete(const char *pcTreeName)
{
	if (m_bRootTree)
	{
		TTreeNode *pkNode = FindPrevious(pcTreeName);
		if (pkNode != NULL)
		{
			TTreeNode *pkDelete = pkNode->Next();
			pkNode->SetNext( pkDelete->Next() );
			if (pkDelete->Next() == NULL)
				pkNode->SetLast(pkNode);
			delete pkDelete;
			m_uiItems--;
		}
	}
	else
	{
		TTreeNode *pkNode = SubTree(false);
		if (pkNode != NULL)
			pkNode->Delete(pcTreeName);
	}
}

bool TreeNode::Exists(const char *pcTreeName)
{
	return (FindPrevious(pcTreeName) != NULL);
}

void TreeNode::Clear()
{
	if (m_bRootTree)
	{
		TTreeNode *pkNode = this;
		TTreeNode *pkDelete = NULL;
		while (pkNode->Next() != NULL)
		{
			pkDelete = pkNode->Next();
			pkNode->SetNext( pkDelete->Next() );
			delete pkDelete;
			m_uiItems--;
		}
		m_pkLast = this;
	}
	else if (m_pkSub != NULL)
	{
		delete m_pkSub;
		m_pkSub = NULL;
	}
}

//



//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

ostream & operator << (ostream &kOstream, TTreeNode &kTreeNode)
{
	if ( !kTreeNode.IsRoot() )
	{
		kOstream << TREE_NODE_BEGIN_LONGNAME_CHAR << kTreeNode.LongName() 
			     << TREE_NODE_END_LONGNAME_CHAR << endl;
		kOstream << kTreeNode.KeyList;
	}
	else
	{
		TTreeNode *pkNode = kTreeNode.Next();
		while (pkNode != NULL)
		{
			kOstream << *pkNode << endl;
			TTreeNode *pkSubNode = pkNode->SubTree(false);
			if ( pkSubNode != NULL)
				kOstream << *pkSubNode;
			pkNode = pkNode->Next();
		}
	}
	return kOstream;
}