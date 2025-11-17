#if !defined STR_ROOT_NODE_H
#define STR_ROOT_NODE_H

#include "StrNode.h"

using namespace std;

typedef class StrRootNode TStrRootNode;

class StrRootNode : TStrNode
{
private:
	TStrNode
		*m_pkOpened,
		*m_pkLast,
		*m_pkFindResultParent;
	bool 
		m_bNameOverload;
	string
		m_kEmpty;
	int
		m_uiItems;

public:
	StrRootNode();
	virtual ~StrRootNode();

	TStrNode *Find(const char *pcNodeName);
	TStrNode *Add(const char *pcNodeName, const char *pcNodeValue, bool bCreate);

	const char *Key();
	void NameOverload(bool bNameOverload);
	const char *Read(const char *pcNodeName);
	void Write(const char *pcNodeName, const char *pcNodeValue);
	void Delete(const char *pcNodeName);
	bool Exists(const char *pcNodeName);
	bool IsEmpty();
	void Clear();
	int inline Items() { return m_uiItems; }
	//
	friend ostream & operator << (ostream &kOstream, TStrRootNode &kStrRootNode);
	TStrNode *operator + (const string &kString);
};

#endif 
