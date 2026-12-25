class BfmeTarget78E
{
public:
	void doUpdate(void *p);
};

class BfmeFinder78E
{
public:
	BfmeTarget78E* findTarget();
};

struct BfmeThing78E
{
	void doAction();
};

void BfmeThing78E::doAction()
{
	BfmeFinder78E *finder = *(BfmeFinder78E**)((char*)this - 8);
	char *ptr = *(char**)((char*)this - 0xc);
	BfmeTarget78E *target = finder->findTarget();
	if (target)
		target->doUpdate(ptr + 0x78);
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

class AsciiString
{
	char m_data[4];
};

class CommandButton
{
public:
	char m_pad[0x10];
	int m_command;
};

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

class GameLogic
{
};

class GameLogicFindControlBarOverrideILT
{
public:
	bool find(const AsciiString &name, int slot, const CommandButton *&button) const;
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

class BfmeMgr412
{
public:
	BfmeObj412* lookup(void *p);
};

class ControlBar;

extern ControlBar *TheControlBar;

void BfmeObj412::call(void *b, void *c)
{
	for (int i = 0; i < 20; ++i)
	{
		const CommandButton *button;
		if (!TheGameLogic || !((const GameLogicFindControlBarOverrideILT *)TheGameLogic)->find(m_name, i, button))
			button = m_button[i];
		if (button)
		{
			switch (button->m_command)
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
	BfmeObj412 *obj = ((BfmeMgr412 *)TheControlBar)->lookup(a + 0x70);
	if (obj)
		obj->call(b, c);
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
