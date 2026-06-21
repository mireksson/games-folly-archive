#ifndef STR_NODE_H
#define STR_NODE_H

#include "StrBasicNode.h"
#include "StrList.h"

using namespace std;

const char STR_NODE_KEY_VALUE_SEPERATOR = '=';

typedef class StrNode TStrNode;

class StrNode : TStrBasicNode
{
private: 
	string
		m_kValue,
		m_kKey;
	TStrNode
		*m_pkParent,
		*m_pkNext;
	bool
		m_bReadOnly;
public:

	StrNode();
	StrNode(const char *pcName, const char *pcValue);
	virtual ~StrNode();

	TStrNode *Parent();
	TStrNode *Next();

	const char *Name() const;
	void SetName(const char *pcValue);
	void SetParent(TStrNode *pkNode);
	void SetNext(TStrNode *pkNode);

	const char *Value() const;
	void SetValue(const char *pcValue);

	const char *Key();

	bool ReadOnly();
	void SetReadOnly(bool bReadOnly);
	//
	friend ostream & operator << (ostream &kOstream, const TStrNode &kStrNode);
};

#endif 
