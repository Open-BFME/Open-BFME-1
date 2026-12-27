// Release path: drop from a tracker, clear the holder slot, then tail-release.

class BfmeObj4310;

class BfmeNodeVMU
{
public:
	void *m_bfmePayload;
	BfmeNodeVMU *m_bfmeNext;
};

class BfmeListVMU
{
public:
	void bfmeEraseVMU(BfmeNodeVMU **it);
	BfmeNodeVMU *m_bfmeHead;
};

class BfmeTracker4310 : public BfmeListVMU
{
public:
	__declspec(noinline) void bfmeDrop(BfmeObj4310 *obj);
};

// retail global 0x013377D8 (see game/GameEngine/Source/Common/BfmePicker1284.cpp);
// this TU sees the object through the members it touches.
struct BfmePickWorld1284
{
	char m_bfmePad[0x126c];
	BfmeObj4310 *m_bfmeCurrent;				// +0x126c
};

extern "C" BfmeTracker4310 *__identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A");
#define g_bfmeTracker4310 __identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A")			// retail 0x013377F8
extern BfmePickWorld1284 *g_bfmeHolderBU;			// retail 0x013377D8

class BfmeNodeEA;
void __cdecl bfmeUnlink(BfmeNodeEA *node);			// retail 0x008BD280

class BfmeObj4310
{
public:
	virtual void destroy(void);
	virtual void release(void);
	void bfmeCleanup(int mode);				// retail 0x008C3F10

	void bfmeDrop(void);

	unsigned int m_bfmeFlags;				// +0x04
	int m_bfmeGap[22];					// +0x08
	unsigned int m_bfmeState;				// +0x60
};

// ?bfmeDrop@BfmeTracker4310@@QAEXPAVBfmeObj4310@@@Z
void BfmeTracker4310::bfmeDrop(BfmeObj4310 *obj)
{
	BfmeNodeVMU *node = m_bfmeHead;
	while (node != 0)
	{
		if (*(BfmeObj4310 **)((char *)node->m_bfmePayload + 8) == obj)
		{
			BfmeNodeVMU *erase = node;
			bfmeEraseVMU(&erase);
			return;
		}
		node = node->m_bfmeNext;
	}
}

// ?bfmeDrop@BfmeObj4310@@QAEXXZ
void BfmeObj4310::bfmeDrop(void)
{
	g_bfmeTracker4310->bfmeDrop(this);

	if (g_bfmeHolderBU->m_bfmeCurrent == this)
	{
		g_bfmeHolderBU->m_bfmeCurrent->release();
		g_bfmeHolderBU->m_bfmeCurrent = 0;
	}

	bfmeCleanup(1);

	unsigned packed = *(unsigned short *)((char *)this + 6) & 0xfff;

	if (packed > 1)
	{
		bfmeUnlink((BfmeNodeEA *)this);

		if ((m_bfmeState & 0xC0000) == 0)
			m_bfmeFlags &= 0xFFFF7FFF;
	}

	release();
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?g_bfmeTracker4310@@3PAVBfmeTracker4310@@A=?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A")
#pragma comment(linker, "/alternatename:?bfmeCleanup@BfmeObj4310@@QAEXH@Z=?cleanup@Rva008C3F10Value@@QAEXD@Z")
