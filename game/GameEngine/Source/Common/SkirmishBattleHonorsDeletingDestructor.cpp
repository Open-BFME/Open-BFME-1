// cl: /DNDEBUG /MD /EHsc
// stlport
//
// Open-BFME5: SkirmishBattleHonors scalar-deleting destructor at retail
// 0x0009C1F0 (30 bytes).  The constructor-installed vtable 0x01080460 and
// matched complete destructor at 0x0009C1E0 establish the identity.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

class AsciiString;
class UnicodeString;

// Vtable 0x01080460: deleting destructor, load(UnicodeString) 0x000ACD50,
// load(AsciiString) 0x000A9230 and write 0x0009EA10. MSVC lays adjacent
// overloads out in reverse order.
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

class SkirmishBattleHonors : public UserPreferences
{
public:
	virtual ~SkirmishBattleHonors();
	virtual bool write();
};

void forceSkirmishBattleHonorsDeletingDestructor()
{
	SkirmishBattleHonors value;
}
