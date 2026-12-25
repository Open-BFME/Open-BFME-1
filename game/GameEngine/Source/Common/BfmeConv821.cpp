// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /EHsc /Iinputs/vendor/stlport /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/controlbarvtables /Iinputs/reference/shims/controlbarlayout /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#include "PreRTS.h"
#include "GameLogic/Object.h"
#include "GameClient/ControlBar.h"

class BfmeThingEZC
{
public:
	void eraseMaps(void *key);
};

struct BfmeThing78E
{
	void doAction();
};

void BfmeThing78E::doAction()
{
	Object *object = *reinterpret_cast<Object **>(reinterpret_cast<char *>(this) - 8);
	char *ptr = *(char**)((char*)this - 0xc);
	Player *target = object->getControllingPlayer();
	if (target)
		reinterpret_cast<BfmeThingEZC *>(target)->eraseMaps(ptr + 0x78);
}

class BfmeThingCEE
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void vfn6(void *a, void *b);
	void doCall(void *a, char *b);
};

void BfmeThingCEE::doCall(void *a, char *b)
{
	if (b && a)
		vfn6(a, b + 0x38);
}

// The thunk at 0x00017A12 reaches the matched ThingTemplate row 0x00144DC0.
class AssetList;
class ThingTemplate
{
public:
	void rva00144DC0(AssetList &assets, void *context);
};

class BfmeCommandButtonDispatchILT;

class BfmeCommandButtonResolveILT
{
public:
	BfmeCommandButtonDispatchILT *resolve();
};

class GameLogic;

class Rva00002509Thunk
{
public:
	bool forward(const AsciiString &name, int slot, const CommandButton *&button) const;
};

extern GameLogic *TheGameLogic;

class BfmeObj412
{
public:
	void call(void *b, void *c);

private:
	char m_pad[0xc];
	AsciiString m_name;
	const CommandButton *m_button[20];
};

extern ControlBar *TheControlBar;

void BfmeObj412::call(void *b, void *c)
{
	for (int i = 0; i < 20; ++i)
	{
		const CommandButton *button;
		if (!TheGameLogic || !((const Rva00002509Thunk *)TheGameLogic)->forward(m_name, i, button))
			button = m_button[i];
		if (button)
		{
			switch (button->getCommandType())
			{
			case 1:
			case 3:
			{
				BfmeCommandButtonDispatchILT *target =
					((BfmeCommandButtonResolveILT *)button)->resolve();
				if (target)
					reinterpret_cast<ThingTemplate *>(target)->rva00144DC0(*static_cast<AssetList *>(b), c);
				break;
			}
			default:
				break;
			}
		}
	}
}

void __cdecl bfmeHelper412(char *a, void *b, void *c)
{
	const AsciiString &name = *reinterpret_cast<const AsciiString *>(a + 0x70);
	const CommandSet *set = TheControlBar->findCommandSet(name);
	// The matched callback at 0x49C5F0 takes a non-const receiver but only
	// reads the command set's name and button slots.
	if (set)
		reinterpret_cast<BfmeObj412 *>(const_cast<CommandSet *>(set))->call(b, c);
}

class BfmeSubVfn46D
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void vfn8(int val);
	virtual void vfn9();
};

struct BfmeSubE8_46D
{
	unsigned char pad[0x81];
	char m_flag81;
};

struct BfmeThing46D
{
	unsigned char pad[4];
	char m_flag4;
	void doAction();
};

void BfmeThing46D::doAction()
{
	BfmeSubE8_46D *subE8 = *(BfmeSubE8_46D**)((char*)this - 0x18);
	if (subE8->m_flag81) {
		BfmeSubVfn46D *sub = (BfmeSubVfn46D*)((char*)this - 0xc);
		sub->vfn9();
		sub->vfn8(1);
	}
	m_flag4 = 1;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?doUpdate@BfmeTarget78E@@QAEXPAX@Z=?eraseMaps@BfmeThingEZC@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?findTarget@BfmeFinder78E@@QAEPAVBfmeTarget78E@@XZ=?getControllingPlayer@Object@@QBEPAVPlayer@@XZ")
#pragma comment(linker, "/alternatename:?find@GameLogicFindControlBarOverrideILT@@QBE_NABVAsciiString@@HAAPBVCommandButton@@@Z=?findControlBarOverride@GameLogic@@QBE_NABVAsciiString@@HAAPBVCommandButton@@@Z")
#pragma comment(linker, "/alternatename:?lookup@BfmeMgr412@@QAEPAVBfmeObj412@@PAX@Z=?findCommandSet@ControlBar@@QAEPBVCommandSet@@ABVAsciiString@@@Z")
