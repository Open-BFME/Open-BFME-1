// cl: /DNDEBUG /MD /EHsc /DWIN32 /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x0039F0A0 (781 bytes): does the attribute filter behind this index
// accept a template owned by `player`, seen from `context`? OpenContain,
// BannerThingCounter::add and 0x003A04A0 call it through ILT 0x0001B437. The
// owner name is not proven, so it keeps the address-derived pin.
//
// Order of the tests: relationship, exact names in, exact names out,
// equivalent templates in, equivalent templates out, forbidden KindOf bits,
// then the KindOf rule (any, all or none).
//
// The two StringBase<char>::compare bodies are the matched ones of StringBase.cpp,
// inline as in the original header: retail calls the first comparison (0x0005F530)
// and expands the second. The expansion is written out below, since its early
// return spelling makes a copy of 0x0005F530 that differs from the matched one.

#include <vector>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../Include/Common/Enums/Relationship.h"

template <>
inline int StringBase<char>::compare(const char *str, int len) const
{
	const int myLen = m_data ? m_data->length : 0;
	const char *data = m_data ? &m_data->data[0] : "";
	int result = memcmp(data, str, myLen < len ? myLen : len);
	if (result == 0) {
		result = myLen - len;
	}
	return result;
}

template <>
inline int StringBase<char>::compare(const StringBase<char> &str) const
{
	const int len = str.m_data ? str.m_data->length : 0;
	const char *data = str.m_data ? &str.m_data->data[0] : "";
	return compare(data, len);
}

// The one pointer of StringBase<char>, whose member is private.
struct Rva0039F0A0Name
{
	struct Header { int ref_count; unsigned short length; unsigned short capacity; char data[1]; };
	const Header *m_data;
	int compareRaw(const char *str, int len) const;
	int compareName(const Rva0039F0A0Name &str) const;
};

// ?compareRaw@Rva0039F0A0Name@@QBEHPBDH@Z absent-from-retail
__forceinline int Rva0039F0A0Name::compareRaw(const char *str, int len) const
{
	const int myLen = m_data ? m_data->length : 0;
	const char *data = m_data ? &m_data->data[0] : "";
	int result = memcmp(data, str, myLen < len ? myLen : len);
	if (result != 0)
		return result;
	return myLen - len;
}

// ?compareName@Rva0039F0A0Name@@QBEHABU1@@Z absent-from-retail
__forceinline int Rva0039F0A0Name::compareName(const Rva0039F0A0Name &str) const
{
	const int len = str.m_data ? str.m_data->length : 0;
	const char *data = str.m_data ? &str.m_data->data[0] : "";
	return compareRaw(data, len);
}

class Team;

class Player
{
public:
	Relationship getRelationship(const Team *that) const;
	Team *getDefaultTeam() const { return m_defaultTeam; }

private:
	unsigned char m_pad00[0x230];
	Team *m_defaultTeam;							// +0x230
};

class Rva00132A20ThingMask
{
public:
	bool rva00132a20(const Rva00132A20ThingMask &that) const;
	bool any() const
	{
		for (UnsignedInt i = 0; i < 6; ++i)
			if (m_words[i] != 0)
				return true;
		return false;
	}

	UnsignedInt m_words[6];
};

template <int N> class BitFlags
{
public:
	bool testSetAndClear(const BitFlags &mustBeSet, const BitFlags &mustBeClear) const;

private:
	UnsignedInt m_words[6];
};
extern "C" const BitFlags<116> __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B");
#define KINDOFMASK_NONE __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B")

class ThingTemplate
{
public:
	bool isEquivalentTo(const ThingTemplate *that) const;
	const AsciiString &getName() const { return m_nameString; }
	const Rva00132A20ThingMask &getKindOf() const { return m_kindof; }

private:
	unsigned char m_pad00[0x20];
	AsciiString m_nameString;						// +0x20
	unsigned char m_pad24[0xc8 - 0x24];
	Rva00132A20ThingMask m_kindof;					// +0xC8
};

// The temporary uses the matched ??0Gen00043699 constructor but its destructor
// is the matched ??1S4Elem0039EBE0 body, as in AttributeBitQuery0039EF60.cpp.
class S4Elem0039EBE0
{
public:
	~S4Elem0039EBE0();
};

typedef _STL::vector<const ThingTemplate *> ThingTemplateVector;
// The filter's vectors are only read here; their lifetime belongs to the
// matched constructor and destructor bodies, so this view holds raw storage.
struct TemplateVectorView
{
	const ThingTemplateVector &get() const { return *(const ThingTemplateVector *)this; }
	const ThingTemplate **m_start, **m_finish, **m_endOfStorage;
};

class Gen00043699 : public S4Elem0039EBE0
{
public:
	Gen00043699();

