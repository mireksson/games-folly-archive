#ifndef STR_INDEX_H
#define STR_INDEX_H

#include <fstream>
#include <string>

using namespace std;

const char
	STR_INDEX_SEPERATOR = ',';

typedef struct StrIndexItem TStrIndexItem;

struct StrIndexItem
{
	TStrIndexItem
		*m_pkParent,
		*m_pkNext;
	string
		m_kString;
};

typedef class StrIndex TStrIndex;

class StrIndex
{	
private:
	TStrIndexItem
		m_pkList,
		*m_pkLast,
		*m_pkIndex;
	char
		m_cSeperator;
	bool
		m_bEmpty;
	int
		m_iIndex;
	unsigned int
		m_iCount;
	
public:
	StrIndex();
	StrIndex(const char *pcChar, char charSeperator = STR_INDEX_SEPERATOR);
	virtual ~StrIndex();

	void setCharSeperator(char charSeperator);

	bool SeekIndex(int iIndex, bool bRelative = false, bool bAbsBegin = false);
	
	void Set(const char *pcChar);
	const char *Get();
	
	void Add(const char *pcChar);
	void Update(const char *pcChar);
	void Delete();
	void Erase();
	bool IsEmpty();
	void Clear();
	void SetSize(const unsigned int iSize);

	bool iInt(const unsigned int iIndex, int &ref);
	bool uiInt(const unsigned int iIndex, unsigned int &ref);
	bool iLong(const unsigned int iIndex, long &ref);
	bool iDouble(const unsigned int iIndex, double &ref);

	unsigned int inline Count() { return m_iCount; }
	int inline Index() { return m_iIndex; }

	void Start();
	const char *Read();
	bool End();

	string & operator [] (const unsigned int iIndex);
	//void operator = (string &kString);
	void operator + (const char *pcChar);
	void operator + (string &kString);

};

#endif 
