// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

class DisplayString;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?forward@Rva005A4410VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva005A45C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?rva005A5650LoadMouseIni@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?createStreamMessages@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setPosition@Mouse@@UAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?copy@Rva005A4660@@QBEXPAI0@Z" )() throw( ... );
extern "C" void __identifier( "?setMouseLimits@Mouse@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5600Ret8@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5610Ret16@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva005A5620Ret4@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setRedrawMode@Mouse@@UAEXW4RedrawMode@1@@Z" )() throw( ... );
extern "C" void __identifier( "?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ" )() throw( ... );
extern "C" void __identifier( "?clearTooltipIfHidden@Rva005A4BF0Mouse@@QAEXEPAE@Z" )() throw( ... );

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	char m_body[4];
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
	virtual void subsystemInterfaceSlot10() = 0;
	virtual void subsystemInterfaceSlot11() = 0;
	virtual void subsystemInterfaceSlot12() = 0;
	virtual void subsystemInterfaceSlot13() = 0;
	virtual void subsystemInterfaceSlot14() = 0;
	virtual void subsystemInterfaceSlot15() = 0;
	virtual void subsystemInterfaceSlot16() = 0;
	virtual void subsystemInterfaceSlot17() = 0;
	virtual void subsystemInterfaceSlot18() = 0;
	virtual void subsystemInterfaceSlot19() = 0;
	virtual void subsystemInterfaceSlot20() = 0;
	virtual void subsystemInterfaceSlot21() = 0;
	virtual void subsystemInterfaceSlot22() = 0;
	virtual void subsystemInterfaceSlot23() = 0;
	virtual void subsystemInterfaceSlot24() = 0;
};

// StringBase<char>::releaseBuffer (0x00887940): retail inlines ~AsciiString
// at every scope exit and calls it directly, never the 0x0005EE90 stub.
template <class T> class StringBase
{
	void releaseBuffer(void);
	friend class AsciiString;
	friend class UnicodeString;
};

class AsciiString
{
public:
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

private:
	char m_body[4];
};

class UnicodeString
{
public:
	~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

private:
	char m_body[4];
};

class CursorInfo
{
public:
	~CursorInfo();

private:
	char m_body[0x54];
};

class DisplayStringManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void freeDisplayString(DisplayString *string);
};

extern DisplayStringManager *TheDisplayStringManager;

class Mouse : public SubsystemInterface
{
public:
	virtual ~Mouse(void);

private:
	CursorInfo m_cursorInfo[50];
	AsciiString m_tooltipFontName;
	char m_pad0[0x10fc - 0x1074];
	UnicodeString m_tooltipState;
	UnicodeString m_tooltipString;
	UnicodeString m_cursorText;
	char m_pad1[0x4dac - 0x1108];
	DisplayString *m_cursorTextDisplayString;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?init@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?forward@Rva005A4410VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?update@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?Rva005A45C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?rva005A5650LoadMouseIni@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot11, SubsystemInterface, "?createStreamMessages@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot12, SubsystemInterface, "?setPosition@Mouse@@UAEXHH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot13, SubsystemInterface, "?copy@Rva005A4660@@QBEXPAI0@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot17, SubsystemInterface, "?setMouseLimits@Mouse@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot18, SubsystemInterface, "?invoke@Rva005A5600Ret8@@QAEXHH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot19, SubsystemInterface, "?invoke@Rva005A5610Ret16@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot20, SubsystemInterface, "?invoke@Rva005A5620Ret4@@QAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot21, SubsystemInterface, "?setRedrawMode@Mouse@@UAEXW4RedrawMode@1@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot22, SubsystemInterface, "?getRedrawMode@Mouse@@UAE?AW4RedrawMode@1@XZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot23, SubsystemInterface, "?clearTooltipIfHidden@Rva005A4BF0Mouse@@QAEXEPAE@Z" )
};

Mouse::~Mouse(void)
{
	if (m_cursorTextDisplayString)
		TheDisplayStringManager->freeDisplayString(m_cursorTextDisplayString);
	m_cursorTextDisplayString = 0;
}
