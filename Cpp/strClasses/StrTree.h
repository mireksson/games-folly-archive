#if !defined STR_TREE_H
#define STR_TREE_H

#include "StrTreeNode.h"
#include "StrList.h"

const unsigned int
	MAX_LOADFROMFILE_LINE_LENGTH = 1024;

using namespace std;

typedef class StrTree TStrTree;

class StrTree : TreeNode
{
private:
	TTreeNode
		*m_pkOpened;
	TTreeNode *OpenTree(const char *pcTreeName, bool bCreate);
public:
	StrTree();
	virtual ~StrTree();
	// Tree
	const char *Name();
	const char *LongName();

	bool Open(const char *pcTreeName, bool bCreate);
	void Delete(const char *pcTreeName);
	bool Exists(const char *pcTreeName);
	bool HasKeys();
	bool HasSubTrees();
	void ClearSubTrees();
	void ClearKeys();
	void Clear();
	//void SetRootTreeSeperator(const char cSeperator);
	void LoadFromFile(const char *pcFileName);
	void SaveToFile(const char *pcFileName);
	// List
	const char *ReadKey(const char *pcKeyName);
	const char *Key();
	void WriteKey(const char *pcKeyName, const char *pcKeyValue);
	bool IsKey(const char *pcKeyName);
	void DeleteKey(const char *pcKeyName);

	//
	friend ostream & operator << (ostream &kOstream, TStrTree &kStrTree);
};

#endif 
