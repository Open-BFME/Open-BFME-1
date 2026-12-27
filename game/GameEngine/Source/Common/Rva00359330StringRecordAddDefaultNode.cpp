// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

extern "C" int __identifier("?g_ScriptNodeVftable@@3PAPAXA")[];

class Rva00354BC0
{
	public:
	Rva00354BC0 *m_link;
	private:
	void *m_vptr;
	int m_pair0;
	int m_pair1;
	char m_10;
	char m_11;
	char m_12;

public:
	Rva00354BC0()
		: m_link(0), m_pair0(0), m_pair1(0)
	{
		m_vptr = __identifier("?g_ScriptNodeVftable@@3PAPAXA");
		m_10 = 1;
		m_11 = 0;
		m_12 = 0;
	}
};

struct Rva00359330Record
{
	int m_previous;
	int m_next;
	AsciiString m_name;
	unsigned char m_released;
	unsigned char m_pad;
	unsigned short m_references;
	Rva00354BC0 *m_nodes;
};

class Rva00359330StringRecordTable
{
public:
	int addNode(AsciiString *name);
	void release(int index);

private:

	int *m_nameIndexesBegin;
	int *m_nameIndexesEnd;
	int *m_nameIndexesCapacity;
	Rva00359330Record *m_records;
	int m_10;
	int m_14;
	int m_freeHead;
	int m_activeTail;
};

// Retail reaches body 0x0035C400 (still a gen-dump row, no definition of
// findOrCreateIndex) through ILT 0x000333C5.
extern "C" void __identifier("?rva0035C400@Rva00359330StringRecordTable@@QAEHPAVAsciiString@@@Z")() throw(...);

int Rva00359330StringRecordTable::addNode(AsciiString *name)
{
	typedef int (Rva00359330StringRecordTable::*FindFn)(AsciiString *name);
	union { void (*fn)(); FindFn call; } find = { __identifier("?rva0035C400@Rva00359330StringRecordTable@@QAEHPAVAsciiString@@@Z") };
	int index = (this->*find.call)(name);
	if (index != -1)
	{
		Rva00359330Record *records = m_records;
		try
		{
			Rva00359330Record *record = records + index;
			Rva00354BC0 *newNode = new Rva00354BC0();
			newNode->m_link = record->m_nodes;
			record->m_nodes = newNode;
		}
		catch (...)
		{
			release(index);
			throw;
		}
	}
	return index;
}
