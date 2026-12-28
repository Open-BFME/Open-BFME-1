// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the name-for-key lookup at retail 0x007696B0, 62 bytes.  A hit
// writes its name straight into our caller's return slot; a miss copies the
// shared default.
//
// Retail's miss path pushes 0x01336E50 and then calls StringBase<char>'s copy
// constructor (0x00887B60).  0x01336E50 is WWLib's exported
// ?TheEmptyString@AsciiString@@2V1@B (ascii_string.h:18), whose single
// definition is the const out-of-line copy in
// game/GameEngine/Source/GameLogic/Object/Update/BoneFXUpdate_initTimes.cpp,
// and 0x00887B60 is ??0?$StringBase@D@@AAE@ABV0@@Z from
// game/Libraries/Source/string/StringBase.cpp.  The old TU-local
// StringBaseNarrowBI / g_bfmeDefaultBI spellings were invented here and nothing
// defined them; the local view of the return type stays AsciiStringBI.
//
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// StringBase<char>'s constructors and destructor are private with AsciiString
// as a friend, so the local view has to reach them through AsciiString; both
// of the ctors it uses are header-inline and collapse to the StringBase call.
class AsciiStringBI : public AsciiString
{
public:
	AsciiStringBI(const AsciiStringBI &other) throw() : AsciiString(other)
	{
	}

	~AsciiStringBI(void) throw()
	{
	}
};

class BfmeThingBI
{
public:
	AsciiStringBI bfmeNameBI(void) throw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00012a7b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeNameBI@BfmeThingBI@@QAE?AVAsciiStringBI@@XZ=?j_00012a7b@@YAXXZ")
};

// Retail calls the five-byte ILT entry for 0x765b70 with this signature.
extern "C" void __identifier("?rva00765B70@W3DModelDrawModuleData@@QBEPBURva00765B70State@@ABV?$BitFlags@$0HF@@@@Z")() throw(...);
typedef BfmeThingBI * (__stdcall *BfmeLookupBICall)(int key);

// ?bfmeNameForBI@@YG?AVAsciiStringBI@@H@Z
AsciiStringBI __stdcall bfmeNameForBI(int key)
{
	BfmeThingBI *thing = reinterpret_cast<BfmeLookupBICall>(__identifier("?rva00765B70@W3DModelDrawModuleData@@QBEPBURva00765B70State@@ABV?$BitFlags@$0HF@@@@Z"))(key);

	if (thing != 0)
		return thing->bfmeNameBI();

	return (const AsciiStringBI &)AsciiString::TheEmptyString;
}
