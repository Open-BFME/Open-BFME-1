// ??0UserPreferences@@QAE@ABV0@@Z
// Retail 0x0057D2D0: UserPreferences copy constructor.
// cl: /O2 /Ob1 /DNDEBUG /MD /EHsc
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <map>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?write@UserPreferences@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )() throw( ... );
extern "C" void __identifier( "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )() throw( ... );
extern "C" void __identifier( "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )() throw( ... );

class AsciiString
{
private:
	void *m_data;
};

typedef _STL::map<AsciiString, AsciiString> PreferenceMapShim;

class UnicodeString;

#include "../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }



class UserPreferences : public PreferenceMapShim
{
public:
	UserPreferences( const UserPreferences &other );
	virtual ~UserPreferences();

private:
	UnicodeString m_filename;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( userPreferencesSlot01, UserPreferences, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( userPreferencesSlot02, UserPreferences, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( userPreferencesSlot03, UserPreferences, "?write@UserPreferences@@UAE_NXZ" )
	BFME_TABLE_SLOT( userPreferencesSlot04, UserPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( userPreferencesSlot05, UserPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( userPreferencesSlot06, UserPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( userPreferencesSlot07, UserPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

UserPreferences::UserPreferences( const UserPreferences &other ) :
	PreferenceMapShim( other ),
	m_filename( other.m_filename )
{
}
