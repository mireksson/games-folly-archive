#ifndef STR_LIST_H
#define STR_LIST_H

#include <fstream>
#include <string>
#include "StrIndex.h"

using namespace std;

typedef class StrList TStrList;

class StrList : public StrIndex
{	
private:

public:
	StrList();
	virtual ~StrList();

	void LoadFromFile(const char *pcFileName);
	void SaveToFile(const char *pcFileName);

	string & operator [] (const unsigned int iIndex);
	//void operator = (string &kString);
	void operator + (const char *pcChar);
	void operator + (string &kString);

};

#endif 
