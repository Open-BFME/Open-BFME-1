// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Map side list: clear one side's scripts and drop the teams it owns.
// RVA 0x00198F00, 505 bytes, reached through the thunk 0x00048D2E.
// Retail does not prove the class or method name.

// Retail operand 0x012A7918, the key WorldHeightMap.cpp defines.
typedef int Int;
typedef bool Bool;

#include "ascii_string.h"
#include <vector>

template <> inline int StringBase<char>::compare(const StringBase<char> &str) const
{
	int otherLength = str.m_data ? str.m_data->length : 0;
	const char *otherData = str.m_data ? str.m_data->data : "";
	int length = m_data ? m_data->length : 0;
	const char *data = m_data ? m_data->data : "";
	int result = memcmp(data, otherData, length < otherLength ? length : otherLength);
	return result ? result : length - otherLength;
}

enum NameKeyType { NAMEKEY_INVALID = 0 };

class StaticNameKey
{
public:
	NameKeyType key() const;
};

class GenKey
{
public:
	int fetch();
};

class Dict
{
public:
	enum DataType { DICT_NONE = -1, DICT_BOOL, DICT_INT, DICT_REAL, DICT_ASCIISTRING };
	DataType getType(NameKeyType key) const;
	AsciiString getAsciiString(NameKeyType key, bool *exists) const;
	void clear();

private:
	void *m_data;
};

class Gen0035B3A0
{
public:
	void cleanup(void);
};

struct BfmeTeamInfoSlot
{
	short m_next;
	short m_previous;
	short m_reserved;
	short m_free;
	Int m_generation;
	Dict m_dict;
};

typedef char BfmeTeamInfoSlotSizeCheck[(sizeof(BfmeTeamInfoSlot) == 0x10) ? 1 : -1];

class BfmeIndexedNodesFM
{
public:
	void bfmePrepareRelease(int index);
	// Retail inlines 0x001977F0 here; Bfme5IndexedNodeRelease.cpp owns that name.
	void bfmeReleaseInline(int index)
	{
		bfmePrepareRelease(index);
		BfmeTeamInfoSlot *nodes = m_nodes.begin();
		nodes[index].m_dict.clear();
		m_nodes[nodes[index].m_next].m_previous = nodes[index].m_previous;
		m_nodes[nodes[index].m_previous].m_next = nodes[index].m_next;
		short oldFreeHead = m_freeHead;
		--m_count;
		nodes[index].m_next = oldFreeHead;
		m_freeHead = static_cast<short>(index);
	}

	char m_tree[0x0c];
	_STL::vector<BfmeTeamInfoSlot> m_nodes;	// +0x0C, 16-byte records
	short m_count;
	short m_freeHead;
};

typedef char BfmeIndexedNodesFMSizeCheck[(sizeof(BfmeIndexedNodesFM) == 0x1c) ? 1 : -1];

struct BfmeSidesInfo
{
	void *m_pBuildList;
	Dict m_dict;
	Gen0035B3A0 *m_scripts;
	char m_tail[0x0c];
};

typedef char BfmeSidesInfoSizeCheck[(sizeof(BfmeSidesInfo) == 0x18) ? 1 : -1];

class SideTeams00198F00
{
public:
	void removeOwnedTeams(int index);
	BfmeSidesInfo *getSideInfo(int side)
	{
		if (side >= 0 && side < m_numSides)
			return &m_sides[side];
		return 0;
	}

private:
	char m_prefix[0x28];
	int m_numSides;
	BfmeSidesInfo m_sides[32];
	int m_numSkirmishSides;
	BfmeSidesInfo m_skirmishSides[32];
	BfmeIndexedNodesFM m_teamrec;
};

extern const StaticNameKey TheKey_teamLibraryMapName;
extern const StaticNameKey TheKey_teamOwner;
extern "C" GenKey __identifier("?TheKey_playerName@@3VStaticNameKey@@B");
#define GenKey0012A7918 __identifier("?TheKey_playerName@@3VStaticNameKey@@B")

void SideTeams00198F00::removeOwnedTeams(int index)
{
	BfmeSidesInfo *side = getSideInfo(index);

	if (side->m_scripts != 0)
		side->m_scripts->cleanup();

	AsciiString sideName =
		side->m_dict.getAsciiString(static_cast<NameKeyType>(GenKey0012A7918.fetch()), 0);

	for (int teamIndex = m_teamrec.m_nodes[0].m_next; teamIndex != 0; )
	{
		// The link is read as a short first; the team may be released below.
		short next = m_teamrec.m_nodes[teamIndex].m_next;
		int nextTeam = next;
		Dict *dict = &m_teamrec.m_nodes[teamIndex].m_dict;
		if (dict->getType(TheKey_teamLibraryMapName.key()) == Dict::DICT_ASCIISTRING
			&& ((const StringBase<char> &)dict->getAsciiString(TheKey_teamOwner.key(), 0)).compare(sideName) == 0)
			m_teamrec.bfmeReleaseInline(teamIndex);
		teamIndex = nextTeam;
	}
}
