// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: LANPreferences scalar-deleting destructor at retail RVA
// 0x00086410 (30 bytes). The matched constructor at 0x00086480 installs
// vtable 0x0107C6F8, whose first slot routes here through ILT 0x00036BBF.
// This wrapper calls the pinned LANPreferences destructor through ILT
// 0x00040DB3 before conditionally invoking scalar operator delete.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

class AsciiString;
class UnicodeString;

// Slots of the retail table 0x0107C6F8; the overloads are laid out last to first.
class UserPreferences
{
public:
	UserPreferences();
	virtual ~UserPreferences();
	virtual bool load(AsciiString filename);
	virtual bool load(const UnicodeString &filename);
	virtual bool write();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot04, UserPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, UserPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, UserPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, UserPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

class LANPreferences : public UserPreferences
{
public:
	// The real constructor 0x00086480 is in LANPreferencesCtorThunk.cpp; this one
	// only makes the compiler emit the table and the deleting destructor.
	LANPreferences(int);
	virtual ~LANPreferences();
};

// ??0LANPreferences@@QAE@H@Z absent-from-retail
LANPreferences::LANPreferences(int) {}

void forceLANPreferencesDeletingDestructor()
{
	LANPreferences value(0);
}
