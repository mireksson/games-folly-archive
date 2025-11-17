//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrIndex
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrIndex.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrIndex::StrIndex()
{
	m_pkList.m_pkParent = &m_pkList;
	m_pkList.m_pkNext = NULL;
	m_pkLast = &m_pkList;
	m_pkIndex = &m_pkList;
	m_iIndex = -1;
	m_iCount = 0;
	m_bEmpty = (m_iIndex == -1);
}


StrIndex::StrIndex(const char *pcChar, char charSeperator)
{
	m_pkList.m_pkParent = &m_pkList;
	m_pkList.m_pkNext = NULL;
	m_pkLast = &m_pkList;
	m_pkIndex = &m_pkList;
	m_cSeperator = charSeperator;
	m_iIndex = -1;
	m_iCount = 0;
	m_bEmpty = (m_iIndex == -1);
	Set(pcChar);
}

StrIndex::~StrIndex()
{
	Clear();
}

//////////////////////////////////////////////////////////////////////
// Private
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Protected
//////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////
// Public
//////////////////////////////////////////////////////////////////////

void StrIndex::setCharSeperator(char charSeperator)
{
	m_cSeperator = charSeperator;
}

bool StrIndex::SeekIndex(int iIndex, bool bRelative, bool bAbsBegin)
{
	if (bAbsBegin)
	{
		m_pkIndex = &m_pkList;
		m_iIndex = -1;
		return true;
	}
	if (bRelative)
		iIndex += m_iIndex;
	if ( (iIndex < -1) && (iIndex > m_iCount) )
		return false;
	else
	{
		if (iIndex > m_iIndex)
		{
			while (iIndex != m_iIndex)
			{
				m_pkIndex = m_pkIndex->m_pkNext;
				m_iIndex++;
			}
		}
		else if (iIndex < m_iIndex)
		{
			while (iIndex != m_iIndex)
			{
				m_pkIndex = m_pkIndex->m_pkParent;
				m_iIndex--;
			}
		}
		return true;
	}	
}

void StrIndex::Set(const char *pcChar)
{
	if (pcChar != NULL)
	{
		int iPos = 0;
		Clear();
		string kString = pcChar;
		string kSubStr = "";
		iPos = kString.find(m_cSeperator);
		while (iPos != -1)
		{
			kSubStr = kString.substr(0, iPos);
			StrIndex::Add(kSubStr.c_str());
			kString = kString.substr(iPos+1, kString.size());
			iPos = kString.find(m_cSeperator);
		}
		StrIndex::Add(kString.c_str());
	}
}

const char *StrIndex::Get()
{
	static string kResult;
	kResult.erase();
	TStrIndexItem *pkIndex = m_pkList.m_pkNext;
	while (pkIndex != NULL)
	{
		kResult = kResult + m_cSeperator;
		kResult = kResult + pkIndex->m_kString;
		pkIndex = pkIndex->m_pkNext;
	}
	kResult = kResult.substr(1,kResult.size()-1);
	return kResult.c_str();
}

void StrIndex::Update(const char *pcChar)
{
	if (m_pkIndex != &m_pkList)
		m_pkIndex->m_kString = pcChar;
}

void StrIndex::Add(const char *pcChar)
{
	TStrIndexItem *pkNew = new TStrIndexItem;
	if (pkNew != NULL)
	{
		pkNew->m_pkParent = m_pkLast;
		pkNew->m_pkNext = NULL;
		pkNew->m_kString = pcChar;
		m_pkLast->m_pkNext = pkNew;
		m_pkLast = m_pkLast->m_pkNext;
		m_iCount++;
		
	}
}

void StrIndex::Delete()
{
	if (m_pkIndex != &m_pkList)
	{
		TStrIndexItem *pkDelete = m_pkIndex;
		pkDelete->m_pkParent->m_pkNext = pkDelete->m_pkNext;
		if ( pkDelete->m_pkNext != NULL)
			m_pkIndex = pkDelete->m_pkNext;
		else
		{
			m_pkIndex = pkDelete->m_pkParent;
			m_iIndex--;
		}
		delete pkDelete;
		m_iCount--;
	}
}

void StrIndex::Erase()
{
	m_pkIndex->m_kString = "";
}

bool inline StrIndex::IsEmpty()
{
	return (m_iIndex == -1);
}

void StrIndex::SetSize(const unsigned int iSize)
{
	while (m_iIndex+1 != iSize )
	{
		if (m_iIndex+1 < iSize )
			Add("");
		else if (m_iIndex+1 > iSize )
			Delete();
	}
}

bool StrIndex::uiInt(const unsigned int iIndex, unsigned int &ref)
{
	string kString = operator[] (iIndex);
	if (kString.size() != 0)
	{
		ref = atoi(kString.c_str());
		return true;
	}
	else
		return false;
}

bool StrIndex::iInt(const unsigned int iIndex, int &ref)
{
	string kString = operator[] (iIndex);
	if (kString.size() != 0)
	{
		ref = atoi(kString.c_str());
		return true;
	}
	else
		return false;
}

bool StrIndex::iLong(const unsigned int iIndex, long &ref)
{
	string kString = operator[] (iIndex);
	if (kString.size() != 0)
	{
		ref = atol(kString.c_str());
		return true;
	}
	else
		return false;
}


bool StrIndex::iDouble(const unsigned int iIndex, double &ref)
{
	string kString = operator[] (iIndex);
	if (kString.size() != 0)
	{
		ref = atof(kString.c_str());
		return true;
	}
	else
		return false;
}

void StrIndex::Clear()
{
	TStrIndexItem *pkList = &m_pkList;
	TStrIndexItem *pkDelete = NULL;
	while (pkList->m_pkNext != NULL)
	{
		pkDelete = pkList->m_pkNext;
		pkList->m_pkNext = pkDelete->m_pkNext;
		delete pkDelete;
		m_iCount--;
	}
	m_pkLast = &m_pkList;
	m_pkIndex = &m_pkList;
	m_iIndex = -1;
}

void StrIndex::Start()
{
	SeekIndex(-1, true, true);
}
	
const char *StrIndex::Read()
{
	if ( SeekIndex(1, true) )
		return m_pkIndex->m_kString.c_str();
	else
		return m_pkList.m_kString.c_str();
}

bool StrIndex::End()
{
	return (m_pkIndex->m_pkNext == NULL);
}


//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////


string & StrIndex::operator [] (const unsigned int iIndex)
{
	if (SeekIndex(iIndex))
		return m_pkIndex->m_kString;
	else
		return m_pkList.m_kString;
}

/*
void StrIndex::operator = (string &kString)
{
	m_pkIndex->m_kString = kString;
}*/


void StrIndex::operator + (const char *pcChar)
{
	Add(pcChar);
}

void StrIndex::operator + (string &kString)
{
	Add(kString.c_str());
}