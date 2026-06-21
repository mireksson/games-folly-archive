//-------------------------------------------------------------------------------------------------//
// C++ Class	: TStrList
// Author		: Miroslaw Marcinkowski, mirek.box@home.se
// Created		: 2002-04-04
// Modified		: 2002-04-17
// Description	:
// 
//-------------------------------------------------------------------------------------------------//

#include "StrList.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

StrList::StrList()
{

}

StrList::~StrList()
{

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


void StrList::LoadFromFile(const char *pcFileName)
{
	fstream kFstream;
	kFstream.open(pcFileName, ios::in );
	string kLine;
	if (kFstream.is_open())
	{
		while (!kFstream.eof())
		{
			getline(kFstream, kLine);
			Add(kLine.c_str());
		}
		kFstream.close();
	}
}


void StrList::SaveToFile(const char *pcFileName)
{
}


//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////


string & StrList::operator [] (const unsigned int iIndex)
{
	return StrIndex::operator [] (iIndex);
}

/*
void StrList::operator = (string &kString)
{
	m_pkIndex->m_kLine = kString;
}*/


void StrList::operator + (const char *pcChar)
{
	StrIndex::operator + (pcChar);
}

void StrList::operator + (string &kString)
{
	StrIndex::operator + (kString);
}