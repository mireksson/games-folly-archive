//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrTree
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrTree.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrTree::StrTree()
{
	m_pkOpened = this;
	SetName(".");
}

StrTree::~StrTree()
{
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////


TTreeNode *StrTree::OpenTree(const char *pcTreeName, bool bCreate)
{
	TTreeNode *pkResult = NULL;
	TTreeNode *pkOldOpened = m_pkOpened;
	const char *pcNewTree = NULL;
	char *pcTree = NULL;
	const char *pcSubTrees = strchr(pcTreeName, TREE_NODE_LONGNAME_SEPERATOR);
	bool bIsLongTree = (pcSubTrees != NULL);
	if (bIsLongTree)
	{
		unsigned int uiTreePos = pcSubTrees - pcTreeName + 1;
		pcSubTrees++;
		pcTree = new (char[uiTreePos]);
		strncpy(pcTree, pcTreeName, uiTreePos-1);
		pcTree[uiTreePos-1] = '\0';
		///////////////////////////////////////////////////////
		if (strlen(pcTree) == 0)
		{
			m_pkOpened = this;
			OpenTree(pcSubTrees, bCreate);
		}
		else 
		{
			m_pkOpened = m_pkOpened->Add(pcTree, bCreate);
			if (m_pkOpened != NULL)
				OpenTree(pcSubTrees, bCreate);
		}
		///////////////////////////////////////////////////////
		delete (pcTree);
	}
	else
	{
		if (strlen(pcTreeName) == 0)
			m_pkOpened = this;
		else
			m_pkOpened = m_pkOpened->Add(pcTreeName, bCreate);
	}
	pkResult = m_pkOpened;
	if (m_pkOpened == NULL)
		m_pkOpened = pkOldOpened;
	return pkResult;
}

//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

const char *StrTree::Name()
{
	if (m_pkOpened != NULL)
		return m_pkOpened->Name();
	else
		return NULL;
}

const char *StrTree::LongName()
{
	if (m_pkOpened != NULL)
		return m_pkOpened->LongName();
	else
		return NULL;
}

bool StrTree::Open(const char *pcTreeName, bool bCreate)
{
	return (OpenTree(pcTreeName, bCreate) != NULL);
}

void StrTree::Delete(const char *pcTreeName)
{
	if (m_pkOpened != NULL)
		m_pkOpened->Delete(pcTreeName);
}

bool StrTree::Exists(const char *pcTreeName)
{
	if (m_pkOpened != NULL)
		return m_pkOpened->Exists(pcTreeName);
	else
		return false;
}

bool StrTree::HasKeys()
{
	if (m_pkOpened != NULL)
		return (m_pkOpened->KeyList.IsEmpty() != NULL);
	else
		return NULL;
}

bool StrTree::HasSubTrees()
{
	if (m_pkOpened != NULL)
		return (m_pkOpened->SubTree(false) != NULL);
	else
		return NULL;
}

void StrTree::ClearSubTrees()
{
	if (m_pkOpened != NULL)
		m_pkOpened->Clear();
}

void StrTree::ClearKeys()
{
	if (m_pkOpened != NULL)
		m_pkOpened->KeyList.Clear();
}

void StrTree::Clear()
{
	ClearSubTrees();
	ClearKeys();
}

//

const char *StrTree::ReadKey(const char *pcKeyName)
{
	if (m_pkOpened != NULL)
		return m_pkOpened->KeyList.Read(pcKeyName);
	else
		return NULL;
}

const char *StrTree::Key()
{
  	if (m_pkOpened != NULL)
		return m_pkOpened->KeyList.Key();
	else
		return NULL;
}

void StrTree::WriteKey(const char *pcKeyName, const char *pcKeyValue)
{
	if (m_pkOpened != NULL)
		m_pkOpened->KeyList.Write(pcKeyName, pcKeyValue);
	//string t = pcKeyName;
	//t += "=";
	//t += pcKeyValue;
	//TStrList temp = m_pkOpened->KeyList;
	//m_pkOpened->KeyList + t;
}

bool StrTree::IsKey(const char *pcKeyName)
{
	if (m_pkOpened != NULL)
		return m_pkOpened->KeyList.Exists(pcKeyName);
	else
		return false;
}

void StrTree::DeleteKey(const char *pcKeyName)
{
	if (m_pkOpened != NULL)
		m_pkOpened->KeyList.Delete(pcKeyName);
}

void StrTree::LoadFromFile(const char *pcFileName)
{
	string kLine;
	TStrList kLines;
	kLines.LoadFromFile(pcFileName);
	kLines.Start();
	while (!kLines.End())
	{
		kLine = kLines.Read();
		if (kLine.size() != 0)
		{
			// section line ?
			if ( (kLine[0] == TREE_NODE_BEGIN_LONGNAME_CHAR) && (kLine[kLine.size()-1] == TREE_NODE_END_LONGNAME_CHAR) )
			{
				kLine = kLine.substr(1, kLine.size()-2);
				kLine = TREE_NODE_LONGNAME_SEPERATOR + kLine;
				Open(kLine.c_str(), true);
			}
			// comment line ?
			else if (kLine[0] != ';')
			{
				// operator + checks for valid format...
				if (m_pkOpened != NULL)
					m_pkOpened->KeyList + kLine;
			}
		}
	}
	Open("", false);
}

void StrTree::SaveToFile(const char *pcFileName)
{
	fstream kFstream;
	kFstream.open(pcFileName, ios::out );
	kFstream << *this;
	kFstream.close();
}

//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////

ostream & operator << (ostream &kOstream, TStrTree &kStrTree)
{
	TTreeNode *pkNode = &kStrTree;
	kOstream << pkNode->KeyList;
	if (!pkNode->KeyList.IsEmpty())
	  kOstream  << endl;
	kOstream << *pkNode;
	return kOstream;
}




