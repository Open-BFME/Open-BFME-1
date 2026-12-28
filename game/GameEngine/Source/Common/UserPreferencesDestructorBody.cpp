// cl: /DNDEBUG /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NABVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);
extern "C" void __identifier("?write@UserPreferences@@UAE_NXZ")() throw(...);

class UserPreferencesMap
{
public:
	~UserPreferencesMap();

private:
	unsigned int m_tree[ 3 ];
};

class UserPreferencesFilename
{
public:
	~UserPreferencesFilename();

private:
	void *m_data;
};

// The map base around the tree: its implicit destructor is inlined on the
// normal path (the tree destructor call through ILT 0x0000B992) and emitted
// out of line for the unwind funclet 0x00BF75F0, which retail reaches through
// ILT 0x000301D9 -> the 5-byte jmp body at 0x00080800.
class UserPreferencesMap00080800
{
private:
	UserPreferencesMap m_tree;
};
class UserPreferencesBodyShim : public UserPreferencesMap00080800
{
public:
	virtual ~UserPreferencesBodyShim();

private:
	UserPreferencesFilename m_filename;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, UserPreferencesBodyShim, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, UserPreferencesBodyShim, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, UserPreferencesBodyShim, "?write@UserPreferences@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, UserPreferencesBodyShim, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, UserPreferencesBodyShim, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, UserPreferencesBodyShim, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, UserPreferencesBodyShim, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

UserPreferencesBodyShim::~UserPreferencesBodyShim()
{
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1UserPreferencesMap@@QAE@XZ=??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00080340_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00080340_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00080340_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1UserPreferencesFilename@@QAE@XZ=?releaseBuffer@?$StringBase@G@@AAEXXZ")
