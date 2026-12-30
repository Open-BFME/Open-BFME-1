// cl: /DNDEBUG /MD /EHsc

// FILE: LivingWorldCampaign.cpp ///////////////////////////////////////////////
//
// The LivingWorldCampaign record: its constructor from a name (retail
// 0x003AA750), destructor (0x003AA7F0) and the post-parse indexMissions pass
// (0x003A73C0). BFME-only; the INI side lives in INI/INILivingWorldCampaign.cpp,
// which builds the record from the block name, runs indexMissions and hands it
// to the manager.
//
// The member at +0x0C is an STLport vector of 0xDC-byte missions. The
// destructor tears it down through the ILT thunk 0x00037A4C, whose body
// 0x003A9860 the ledger already owns as _STL::vector<Gen003A9860>'s destructor
// (R5VectorDtorEHFramedPolymorphic.cpp, element 0xDC), and indexMissions walks
// it in steps of exactly 0xDC: its divide magic 0x094F2095 with a shift of
// three is 2^35 over 220. That thunk is pinned under the address-derived name
// Rva003A9860 in targets/game/reverse/symbols.csv, so the vector stand-in keeps that name
// here -- spelled as the real vector, the destructor call would resolve to the
// body instead of the thunk retail calls through.
//
// The word at +0x08 is in the initialiser list rather than the body: assigned
// in the body it would land after the vector's member construction, and retail
// stores it before. That construction throws nothing, so the frame's only
// unwind state is the one covering the name.
//
// The destructor is not virtual: the pin spells it QAE, so the base's cannot
// be virtual either, and what makes the base polymorphic is an ordinary
// virtual member. Declaring the base destructor virtual gives UAE and the
// symbol is then not found at all.
//
// indexMissions starts at the last mission and moves to the first one whose
// flag at +0xD8 is set. The length is recomputed on every trip rather than
// hoisted, so it is read from the members each time.
//
///////////////////////////////////////////////////////////////////////////////

#include "../../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
// Retail's AsciiString derives from StringBase<char>: its own copy ctor is the
// forwarder at 0x0005EE50 and it holds nothing of its own, so a caller that
// copies a string encodes the base body at 0x00887B60 directly. The delegation
// has to be visible here for this TU to encode the same call.
template <typename T>
class StringBase
{
	friend class AsciiString;

private:
	StringBase(const StringBase<T> &src);

	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	Header *m_data;
private:
	void releaseBuffer(void);
};

class AsciiString
{
public:
	// Retail inlines this forwarder, so the call site encodes
	// StringBase<char>'s copy ctor at 0x00887B60 directly.
	AsciiString(const AsciiString &other)			// retail 0x00887B60
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&other);
	}
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

private:
	char *m_data;
};

// One campaign mission; only the flag indexMissions reads is modelled.
class BfmeMission
{
public:
	char m_head[0xD8];
	bool m_chosen;						// +0xD8
	char m_tail[0xDC - 0xD9];
};

// _STL::vector<BfmeMission>, under the name its destructor is pinned by.
class Rva003A9860
{
public:
	Rva003A9860() { m_start = 0; }
	Rva003A9860(const Rva003A9860 &other);
	~Rva003A9860();						// ILT 0x00037A4C

	Int size(void) const { return m_finish - m_start; }

	BfmeMission *m_start;					// +0x00
	BfmeMission *m_finish;					// +0x04
	BfmeMission *m_endOfStorage;				// +0x08
};

// Copy constructor 0x003B6950 and destructor 0x003A9860, through their ILT entries.
#pragma comment(linker, "/alternatename:??0Rva003A9860@@QAE@ABV0@@Z=?j_00039fcc@@YAXXZ")
#pragma comment(linker, "/alternatename:??1Rva003A9860@@QAE@XZ=?j_00037a4c@@YAXXZ")

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003ab430@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?noop@Rva003AA7D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003AA7E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);

// Retail Snapshot table 0x01073744: slot 0 -> 0x0005C550 (?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z),
// slots 1..3 -> __purecall.
class BfmeLivingWorldCampaignBase
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0, BfmeLivingWorldCampaignBase, "?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z" )
	virtual void bfmeSlot1(void) = 0;
	virtual void bfmeSlot2(void) = 0;
	virtual void bfmeSlot3(void) = 0;
	~BfmeLivingWorldCampaignBase() {}
};

// Retail LivingWorldCampaign table 0x010EC788: 0x003AB430, 0x003AA7D0, 0x003AA7E0, 0x003A6540.
class LivingWorldCampaign : public BfmeLivingWorldCampaignBase
{
public:
	BFME_TABLE_SLOT( bfmeSlot0, BfmeLivingWorldCampaignBase, "??_GGen_dtor_003ab430@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot1, BfmeLivingWorldCampaignBase, "?noop@Rva003AA7D0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeSlot2, BfmeLivingWorldCampaignBase, "?name@Rva003AA7E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( bfmeSlot3, BfmeLivingWorldCampaignBase, "?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z" )
public:
	LivingWorldCampaign(const AsciiString &name);
	LivingWorldCampaign(const LivingWorldCampaign &other);
	~LivingWorldCampaign();

	void indexMissions(void);

private:
	AsciiString m_name;					// +0x04
	Int m_field08;						// +0x08
	Rva003A9860 m_missions;					// +0x0C
	Int m_current;						// +0x18
	bool m_flag1C;						// +0x1C
};

// ??0LivingWorldCampaign@@QAE@ABVAsciiString@@@Z
LivingWorldCampaign::LivingWorldCampaign(const AsciiString &name) :
	m_name(name),
	m_field08(0)
{
	m_missions.m_finish = 0;
	m_missions.m_endOfStorage = 0;
	m_current = 0;
	m_flag1C = false;
}

// ??0LivingWorldCampaign@@QAE@ABV0@@Z
LivingWorldCampaign::LivingWorldCampaign(const LivingWorldCampaign &other) :
	m_name(other.m_name),
	m_field08(other.m_field08),
	m_missions(other.m_missions),
	m_current(other.m_current),
	m_flag1C(other.m_flag1C)
{
}

// ??1LivingWorldCampaign@@QAE@XZ
LivingWorldCampaign::~LivingWorldCampaign()
{
}

// ?indexMissions@LivingWorldCampaign@@QAEXXZ
void LivingWorldCampaign::indexMissions(void)
{
	m_current = m_missions.size() - 1;

	for (UnsignedInt i = 0; i < (UnsignedInt)m_missions.size(); ++i)
	{
		if (m_missions.m_start[i].m_chosen)
		{
			m_current = i;
			return;
		}
	}
}
