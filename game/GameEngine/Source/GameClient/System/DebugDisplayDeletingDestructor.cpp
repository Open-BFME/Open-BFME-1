// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
//
// Open-BFME: DebugDisplay scalar-deleting destructor at retail RVA
// 0x005BD250 (30 bytes).  The exact constructor at 0x005BD1C0 installs the
// DebugDisplay vtable at 0x0110F8D4; slot zero is ILT 0x00005155, whose jump
// reaches this wrapper.  Its complete destructor is the 7-byte body at
// 0x005BD280, which reseats the DebugDisplayInterface vtable at 0x0110F898.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z")() throw(...);
extern "C" void __identifier("?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd0d0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva005BD0E0Field@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005bd0f0@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd100@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd110@@QAEXH@Z")() throw(...);

class DebugDisplayInterface
{
public:
	BFME_TABLE_BASE
	virtual ~DebugDisplayInterface() {}
	virtual void ddSlot01() = 0;
	virtual void ddSlot02() = 0;
	virtual void setCursorPos(int x, int y) = 0;
	virtual int  getCursorXPos(void) = 0;
	virtual int  getCursorYPos(void) = 0;
	virtual void ddSlot06() = 0;
	virtual void ddSlot07() = 0;
	virtual void ddSlot08() = 0;
	virtual void ddSlot09() = 0;
	virtual void ddSlot10() = 0;
	virtual void reset(void) = 0;
};

class DebugDisplay : public DebugDisplayInterface
{
public:
	virtual ~DebugDisplay() {}
	BFME_TABLE_SLOT(ddSlot01, DebugDisplayInterface, "?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z")
	BFME_TABLE_SLOT(ddSlot02, DebugDisplayInterface, "?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z")
	virtual void setCursorPos(int x, int y);
	virtual int  getCursorXPos(void);
	virtual int  getCursorYPos(void);
	BFME_TABLE_SLOT(ddSlot06, DebugDisplayInterface, "?m@Gen_005bd0d0@@QAEHXZ")
	BFME_TABLE_SLOT(ddSlot07, DebugDisplayInterface, "?get@Rva005BD0E0Field@@QBEIXZ")
	BFME_TABLE_SLOT(ddSlot08, DebugDisplayInterface, "?m@Gen_005bd0f0@@QAEXH@Z")
	BFME_TABLE_SLOT(ddSlot09, DebugDisplayInterface, "?m@Gen_005bd100@@QAEXH@Z")
	BFME_TABLE_SLOT(ddSlot10, DebugDisplayInterface, "?m@Gen_005bd110@@QAEXH@Z")
	virtual void reset(void);

protected:
	virtual void drawText(int x, int y, char *text) = 0;
};

// Derive a concrete helper so DebugDisplay keeps __purecall in slot 12 of ??_7DebugDisplay@@6B@
// while still emitting the vftable and ??_GDebugDisplay@@UAEPAXI@Z without a second default ctor.
struct DebugDisplayConcrete : public DebugDisplay
{
	DebugDisplayConcrete(const DebugDisplay &that) : DebugDisplay(that) {}
	void drawText(int, int, char *) {}
};

void forceDebugDisplayDeletingDestructor(const DebugDisplay &that)
{
	DebugDisplayConcrete value(that);
}
