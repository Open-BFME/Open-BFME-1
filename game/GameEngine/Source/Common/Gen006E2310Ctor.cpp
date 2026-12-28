// ??0Gen006E2310@@QAE@XZ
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

class BfmeA1134
{
public:
	BfmeA1134( void );
	virtual ~BfmeA1134( void );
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

class BfmeB1137
{
public:
	BfmeB1137( void );
	char m_storage[0xe8];
};

// The patcher resolves this DIR32 to BFME's process-global slot.  Keeping the
// TU-local volatile view gives MSVC 7.1 the retail EH/store order.
static BfmeB1137 * volatile g_bfmeObj006e1be0;

class Gen006E2310 : public BfmeA1134
{
public:
	Gen006E2310( void );
	virtual ~Gen006E2310( void );

private:
	unsigned char m_unmodelled[0xa8];
	volatile int m_ac;
	volatile int m_b0;
	volatile int m_b4;
	volatile char m_b8;
	unsigned char m_pad_b9[3];
	volatile int m_bc;
	volatile int m_c0;
	volatile int m_c4;
	volatile int m_c8;
	volatile int m_cc;
	volatile int m_d0;
	volatile int m_d4;
	volatile int m_d8;
	volatile int m_dc;
	volatile int m_e0;
	volatile int m_e4;
	volatile int m_e8;
	volatile int m_ec;
	volatile int m_f0;
	volatile int m_f4;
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

Gen006E2310::Gen006E2310( void )
{
	g_bfmeObj006e1be0 = new BfmeB1137;
	m_ac = 0;
	m_b0 = 0;
	m_b8 = 0;
	m_bc = 0;
	m_c0 = 0;
	m_b4 = 0xff;
	m_c4 = 0;
	m_c8 = 0;
	m_cc = 0;
	m_d0 = 0;
	m_d4 = 0;
	m_d8 = 0;
	m_dc = 0;
	m_e0 = 0;
	m_e4 = 0;
	m_ec = 0;
	m_f0 = 0;
	m_f4 = 0;
	m_e8 = 0x555555;
}
