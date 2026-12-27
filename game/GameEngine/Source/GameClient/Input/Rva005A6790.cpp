// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
// stlport
#include "PreRTS.h"

extern "C" void __identifier("?bfmeGo977C@BfmeC977@@QAEDXZ")();

// The manager singleton the 0x00579160 check runs against lives at retail VA
// 0x012F19E8, the one WindowManager* slot GameClient/GUI/WindowManager.cpp
// defines; spell it as that definition so the object links.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

class Mouse;
typedef Mouse Rva005A63D0Mouse;
extern Mouse *TheMouse;

typedef void (__fastcall *Rva005A6790Slot38Fn)(Rva005A63D0Mouse *, int, int);
struct Rva005A6790MouseVtable
{
	void *slot00;
	void *slot04;
	void *slot08;
	void *slot0c;
	void *slot10;
	void *slot14;
	void *slot18;
	void *slot1c;
	void *slot20;
	void *slot24;
	void *slot28;
	void *slot2c;
	void *slot30;
	void *slot34;
	Rva005A6790Slot38Fn setCursor;
};

struct Rva005A6790Object
{
	char m_padding[0x1ec];
	int m_value;
	int setValue(int value);
};

int Rva005A6790Object::setValue(int value)
{
	int old = m_value;
	m_value = value;
	typedef bool (__fastcall *Check)(WindowManager *);
	if (((Check)__identifier("?bfmeGo977C@BfmeC977@@QAEDXZ"))(g_rva012F19E8WindowManager))
	{
		Rva005A63D0Mouse *mouse = reinterpret_cast<Rva005A63D0Mouse *>(TheMouse);
		int cursorValue = m_value;
		Rva005A6790MouseVtable *vtable =
			*(Rva005A6790MouseVtable **)mouse;
		vtable->setCursor(mouse, cursorValue, cursorValue);
	}
	return old;
}
