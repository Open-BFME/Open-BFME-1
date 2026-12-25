// cl: /Igame/Libraries/Source/WWVegas/WWLib
// The retail body is the name-index lookup on the first string-record table (its release body is 0x00359330).
// Its table layout is shared with Rva00359330StringRecordRelease.cpp; byte-twin of Rva00359530StringRecordFindIndex.cpp (tools/twin_scan.py).

#include "ascii_string.h"

// Both bodies call ILT 0x220C5 -> 0x0005FEB0, the matched out-of-line
// StringBase<char>::compare(const StringBase<char> &) (StringBase.cpp), not the inline
// AsciiString::compare.

struct Rva00359330Record
{
	int m_previous;
	int m_next;
	AsciiString m_name;
	unsigned char m_released;
	unsigned char m_pad;
	unsigned short m_references;
	void *m_nodes;
};

class Rva00359330StringRecordTable
{
public:
	int findRecordIndex( AsciiString *name );

private:
	int findNameIndex( AsciiString *name );

	int *m_nameIndexesBegin;
	int *m_nameIndexesEnd;
	int *m_nameIndexesCapacity;
	Rva00359330Record *m_records;
	int m_10;
	int m_14;
	int m_freeHead;
	int m_activeTail;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva0035DD40GroupParserParse.cpp.
inline __declspec(noinline) int Rva00359330StringRecordTable::findRecordIndex( AsciiString *name )
{
	unsigned int nameIndex = findNameIndex( name );
	if ( nameIndex < m_nameIndexesEnd - m_nameIndexesBegin )
	{
		int recordIndex = m_nameIndexesBegin[nameIndex];
		if ( m_records[recordIndex].m_name.StringBase<char>::compare( *name ) == 0 )
			return recordIndex;
	}

	return -1;
}

struct Rva00359530Record
{
	int m_previous;
	int m_next;
	AsciiString m_name;
	unsigned char m_released;
	unsigned char m_pad;
	unsigned short m_references;
	void *m_nodes;
};

class Rva00359530StringRecordTable
{
public:
	int findRecordIndex( AsciiString *name );

private:
	int findNameIndex( AsciiString *name );

	int *m_nameIndexesBegin;
	int *m_nameIndexesEnd;
	int *m_nameIndexesCapacity;
	Rva00359530Record *m_records;
	int m_10;
	int m_14;
	int m_freeHead;
	int m_activeTail;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva0035DF10ScriptParserParse.cpp.
inline __declspec(noinline) int Rva00359530StringRecordTable::findRecordIndex( AsciiString *name )
{
	unsigned int nameIndex = findNameIndex( name );
	if ( nameIndex < m_nameIndexesEnd - m_nameIndexesBegin )
	{
		int recordIndex = m_nameIndexesBegin[nameIndex];
		if ( m_records[recordIndex].m_name.StringBase<char>::compare( *name ) == 0 )
			return recordIndex;
	}

	return -1;
}

// ?forceRva00359330StringRecordTableFindRecordIndex@@YAPAXXZ absent-from-retail
void *forceRva00359330StringRecordTableFindRecordIndex()
{
	int (Rva00359330StringRecordTable::*function)(AsciiString *name) = &Rva00359330StringRecordTable::findRecordIndex;
	return *(void **)&function;
}

// ?forceRva00359530StringRecordTableFindRecordIndex@@YAPAXXZ absent-from-retail
void *forceRva00359530StringRecordTableFindRecordIndex()
{
	int (Rva00359530StringRecordTable::*function)(AsciiString *name) = &Rva00359530StringRecordTable::findRecordIndex;
	return *(void **)&function;
}
