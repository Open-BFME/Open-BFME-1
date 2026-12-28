#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )() throw( ... );
extern "C" void __identifier( "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )() throw( ... );
extern "C" void __identifier( "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )() throw( ... );

class Rva0057D2D0Base
{
public:
	Rva0057D2D0Base(const Rva0057D2D0Base &other);
	virtual ~Rva0057D2D0Base(void);

private:
	int m_bfmeFields[4];
public:
	BFME_TABLE_BASE
	virtual void rva0057D2D0BaseSlot01() = 0;
	virtual void rva0057D2D0BaseSlot02() = 0;
	virtual void rva0057D2D0BaseSlot03() = 0;
	virtual void rva0057D2D0BaseSlot04() = 0;
	virtual void rva0057D2D0BaseSlot05() = 0;
	virtual void rva0057D2D0BaseSlot06() = 0;
	virtual void rva0057D2D0BaseSlot07() = 0;
};

class Rva0009F820String
{
public:
	Rva0009F820String(const Rva0009F820String &other);
	~Rva0009F820String(void);

private:
	char *m_bfmeText;
};

class Gen_0057ECF0 : public Rva0057D2D0Base
{
public:
	Gen_0057ECF0(const Gen_0057ECF0 &other);
	virtual ~Gen_0057ECF0(void);

private:
	Rva0009F820String m_bfmeString;
public:
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot01, Rva0057D2D0Base, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot02, Rva0057D2D0Base, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot03, Rva0057D2D0Base, "?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot04, Rva0057D2D0Base, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot05, Rva0057D2D0Base, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot06, Rva0057D2D0Base, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( rva0057D2D0BaseSlot07, Rva0057D2D0Base, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

// ??0Gen_0057ECF0@@QAE@ABV0@@Z
Gen_0057ECF0::Gen_0057ECF0(const Gen_0057ECF0 &other) :
	Rva0057D2D0Base(other),
	m_bfmeString(other.m_bfmeString)
{
}
