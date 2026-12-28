// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: MetaMap::~MetaMap (0x005B7260, 144 B). MetaMap derives from
// SubsystemInterface and keeps a singly-linked MetaMapRec list at +8 (the
// same layout MetaMap::getMetaMapRec already pins in
// MetaMap_getMetaMapRecThunk.cpp: m_next@0, m_description (UnicodeString)@0x1c,
// m_displayName (UnicodeString)@0x20). The body walks the list, releases
// each node's two wide strings, frees the node with plain operator delete,
// then chains to the base SubsystemInterface destructor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva005B6AA0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva005B6AB0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva005B6AC0@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

template <typename T>
class StringBase
{
public:
	~StringBase()
	{
		releaseBuffer();
	}

	void *m_data;

private:
	void releaseBuffer();
};

class UnicodeStringField : private StringBase<unsigned short>
{
public:
	~UnicodeStringField() {}
};

// TU-local view in an anonymous namespace: retail inlines ~MetaMapRec here, so
// its implicit COMDAT must not collide with the strong retail ??1MetaMapRec
// (0x005B6FC0) in MetaMapRecDestructorThunks.cpp.
namespace {
struct MetaMapRec
{
	MetaMapRec *m_next;					// +0x00
	unsigned char m_gap[0x1c - 4];
	UnicodeStringField m_description;			// +0x1c
	UnicodeStringField m_displayName;			// +0x20
};
}

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class MetaMap : public SubsystemInterface
{
public:
	MetaMap();
	virtual ~MetaMap();

private:
	unsigned char m_unreconstructed04[ 8 - 4 ];
	MetaMapRec *m_metaMaps;				// +0x08
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?Rva005B6AA0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?Rva005B6AB0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?Rva005B6AC0@@YAXXZ" )
};

// ??0MetaMap@@QAE@XZ
MetaMap::MetaMap() : m_metaMaps(0)
{
}

// ??1MetaMap@@UAE@XZ
MetaMap::~MetaMap()
{
	while ( m_metaMaps )
	{
		MetaMapRec *next = m_metaMaps->m_next;
		delete m_metaMaps;
		m_metaMaps = next;
	}
}
