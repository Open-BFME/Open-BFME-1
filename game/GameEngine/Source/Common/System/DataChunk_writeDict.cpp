// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// DataChunkOutput::writeDict, retail RVA 0x001043B0: writes the pair count,
// then for each pair the name id and type followed by the value.
// Source shape: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/
// GameEngine/Source/Common/System/DataChunk.cpp.
//
// The other DataChunk bodies stay in DataChunk.cpp. This one needs its own
// file: with that file's pool headers the inlined allocateID bumps m_nextID in
// EAX, where retail uses ECX.

#include <stdio.h>
#include "ascii_string.h"
#include "unicode_string.h"

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef float Real;
typedef char Byte;
typedef bool Bool;

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

class NameKeyGenerator
{
public:
	AsciiString keyToName(NameKeyType key);
};

extern NameKeyGenerator *TheNameKeyGenerator;

// Retail packs the pairs right after the two-byte count, at data+6.
class Dict
{
public:
	enum DataType
	{
		DICT_NONE = -1,
		DICT_BOOL = 0,
		DICT_INT,
		DICT_REAL,
		DICT_ASCIISTRING,
		DICT_UNICODESTRING
	};

	Int getPairCount() const { return m_data ? m_data->m_numPairsUsed : 0; }

	NameKeyType getNthKey(Int n) const
	{
		if (!m_data || n < 0 || n >= m_data->m_numPairsUsed)
			return NAMEKEY_INVALID;
		return m_data->peek()[n].getName();
	}

	DataType getNthType(Int n) const
	{
		if (!m_data || n < 0 || n >= m_data->m_numPairsUsed)
			return DICT_NONE;
		return m_data->peek()[n].getType();
	}

	Bool getNthBool(Int n) const;
	Int getNthInt(Int n) const;
	Real getNthReal(Int n) const;
	AsciiString getNthAsciiString(Int n) const;
	UnicodeString getNthUnicodeString(Int n) const;

private:
#pragma pack(push, 1)
	struct DictPair
	{
		Int m_key;
		void *m_value;

		NameKeyType getName() const { return (NameKeyType)(((UnsignedInt)m_key) >> 8); }
		DataType getType() const { return (DataType)(m_key & 0xff); }
	};

	struct DictPairData
	{
		Int m_refCount;
		UnsignedShort m_numPairsUsed;
		DictPair m_pairs[1];

		DictPair *peek() { return m_pairs; }
	};
#pragma pack(pop)

	DictPairData *m_data;
};

class Mapping
{
public:
protected:
	virtual ~Mapping();
public:

	Mapping *next;
	AsciiString name;
	UnsignedInt id;
};

class DataChunkTableOfContents
{
public:
	UnsignedInt allocateID(const AsciiString &name);

private:
	Mapping *findMapping(const AsciiString &name);

	Mapping *m_list;
	Int m_listLength;
	UnsignedInt m_nextID;
	Bool m_headerOpened;
};

// Matched out of line at 0x00103D60 in DataChunk.cpp; retail inlines it here.
inline UnsignedInt DataChunkTableOfContents::allocateID(const AsciiString &name)
{
	Mapping *m = findMapping(name);

	if (m)
		return m->id;
	else
	{
		// allocate new id mapping
		m = new Mapping;

		m->id = m_nextID++;
		m->name = name;

		// prepend to list
		m->next = m_list;
		m_list = m;

		m_listLength++;

		return m->id;
	}
}

class DataChunkOutput
{
public:
	void writeReal(Real r) { ::fwrite((const char *)&r, sizeof(float), 1, m_tmp_file); }
	void writeInt(Int i) { ::fwrite((const char *)&i, sizeof(Int), 1, m_tmp_file); }
	void writeByte(Byte b) { ::fwrite((const char *)&b, sizeof(Byte), 1, m_tmp_file); }
	// Both only call fwrite, and retail's unwind states show they cannot throw.
	void writeAsciiString(const AsciiString &theString) throw();
	void writeUnicodeString(UnicodeString theString) throw();
	void writeDict(const Dict &d);

private:
	void *m_pOut;
	FILE *m_tmp_file;
	DataChunkTableOfContents m_contents;
};

// ?writeDict@DataChunkOutput@@QAEXABVDict@@@Z
void DataChunkOutput::writeDict(const Dict &d)
{
	UnsignedShort len = d.getPairCount();
	::fwrite((const char *)&len, sizeof(UnsignedShort), 1, m_tmp_file);

	for (int i = 0; i < len; i++)
	{
		NameKeyType k = d.getNthKey(i);
		AsciiString kname = TheNameKeyGenerator->keyToName(k);

		Int keyAndType = m_contents.allocateID(kname);
		keyAndType <<= 8;
		Dict::DataType t = d.getNthType(i);
		keyAndType |= (t & 0xff);
		writeInt(keyAndType);

		switch (t)
		{
			case Dict::DICT_BOOL:
				writeByte(d.getNthBool(i) ? 1 : 0);
				break;
			case Dict::DICT_INT:
				writeInt(d.getNthInt(i));
				break;
			case Dict::DICT_REAL:
				writeReal(d.getNthReal(i));
				break;
			case Dict::DICT_ASCIISTRING:
				writeAsciiString(d.getNthAsciiString(i));
				break;
			case Dict::DICT_UNICODESTRING:
				writeUnicodeString(d.getNthUnicodeString(i));
				break;
			default:
				break;
		}
	}
}
