// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
// ??0BfmeThingSI@@QAE@XZ
// Derived from Mouse: base ctor, then vptr, 0x1000-byte clear at +0x4E14,
// three dwords, a 0x640-byte global fill, then +0x5E20/+0x5E24.

#include <string.h>

#pragma intrinsic(memset)

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@Win32Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?forward@Rva005A4410VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva005A45C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?rva005A5650LoadMouseIni@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?initCursorResources@Win32Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?createStreamMessages@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setPosition@DirectInputMouse@@UAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?copy@Rva005A4660@@QBEXPAI0@Z" )() throw( ... );
extern "C" void __identifier( "?setCursor@Win32Mouse@@UAEXW4MouseCursor@Mouse@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva006BC200Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva006BC210Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?setMouseLimits@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5600Ret8@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5610Ret16@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5620Ret4@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setRedrawMode@Mouse@@UAEXW4RedrawMode@1@@Z" )() throw( ... );
extern "C" void __identifier( "?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoCDD@BfmeThingCDD@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmePushGD@BfmeRingGD@@QAEDPAXH@Z" )() throw( ... );

class Mouse
{
public:
	Mouse();
	virtual ~Mouse();

private:
	char m_pad[0x4E14 - 4];
public:
	BFME_TABLE_BASE
	virtual void mouseSlot01() = 0;
	virtual void mouseSlot02() = 0;
	virtual void mouseSlot03() = 0;
	virtual void mouseSlot04() = 0;
	virtual void mouseSlot05() = 0;
	virtual void mouseSlot06() = 0;
	virtual void mouseSlot07() = 0;
	virtual void mouseSlot08() = 0;
	virtual void mouseSlot09() = 0;
	virtual void mouseSlot10() = 0;
	virtual void mouseSlot11() = 0;
	virtual void mouseSlot12() = 0;
	virtual void mouseSlot13() = 0;
	virtual void mouseSlot14() = 0;
	virtual void mouseSlot15() = 0;
	virtual void mouseSlot16() = 0;
	virtual void mouseSlot17() = 0;
	virtual void mouseSlot18() = 0;
	virtual void mouseSlot19() = 0;
	virtual void mouseSlot20() = 0;
	virtual void mouseSlot21() = 0;
	virtual void mouseSlot22() = 0;
	virtual void mouseSlot23() = 0;
	virtual void mouseSlot24() = 0;
};

extern "C" int __identifier("?cursorResources@@3PAY07PAXA")[0x190];
#define g_bfmeSITable __identifier("?cursorResources@@3PAY07PAXA")

class BfmeThingSI : public Mouse
{
public:
	BfmeThingSI();

private:
	int m_buf[0x400];
	int m_a;
	int m_b;
	int m_c;
	int m_d;
	char m_e;
public:
	BFME_TABLE_SLOT( mouseSlot01, Mouse, "?init@Win32Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot02, Mouse, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( mouseSlot03, Mouse, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot04, Mouse, "?forward@Rva005A4410VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot05, Mouse, "?update@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot06, Mouse, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( mouseSlot07, Mouse, "?Rva005A45C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( mouseSlot08, Mouse, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( mouseSlot09, Mouse, "?rva005A5650LoadMouseIni@@YAXXZ" )
	BFME_TABLE_SLOT( mouseSlot10, Mouse, "?initCursorResources@Win32Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot11, Mouse, "?createStreamMessages@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot12, Mouse, "?setPosition@DirectInputMouse@@UAEXHH@Z" )
	BFME_TABLE_SLOT( mouseSlot13, Mouse, "?copy@Rva005A4660@@QBEXPAI0@Z" )
	BFME_TABLE_SLOT( mouseSlot14, Mouse, "?setCursor@Win32Mouse@@UAEXW4MouseCursor@Mouse@@@Z" )
	BFME_TABLE_SLOT( mouseSlot15, Mouse, "?Rva006BC200Noop@@YAXXZ" )
	BFME_TABLE_SLOT( mouseSlot16, Mouse, "?Rva006BC210Noop@@YAXXZ" )
	BFME_TABLE_SLOT( mouseSlot17, Mouse, "?setMouseLimits@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( mouseSlot18, Mouse, "?invoke@Rva005A5600Ret8@@QAEXHH@Z" )
	BFME_TABLE_SLOT( mouseSlot19, Mouse, "?invoke@Rva005A5610Ret16@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( mouseSlot20, Mouse, "?invoke@Rva005A5620Ret4@@QAEXH@Z" )
	BFME_TABLE_SLOT( mouseSlot21, Mouse, "?setRedrawMode@Mouse@@UAEXW4RedrawMode@1@@Z" )
	BFME_TABLE_SLOT( mouseSlot22, Mouse, "?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ" )
	BFME_TABLE_SLOT( mouseSlot23, Mouse, "?bfmeGoCDD@BfmeThingCDD@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( mouseSlot24, Mouse, "?bfmePushGD@BfmeRingGD@@QAEDPAXH@Z" )
};

BfmeThingSI::BfmeThingSI()
{
	memset(m_buf, 0, sizeof(m_buf));
	m_a = 0;
	m_b = 0;
	m_c = 0;
	memset(g_bfmeSITable, 0, sizeof(g_bfmeSITable));
	m_d = 0;
	m_e = 0;
}
