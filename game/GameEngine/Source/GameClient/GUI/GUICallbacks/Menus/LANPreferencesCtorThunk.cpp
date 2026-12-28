// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// LANPreferences::LANPreferences, retail RVA 0x00086480 (92 bytes).
// The reference constructor supplies only the leaf preference filename; the
// superclass puts it in the per-user directory through UserPreferences::load.

#include "../../../../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

class UnicodeString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class UserPreferences
{
public:
	UserPreferences(void);                    // ILT 0x0004B19B

	virtual ~UserPreferences();
	// Retail's table 0x0107C6F8 holds 0x000ACD50, 0x000A9230, 0x000A9F60 after
	// the deleting destructor; the compiler lays the overloads out last to first.
	virtual Bool load(AsciiString filename);  // ILT 0x00014308
	virtual Bool load(const UnicodeString &filename);  // ILT 0x00021AD5
	virtual Bool write(void);  // ILT 0x00030495

private:
	char m_bfme_body[0x20];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot04, UserPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, UserPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, UserPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, UserPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

class LANPreferences : public UserPreferences
{
public:
	LANPreferences(void);
	// Retail 0x00086320 stores the table again, so the destructor is written out.
	virtual ~LANPreferences() {}
};

// ??0LANPreferences@@
LANPreferences::LANPreferences(void)
{
	load("Network.ini");
}
