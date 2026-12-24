// ScriptEngine helper at 0x0035BCE0 (Scripts.cpp).  Releases one entry of a
// version table: walks to the entry's version, releases its children and
// siblings, unlinks the entry from the caller's list, drops the table row's
// newest version and frees the entry.
//
// The neighbouring methods at 0x0035B3D0 and 0x0035BDE0 identify this receiver
// as BfmeThingFFF; the table object sits at +0x0C, with its rows at +0x18.  No
// caller names this method, so the address-derived name keeps its identity open.

struct Rva0035BCE0Entry;

struct Rva00354A00Node
{
	~Rva00354A00Node();

	Rva00354A00Node *m_next;      // +0x0  version-chain link
	unsigned char m_unused4[4];   // +0x4
	Rva0035BCE0Entry *m_child;    // +0x8  first of a child entry chain
	Rva0035BCE0Entry *m_sibling;  // +0xC  head-of-list entry stepped via bfmeStepFFF
};

struct ScriptPoolObject
{
	void deleteInstance(int destroy);
};

struct Rva0035BCE0Entry
{
	Rva0035BCE0Entry *m_next;   // +0x0
	int m_tableIndex;           // +0x4
	int m_targetVersion;        // +0x8
};

struct Rva0035BCE0TableRow
{
	unsigned char m_unused[0xE]; // +0x0
	short m_version;             // +0xE
	Rva00354A00Node *m_head;     // +0x10
};

struct BfmeSubFFF;

class Rva00359330StringRecordTable
{
public:
	void release(int index);
};


class BfmeThingFFF
{
public:
	void bfmeStepFFF(BfmeSubFFF *list, void *entryPointer);
	void rva0035bce0(Rva0035BCE0Entry **listSlot, Rva0035BCE0Entry *entry);

private:
	unsigned char m_unused[0x18];
	Rva0035BCE0TableRow *m_table; // +0x18
};

struct Rva0035BCE0Table
{
	unsigned char m_pad[0x0c];
	Rva0035BCE0TableRow *m_table; // +0x0C

	// The newest version comes first; step back to the requested one.
	Rva00354A00Node *findNode(int index, int target)
	{
		Rva0035BCE0TableRow *row = &m_table[index];
		int version = row->m_version;
		Rva00354A00Node *node = row->m_head;
		if (version > target)
		{
			int diff = version - target;
			do
			{
				node = node->m_next;
			} while (--diff);
		}
		return node;
	}

	void popVersion(int index)
	{
		Rva0035BCE0TableRow *row = &m_table[index];
		Rva00354A00Node *headNode = row->m_head;
		row->m_head = headNode->m_next;
		delete headNode;
		((Rva00359330StringRecordTable *)this)->release(index);
	}
};

void BfmeThingFFF::rva0035bce0(Rva0035BCE0Entry **listSlot, Rva0035BCE0Entry *entry)
{
	Rva00354A00Node *node = ((Rva0035BCE0Table *)((char *)this + 0xC))
		->findNode(entry->m_tableIndex, entry->m_targetVersion);

	while (node->m_child)
		rva0035bce0(&node->m_child, node->m_child);

	while (node->m_sibling)
		bfmeStepFFF((BfmeSubFFF *)&node->m_child, node->m_sibling);

	Rva0035BCE0Entry **link = listSlot;
	while (*link != entry)
	{
		Rva0035BCE0Entry *previous = *link;
		if (previous == 0)
		{
			link = 0;
			break;
		}
		link = &previous->m_next;
	}
	if (link != 0)
	{
		*link = entry->m_next;
		entry->m_next = 0;
	}

	((Rva0035BCE0Table *)((char *)this + 0xC))->popVersion(entry->m_tableIndex);

	ScriptPoolObject *leftover = (ScriptPoolObject *)entry->m_next;
	if (leftover)
		leftover->deleteInstance(1);
	::operator delete(entry);
}
