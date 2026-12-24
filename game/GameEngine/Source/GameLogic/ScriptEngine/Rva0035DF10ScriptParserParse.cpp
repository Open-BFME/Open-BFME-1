// ?parse@Rva0035DF10ScriptParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Byte-exact 227B body at 0x0035DF10. The TU also carries the byte-exact
// compiler-private static unique-name helper rvaUniqueName0035a2a0 (0x0035A2A0),
// which appends a number until no live record has the name.
#include <vector>
#include "ascii_string.h"

class DataChunkInput
{
public:
	AsciiString readAsciiString();
};

struct DataChunkInfo
{
	AsciiString label;
	AsciiString parentLabel;
	unsigned short version;
	int dataSize;
};

class Xfer;
class Script
{
public:
	virtual void xfer( Xfer *xfer );
	bool Rva0035C0C0( DataChunkInput &file, unsigned short version );
};

struct Rva0035DF10ScriptNode
{
	Rva0035DF10ScriptNode *m_next;
	Script m_script;
};

struct Rva0035D800Node
{
	Rva0035D800Node *m_next;
	int m_index;
	int m_extra;
};

class Rva0035D800
{
public:
	Rva0035D800Node *makeNode(int key);
};

bool rvaLookupReleased0035a220(void *owner, AsciiString *name);

struct Rva00359530Record
{
	int m_previous;
	int m_next;
	AsciiString m_name;
	bool m_released;
	unsigned char m_pad;
	short m_references;
	struct Rva0035DF10ScriptNode *m_nodes;
};

// Retail reads the record table again after the comparison; the barrier before
// memcmp keeps that second load.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

static inline int rvaCompareData(const AsciiString &self, const char *thatData, int thatLen)
{
	const int thisLen = self.getLength();
	const char *thisData = self.str();
	_ReadWriteBarrier();
	int result = memcmp(thisData, thatData, thisLen < thatLen ? thisLen : thatLen);
	if (result != 0)
		return result;
	return thisLen - thatLen;
}

static inline int rvaCompareNames(const AsciiString &self, const AsciiString &other)
{
	const int thatLen = other.getLength();
	const char *thatData = other.str();
	return rvaCompareData(self, thatData, thatLen);
}

class Rva00359530StringRecordTable
{
public:
	int findRecordIndex(AsciiString *name)
	{
		unsigned int nameIndex = findNameIndex(name);
		if (nameIndex < m_nameIndexes.size())
		{
			int recordIndex = m_nameIndexes[nameIndex];
			if (rvaCompareNames(m_records[recordIndex].m_name, *name) == 0)
				return recordIndex;
		}
		return -1;
	}

	bool isReleased(AsciiString *name)
	{
		int recordIndex = findRecordIndex(name);
		if (recordIndex != -1)
			return m_records[recordIndex].m_released;
		return true;
	}

private:
	int findNameIndex(AsciiString *name);

public:
	std::vector<int> m_nameIndexes;
	std::vector<Rva00359530Record> m_records;
	int m_freeHead;
	int m_activeTail;
};

class Rva0035A220Owner
{
public:
	unsigned char m_head[0x2c];
	Rva00359530StringRecordTable m_nameTable;
};

static __declspec(noinline) void rvaUniqueName0035a2a0(Rva0035A220Owner *owner, AsciiString *name)
{
	if (!rvaLookupReleased0035a220(owner, name))
	{
		AsciiString candidate;
		int suffix = 0;
		do
		{
			candidate.format("%s %d", name->str(), ++suffix);
		} while (!owner->m_nameTable.isReleased(&candidate));
		*name = candidate;
	}
}

struct Rva0035DF10NodeList
{
	int m_0;
	Rva0035D800Node *m_head;

	Rva0035D800Node *getLast()
	{
		Rva0035D800Node *last = m_head;
		if (last)
			for (Rva0035D800Node *next = last->m_next; next; next = next->m_next)
				last = next;
		return last;
	}

	void insertAfter(Rva0035D800Node *prev, Rva0035D800Node *node)
	{
		if (prev)
		{
			node->m_next = prev->m_next;
			prev->m_next = node;
		}
		else
		{
			node->m_next = m_head;
			m_head = node;
		}
	}
};

class Rva0035DF10ScriptParser
{
public:
	bool parse(DataChunkInput &file, DataChunkInfo *info);

private:
	void *m_vtbl;
	int m_4;
	int m_8;
	Rva0035A220Owner *m_owner;
	Rva0035DF10NodeList *m_list;
};

bool Rva0035DF10ScriptParser::parse(DataChunkInput &file, DataChunkInfo *info)
{
	AsciiString name = file.readAsciiString();
	rvaUniqueName0035a2a0(m_owner, &name);
	Rva0035D800Node *node = ((Rva0035D800 *)m_owner)->makeNode((int)&name);
	Rva00359530StringRecordTable *table = &m_owner->m_nameTable;
	int skip = node->m_extra;
	Rva00359530Record &record = table->m_records[node->m_index];
	int count = record.m_references;
	Rva0035DF10ScriptNode *script = record.m_nodes;
	if (count > skip)
	{
		int n = count - skip;
		do
			script = script->m_next;
		while (--n);
	}
	script->m_script.Rva0035C0C0(file, info->version);

	m_list->insertAfter(m_list->getLast(), node);
	return true;
}
