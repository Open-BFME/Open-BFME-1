// stlport
// cl: /DNDEBUG /MD /O2 /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// ?bfmeRelinkEAT@BfmeNodeEAT@Rva0035E510@@QAEXPAV12@PAH1@Z
// Moves the node chain at `from` to the list at `to`, last node first. Every
// node's name record is moved from the source's string record table at +0x2C to
// this object's; a node whose name finds no index stays where it is. Called by
// 0x0035E510 (Rva0035E510LinkEAT.cpp) through ILT 0x0000D2BA.
#define _STLP_NO_EXCEPTIONS 1
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <deque>
#include <stack>
#include "ascii_string.h"

struct Rva0035D9B0Node
{
	Rva0035D9B0Node *next;
	int index;
	int references;
};

struct Rva0035D9B0Link
{
	Rva0035D9B0Link *next;
};

struct Rva0035D9B0Record
{
	__forceinline void push(Rva0035D9B0Link *node) { node->next = nodes; nodes = node; }

	int previous;
	int next;
	AsciiString name;
	unsigned char released;
	unsigned char pad;
	short references;
	Rva0035D9B0Link *nodes;
};

namespace Rva0035E510 { class BfmeNodeEAT; }

class Rva0035D2B0StringRecordTable
{
	friend class Rva0035E510::BfmeNodeEAT;
	int findOrCreateIndex(AsciiString *name);

public:
	void release(int index);

	int *begin;
	int *end;
	int *capacity;
	Rva0035D9B0Record *records;
};

static inline Rva0035D9B0Node *nodeAt(Rva0035D9B0Node **link) { return *link; }

namespace Rva0035E510 {

class BfmeNodeEAT
{
public:
	void bfmeRelinkEAT(BfmeNodeEAT *source, int *from, int *to);

private:
	char m_unmodelled_00[0x2c];
	Rva0035D2B0StringRecordTable m_table;
};

void BfmeNodeEAT::bfmeRelinkEAT(BfmeNodeEAT *source, int *from, int *to)
{
	_STL::stack<Rva0035D9B0Node **> slots;
	for (Rva0035D9B0Node **slot = (Rva0035D9B0Node **)from; *slot; slot = &(*slot)->next)
		slots.push(slot);

	if (!slots.empty())
	{
		Rva0035D2B0StringRecordTable *sourceTable = &source->m_table;
		Rva0035D2B0StringRecordTable *table = &m_table;
		do
		{
			Rva0035D9B0Node **link = slots.top();
			Rva0035D9B0Node *first = *link;
			int oldIndex = first->index;
			Rva0035D9B0Record *sourceRecords = sourceTable->records;
			Rva0035D9B0Record *record = &sourceRecords[oldIndex];
			int index = table->findOrCreateIndex(&record->name);
			_ReadWriteBarrier();
			if (index != -1)
			{
				Rva0035D9B0Record *records = table->records;
				Rva0035D9B0Record *destination = &records[index];
				Rva0035D9B0Link *node = record->nodes;
				record->nodes = node->next;
				destination->push(node);
				sourceTable->release(oldIndex);
			}
			if (index != -1)
			{
				Rva0035D9B0Node *moved = *link;
				moved->index = index;
				Rva0035D9B0Record *records = table->records;
				int references = records[index].references;
				Rva0035D9B0Node *const &current = nodeAt(link);
				current->references = references;
				_ReadWriteBarrier();
				Rva0035D9B0Node *next = (*link)->next;
				(*link)->next = *(Rva0035D9B0Node **)to;
				*(Rva0035D9B0Node **)to = *link;
				*link = next;
			}
			slots.pop();
		} while (!slots.empty());
	}
}

}