	const ThingTemplateVector &getInclusionNames() const { return m_inclusionNames.get(); }
	const ThingTemplateVector &getExclusionNames() const { return m_exclusionNames.get(); }
	const ThingTemplateVector &getInclusionTemplates() const { return m_inclusionTemplates.get(); }
	const ThingTemplateVector &getExclusionTemplates() const { return m_exclusionTemplates.get(); }

	unsigned char m_pad00[0x18];
	TemplateVectorView m_inclusionNames;			// +0x18
	TemplateVectorView m_exclusionNames;			// +0x24
	TemplateVectorView m_inclusionTemplates;		// +0x30
	TemplateVectorView m_exclusionTemplates;		// +0x3C
	Rva00132A20ThingMask m_requiredKindOf;			// +0x48
	Rva00132A20ThingMask m_forbiddenKindOf;			// +0x60
	Int m_kindOfRule;								// +0x78
	Int m_relationship;								// +0x7C
	unsigned char m_pad80[4];
	Int m_useCount;									// +0x84
};

struct BfmeAttributePool
{
	Gen00043699 *start, *finish, *end;
};

// Rva00C6B2C0PoolInitialization.cpp owns the 12-byte pool cell at VA 012F1000.
struct Rva00EF1000Storage;
extern Rva00EF1000Storage Rva00EF1000Global;
#define TheBfmeAttributePool (reinterpret_cast<BfmeAttributePool &>(Rva00EF1000Global))

unsigned bfmeInternAttributeEntry(Gen00043699 *entry);

class Rva0039F0A0
{
public:
	bool accepts(const void *thing, Player *player, Player *context);

private:
	Int m_index;
};

// ?accepts@Rva0039F0A0@@QAE_NPBXPAVPlayer@@1@Z
bool Rva0039F0A0::accepts(const void *thing, Player *player, Player *context)
{
	const ThingTemplate *thingTemplate = (const ThingTemplate *)thing;
	if (!thingTemplate)
		return false;
	if (m_index >= TheBfmeAttributePool.finish - TheBfmeAttributePool.start)
		return false;
	if (m_index == -1)
		m_index = bfmeInternAttributeEntry(&Gen00043699());
	Gen00043699 *data = &TheBfmeAttributePool.start[m_index];

	if (data->m_relationship)
	{
		if (player == 0 || context == 0)
			return false;
		switch (context->getRelationship(player->getDefaultTeam()))
		{
		case ALLIES:
			if (!(data->m_relationship & 1))
				return false;
			break;
		case ENEMIES:
			if (!(data->m_relationship & 2))
				return false;
			break;
		case NEUTRAL:
			if (!(data->m_relationship & 4))
				return false;
			break;
		default:
			return false;
		}
	}

	const StringBase<char> &name = thingTemplate->getName();
	{
		Int count = data->getInclusionNames().size();
		for (Int i = 0; i < count; ++i)
			if (name.compare(data->getInclusionNames()[i]->getName()) == 0)
				return true;
	}
	{
		Int count = data->getExclusionNames().size();
		for (Int i = 0; i < count; ++i)
			if (reinterpret_cast<const Rva0039F0A0Name &>(name).compareName(
				reinterpret_cast<const Rva0039F0A0Name &>(data->getExclusionNames()[i]->getName())) == 0)
				return false;
	}
	{
		Int count = data->getInclusionTemplates().size();
		for (Int i = 0; i < count; ++i)
			if (thingTemplate->isEquivalentTo(data->getInclusionTemplates()[i]))
				return true;
	}
	{
		Int count = data->getExclusionTemplates().size();
		for (Int i = 0; i < count; ++i)
			if (thingTemplate->isEquivalentTo(data->getExclusionTemplates()[i]))
				return false;
	}

	if (data->m_forbiddenKindOf.any() && thingTemplate->getKindOf().rva00132a20(data->m_forbiddenKindOf))
		return false;

	switch (data->m_kindOfRule)
	{
	case 2:		// any of the required bits
		if (data->m_requiredKindOf.any() && thingTemplate->getKindOf().rva00132a20(data->m_requiredKindOf))
			return true;
		break;
	case 1:		// all of the required bits
		if (data->m_requiredKindOf.any() &&
			reinterpret_cast<const BitFlags<116> &>(thingTemplate->getKindOf()).testSetAndClear(
				reinterpret_cast<const BitFlags<116> &>(data->m_requiredKindOf), KINDOFMASK_NONE))
			return true;
		break;
	case 0:
		data->m_kindOfRule = 3;
		break;
	}
	bool result = data->m_kindOfRule == 3;
	return result;
}

// Both names are the datum at 0x012ED8B8.
#pragma comment(linker, "/alternatename:?KINDOFMASK_NONE@@3V?$BitFlags@$0HE@@@B=?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B")
