// cl: /DNDEBUG /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_0040b9c0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0040b7d0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva006E6A80@Rva006E2540@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?init@Rva0040B5A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva006E1C50@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva006E1AE0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva006E1B30@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?copyTo@Rva006E2450Owner@@QBEXPAURva006E2450Triple@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva006E2440Field@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeStop@Gen_006E1B80@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva006E1BE0@@UBEMMMM@Z" )() throw( ... );
extern "C" void __identifier( "?rva006E1CD0@@YGMMMM@Z" )() throw( ... );
extern "C" void __identifier( "?Rva006E1AC0@@YAXXZ" )() throw( ... );

class BfmeRef006e2480
{
public:
	virtual void Delete_This(void);
	void Release_Ref(void)
	{
		if (--m_refs == 0)
			Delete_This();
	}

private:
	int m_refs;
};

// 0X012F8048 is retail's global dword (?g_get_00710fb0@@3HA, defined in
// W3DDevice/GameClient/Gen_00710fb0_Global.cpp).  Retail reloads it each
// time, so this TU reads and writes it as the pointer it holds.
extern int g_get_00710fb0;
#define g_bfmeObj006e1be0 (*reinterpret_cast<BfmeRef006e2480 **>(&g_get_00710fb0))

class BfmeA1134
{
public:
	virtual ~BfmeA1134(void);
public:
	BFME_TABLE_BASE
	virtual void bfmeA1134Slot01() = 0;
	virtual void bfmeA1134Slot02() = 0;
	virtual void bfmeA1134Slot03() = 0;
	virtual void bfmeA1134Slot04() = 0;
	virtual void bfmeA1134Slot05() = 0;
	virtual void bfmeA1134Slot06() = 0;
	virtual void bfmeA1134Slot07() = 0;
	virtual void bfmeA1134Slot08() = 0;
	virtual void bfmeA1134Slot09() = 0;
	virtual void bfmeA1134Slot10() = 0;
	virtual void bfmeA1134Slot11() = 0;
	virtual void bfmeA1134Slot12() = 0;
	virtual void bfmeA1134Slot13() = 0;
	virtual void bfmeA1134Slot14() = 0;
	virtual void bfmeA1134Slot15() = 0;
	virtual void bfmeA1134Slot16() = 0;
	virtual void bfmeA1134Slot17() = 0;
	virtual void bfmeA1134Slot18() = 0;
};

class Gen006E2310 : public BfmeA1134
{
public:
	virtual ~Gen006E2310(void);
public:
	BFME_TABLE_SLOT( bfmeA1134Slot01, BfmeA1134, "?dup_0040b9c0@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot02, BfmeA1134, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot03, BfmeA1134, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot04, BfmeA1134, "?rva0040b7d0@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot05, BfmeA1134, "?rva006E6A80@Rva006E2540@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot06, BfmeA1134, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( bfmeA1134Slot07, BfmeA1134, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot08, BfmeA1134, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeA1134Slot09, BfmeA1134, "?init@Rva0040B5A0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot10, BfmeA1134, "?has@Rva006E1C50@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot11, BfmeA1134, "?invoke@Rva006E1AE0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot12, BfmeA1134, "?invoke@Rva006E1B30@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot13, BfmeA1134, "?copyTo@Rva006E2450Owner@@QBEXPAURva006E2450Triple@@@Z" )
	BFME_TABLE_SLOT( bfmeA1134Slot14, BfmeA1134, "?get@Rva006E2440Field@@QBEMXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot15, BfmeA1134, "?bfmeStop@Gen_006E1B80@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeA1134Slot16, BfmeA1134, "?method@Rva006E1BE0@@UBEMMMM@Z" )
	BFME_TABLE_SLOT( bfmeA1134Slot17, BfmeA1134, "?rva006E1CD0@@YGMMMM@Z" )
	BFME_TABLE_SLOT( bfmeA1134Slot18, BfmeA1134, "?Rva006E1AC0@@YAXXZ" )
};

// ??1Gen006E2310@@UAE@XZ
Gen006E2310::~Gen006E2310(void)
{
	if (g_bfmeObj006e1be0)
	{
		g_bfmeObj006e1be0->Release_Ref();
		g_bfmeObj006e1be0 = 0;
	}
}
