// A constructor whose only job is to build the object it points at.
//
// The unwind frame belongs to the new expression: the raw block is kept in a
// stack slot so that it can be given back if the constructor throws, and the
// state word is set before the construction rather than after. The failure
// path is the allocator returning nothing, with the null propagated into the
// store.

// Retail 0x008BD020 is the CRT import wrapper ?ji_008bd020@@YAXXZ
// (game/gen_small/imports_000.cpp).
extern void ji_008bd020(void);
extern void * (*Rva008C5D70Alloc)(unsigned int bytes);

class BfmeThingBE
{
public:
	void *operator new(unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	__forceinline void operator delete(void *block)
	{
		((void (__cdecl *)(void *))ji_008bd020)(block);
	}

	BfmeThingBE(void);					// retail 0x008BE3B0

	int m_bfmeField;					// +0x00
};

class Gen_008BE660
{
public:
	Gen_008BE660(void);

private:
	BfmeThingBE *m_bfmeThing;				// +0x00
};

// ??0Gen_008BE660@@QAE@XZ
Gen_008BE660::Gen_008BE660(void)
{
	m_bfmeThing = new BfmeThingBE();
}

extern void *g_bfmeBufDWG;					// retail 0x013378D0
extern char *g_bfmeArenaCursor;					// retail 0x013378D4
char *g_bfmeArenaEnd;					// retail 0x013378D8

void __cdecl bfmeArenaReady(void);				// retail 0x00897050

// ?bfmeArenaInit@@YAXI@Z
void __cdecl bfmeArenaInit(unsigned int size)
{
	char *block = (char *)Rva008C5D70Alloc(0x4000);

	g_bfmeBufDWG = block;
	g_bfmeArenaCursor = block;
	g_bfmeArenaEnd = block + size;

	bfmeArenaReady();
}
