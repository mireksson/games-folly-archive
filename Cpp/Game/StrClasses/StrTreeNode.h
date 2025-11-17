#if !defined STR_TREE_NODE_H
#define STR_TREE_NODE_H

#include "StrBasicNode.h"
#include "StrRootNode.h"

using namespace std;

const char
	TREE_NODE_LONGNAME_SEPERATOR	= '\\',
	TREE_NODE_BEGIN_LONGNAME_CHAR	= '[',
	TREE_NODE_END_LONGNAME_CHAR		= ']';

typedef class TreeNode TTreeNode;

class TreeNode : TStrBasicNode
{
private:
	TTreeNode
		*m_pkParent,
		*m_pkSub,
		*m_pkNext,
		*m_pkLast;
		//*m_pkFindResultParent;
	string
		m_kLongName;
	bool
		m_bRootTree;

	TreeNode(const char *pcTreeName);
	int
		m_uiItems;
public:
	TreeNode();
	virtual ~TreeNode();

	TStrRootNode KeyList;

	TTreeNode *Parent();
	TTreeNode *Next();
	TTreeNode *Last();
	TTreeNode *SubTree(bool bCreate);
	void SetParent(TTreeNode *pkNode);
	void SetNext(TTreeNode *pkNode);
	void SetLast(TTreeNode *pkNode);
	const char *Name() const;
	void SetName(const char *pcTreeName);
	const char *LongName();
	bool IsRoot() const;
	//
	TTreeNode *FindPrevious(const char *pcTreeName);
	TTreeNode *Add(const char *pcTreeName, bool bCreate);
	void Delete(const char *pcTreeName);
	bool Exists(const char *pcTreeName);
	void Clear();
	int inline Items() { return m_uiItems; }
	//
	//const char RootTreeSeperator();
	//void SetRootTreeSeperator(const char cSeperator);
	//
	friend ostream & operator << (ostream &kOstream, TTreeNode &kTreeNode);
};

#endif 
