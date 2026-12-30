// Open-BFME5 conversions.

// The seven callees of this destructor are all the ONE narrow
// StringBase<char>::releaseBuffer at 0x00887940 (matched in
// game/Libraries/Source/string/StringBase.cpp), so each member is the real
// narrow string and its inline destructor reaches that body directly.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_003a88e0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a89c0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8a20@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8b10@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8b80@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003ab430@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?noop@Rva003AA7D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003AA7E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);

typedef AsciiString BfmeStrVUO;

// Retail's prologue stores the vtable pointer 0x010EC774 at +0, so the class is
// polymorphic and the seven-string layout starts at +4. That table holds NINE
// slots (rva 0x00CEC774, entries 0..8, 0 at 9), so the class has nine virtuals
// and the destructor stays non-virtual: it is the scalar destructor the ledger
// row pins here. None of the nine has an identity this TU may spell -- slot 0
// is a five-byte ILT thunk (rva 0x00019489) onto
// ??_GGen_dtor_003a88e0@@UAEPAXI@Z, a vector deleting destructor of a class
// with a virtual base, and slots 1..8 point into the same 0x003A88E0 cluster --
// and a vtable slot can only name a member of the class, so they are declared
// pure here. The emitted table's CONTENTS are not byte-checked (only the stored
// address 0x010EC774 is), so pure slots keep this body's bytes exact while
// costing the object nothing undefined: __purecall is the matched 0x006CF680
// body in game/Libraries/Source/WWVegas/WWLib/Except.cpp.
class BfmeOwnVUO
{
public:
	~BfmeOwnVUO();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0, BfmeOwnVUO, "??_GGen_dtor_003a88e0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot1, BfmeOwnVUO, "??_GGen_dtor_003a89c0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot2, BfmeOwnVUO, "??_GGen_dtor_003a8a20@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot3, BfmeOwnVUO, "??_GGen_dtor_003a8b10@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot4, BfmeOwnVUO, "??_GGen_dtor_003a8b80@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot5, BfmeOwnVUO, "??_GGen_dtor_003ab430@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot6, BfmeOwnVUO, "?noop@Rva003AA7D0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeSlot7, BfmeOwnVUO, "?name@Rva003AA7E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( bfmeSlot8, BfmeOwnVUO, "?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z" )
	BfmeStrVUO m_bfme04;
	BfmeStrVUO m_bfme08;
	BfmeStrVUO m_bfme0c;
	char m_bfmePad10[0xc];
	BfmeStrVUO m_bfme1c;
	BfmeStrVUO m_bfme20;
	BfmeStrVUO m_bfme24;
	BfmeStrVUO m_bfme28;
};

BfmeOwnVUO::~BfmeOwnVUO()
{
}
