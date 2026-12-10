// cl: /O2 /GR- /EHsc-

// Open-BFME5: unique insertion into a hash table with an eight-byte value.

void *bfmeAllocNode(unsigned int bytes);
// Nothing defines this name; its pin is the 162-byte retail allocator body at
// 0x0082E540, matched as ?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z
// (game/Libraries/Source/WWVegas/WWLib/STL_new_alloc_allocateThunk.cpp), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeAllocNode@@YAPAXI@Z=?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")

struct BfmeHashValue
{
	unsigned int m_bfmeKey;
	int m_bfmeSecond;
};

void bfmeConstructF(BfmeHashValue *slot, const BfmeHashValue *source);
// Nothing defines this name; its pin is the 76-byte retail copy-construction body
// at 0x00852240, matched as the _STL pair _Construct template row
// ??$_Construct@U?$pair@$$CBHUGen_t_00852240_p12cd@@@_STL@@U12@@_STL@@YAXPAU?$pair@$$CBHUGen_t_00852240_p12cd@@@0@ABU10@@Z
// (game/gen_small/tgrid_122.cpp), so bind this stand-in there.
#pragma comment(linker, "/alternatename:?bfmeConstructF@@YAXPAUBfmeHashValue@@PBU1@@Z=??$_Construct@U?$pair@$$CBHUGen_t_00852240_p12cd@@@_STL@@U12@@_STL@@YAXPAU?$pair@$$CBHUGen_t_00852240_p12cd@@@0@ABU10@@Z")

struct BfmeHashNode
{
	BfmeHashNode *m_bfmeNext;
	BfmeHashValue m_bfmeValue;
};

struct BfmeBucketVector
{
	unsigned int size() const
	{
		return (unsigned int)(m_finish - m_start);
	}

	BfmeHashNode *&operator[](unsigned int index)
	{
		return m_start[index];
	}

	BfmeHashNode **m_start;
	BfmeHashNode **m_finish;
	BfmeHashNode **m_endOfStorage;
};

class Gen_00852760;

struct BfmeInsertResultF
{
	BfmeInsertResultF(BfmeHashNode *node, Gen_00852760 *table, bool inserted)
	{
		m_bfmeNode = node;
		m_bfmeTable = table;
		m_bfmeInserted = inserted;
	}

	BfmeHashNode *m_bfmeNode;
	Gen_00852760 *m_bfmeTable;
	bool m_bfmeInserted;
};

class Gen_00852760
{
public:
	BfmeInsertResultF bfmeInsertUnique(const BfmeHashValue *value);

private:
	char m_bfmeHead[4];
	BfmeBucketVector m_bfmeBuckets;
	int m_bfmeCount;
};

BfmeInsertResultF Gen_00852760::bfmeInsertUnique(const BfmeHashValue *value)
{
	unsigned int key = value->m_bfmeKey;
	unsigned int index = key % m_bfmeBuckets.size();
	BfmeHashNode *first = m_bfmeBuckets[index];

	for (BfmeHashNode *node = first; node; node = node->m_bfmeNext)
	{
		if (node->m_bfmeValue.m_bfmeKey == key)
			return BfmeInsertResultF(node, this, false);
	}

	BfmeHashNode *created = (BfmeHashNode *)bfmeAllocNode(sizeof(BfmeHashNode));

	created->m_bfmeNext = 0;
	bfmeConstructF(&created->m_bfmeValue, value);
	created->m_bfmeNext = first;
	m_bfmeBuckets[index] = created;
	++m_bfmeCount;

	return BfmeInsertResultF(created, this, true);
}
