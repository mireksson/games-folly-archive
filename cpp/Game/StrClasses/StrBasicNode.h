#if !defined STR_BASIC_NODE_H
#define STR_BASIC_NODE_H

#include <fstream>
#include <string>

using namespace std;

typedef class StrBasicNode TStrBasicNode;

class StrBasicNode  
{	
private:
	string
		m_kName;
	TStrBasicNode
		*m_pkParent,
		*m_pkNext;

public:
	StrBasicNode();
	StrBasicNode(const char *pcNodeName);
	virtual ~StrBasicNode();

	TStrBasicNode *Parent();
	TStrBasicNode *Next();
	void SetParent(TStrBasicNode *pkNode);
	void SetNext(TStrBasicNode *pkNode);

	const char *Name() const;
	void SetName(const char *pcNodeName);
	
};

#endif 
