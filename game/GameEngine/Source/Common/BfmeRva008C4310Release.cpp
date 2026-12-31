// Release path: drop from a tracker, clear the holder slot, then tail-release.

class AptCIH;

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
	__declspec(noinline) void bfmeDrop(AptCIH *obj);
};

// retail global 0x013377D8 (see game/GameEngine/Source/Common/BfmePicker1284.cpp);
// this TU sees the object through the members it touches.
struct BfmePickWorld1284
{
	char m_bfmePad[0x126c];
	AptCIH *m_bfmeCurrent;				// +0x126c
};

extern "C" BfmeTracker4310 *__identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A");
#define g_bfmeTracker4310 __identifier("?g_bfmeTracker4310@@3PAVRva00896AF0Tracker@@A")			// retail 0x013377F8
extern BfmePickWorld1284 *gpPool;			// retail 0x013377D8

class BfmeNodeEA;
void __cdecl bfmeUnlink(BfmeNodeEA *node);			// retail 0x008BD280

class AptCIH
{
public:
	virtual void destroy(void);
	virtual void release(void);
	void ClearCIH(char mode);				// retail 0x008C3F10

	void Remove(void);

	unsigned int m_bfmeFlags;				// +0x04
	int m_bfmeGap[22];					// +0x08
	unsigned int m_bfmeState;				// +0x60
};

// ?bfmeDrop@BfmeTracker4310@@QAEXPAVAptCIH@@@Z
void BfmeTracker4310::bfmeDrop(AptCIH *obj)
{
	BfmeNodeVMU *node = m_bfmeHead;
	while (node != 0)
	{
		if (*(AptCIH **)((char *)node->m_bfmePayload + 8) == obj)
		{
			BfmeNodeVMU *erase = node;
			bfmeEraseVMU(&erase);
			return;
		}
		node = node->m_bfmeNext;
	}
}

// ?Remove@AptCIH@@QAEXXZ
void AptCIH::Remove(void)
{
	g_bfmeTracker4310->bfmeDrop(this);

	if (gpPool->m_bfmeCurrent == this)
	{
		gpPool->m_bfmeCurrent->release();
		gpPool->m_bfmeCurrent = 0;
	}

	ClearCIH(1);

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
