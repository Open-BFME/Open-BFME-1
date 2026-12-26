// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// The AI construction path looks up a float value in a small tree.

struct BfmeLookupNode
{
	char m_bfmePad[0x14];
	float m_bfmeValue;
};

struct BfmeLookupIterator
{
	BfmeLookupNode *m_bfmeNode;
};

class BfmeLookupTree
{
public:
	BfmeLookupNode *m_bfmeHeader;
	unsigned int m_bfmeSize;
};

// Retail uses separate map-find instances for these two trees. Each ILT
// entry accepts the tree in ECX, the iterator result and the key address.
void j_00017af3(); // 0x0013F920
void j_00010442(); // 0x0013F980
typedef BfmeLookupIterator *(BfmeLookupTree::*FindCall)(BfmeLookupIterator &, const void *const &);

class Gen_001418F0
{
public:
	float bfmeFindFloat(const void *key);

private:
	char m_bfmePad[0x340];
	BfmeLookupTree m_bfmeTree;
};

extern const float g_rva01075350;

float Gen_001418F0::bfmeFindFloat(const void *key)
{
	BfmeLookupIterator found;
	if (m_bfmeTree.m_bfmeSize == 0)
		return g_rva01075350;
	else
	{
		union { void (*entry)(); FindCall call; } find = { j_00017af3 };
		(m_bfmeTree.*find.call)(found, key);
		if (found.m_bfmeNode == m_bfmeTree.m_bfmeHeader)
			return g_rva01075350;
		else
			return found.m_bfmeNode->m_bfmeValue;
	}
}

class Gen_00141940
{
public:
	float *bfmeFindFloat(const void *key);

private:
	char m_bfmePad[0x34c];
	BfmeLookupTree m_bfmeTree;
};

float *Gen_00141940::bfmeFindFloat(const void *key)
{
	BfmeLookupIterator found;
	if (m_bfmeTree.m_bfmeSize == 0)
		return 0;
	else
	{
		union { void (*entry)(); FindCall call; } find = { j_00010442 };
		(m_bfmeTree.*find.call)(found, key);
		if (found.m_bfmeNode == m_bfmeTree.m_bfmeHeader)
			return 0;
		return &found.m_bfmeNode->m_bfmeValue;
	}
}
