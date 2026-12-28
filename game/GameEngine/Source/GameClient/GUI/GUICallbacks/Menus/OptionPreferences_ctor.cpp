// cl: /DNDEBUG /MD /EHsc
// readable body of ??0OptionPreferences@@QAE@XZ: game/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/OptionsMenu.cpp
// Open-BFME: OptionPreferences::OptionPreferences, retail 0x000904E0, 92 bytes.
//
// The reference's one line. Everything around it is what a constructor costs:
// the base preferences object first, then this class's vtable, then the
// leaf name built in the outgoing argument slot from the literal and handed to
// load -- called directly rather than through the vtable, which is what a
// virtual reached from a constructor comes to.

#include "../../../../../Include/Common/ScalarTypes.h"



#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?write@UserPreferences@@UAE_NXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class UserPreferences
{
public:
	UserPreferences(void);					// ILT 0x0004B19B

	virtual ~UserPreferences();
	virtual Bool load(AsciiString filename);		// ILT 0x00014308
	virtual Bool write(void);

private:
	char m_bfme_body[0x20];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot03, UserPreferences, "?write@UserPreferences@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, UserPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, UserPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, UserPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, UserPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class OptionPreferences : public UserPreferences
{
public:
	OptionPreferences(void);

	// Retail's ??1OptionPreferences@@UAE@XZ is the 11-byte complete-object body
	// (OptionPreferences vtable store + tail jump into the matched
	// UserPreferences dtor 0x3F25B), reproduced in OptionsMenu.cpp. Left
	// implicit this TU emits a 5-byte tail call with no vtable store, which is
	// not retail's; a user-declared empty body emits retail's shape.
	virtual ~OptionPreferences() {}
};

OptionPreferences::OptionPreferences( void )
{
	// note, the superclass will put this in the right dir automatically, this is just a leaf name
	load("Options.ini");
}
