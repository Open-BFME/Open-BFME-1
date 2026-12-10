// Four more: a two-level constructor, a range comparison, a fastcall offset
// and a mode comparison.

// Retail 0x010F9AD8 and 0x010F9B0C are recorded as ??_7BfmeLinkedSingleton@@6B@
// (S3LinkedSingletonCtor.cpp) and ??_7Rva00490550MultiTailDtor@@6BRva0004634EMultiBase@@@
// (MultiVptrTailJumpDestructors.cpp), which emit them.
extern "C" int __identifier("??_7BfmeLinkedSingleton@@6B@")[];
extern "C" int __identifier("??_7Rva00490550MultiTailDtor@@6BRva0004634EMultiBase@@@")[];

class BfmeBaseDQ;

// Retail 0x012F3350: use the existing data owner; retain the local pointee view.
extern class Gen_004902A0 *g_bfmeHeadCA;				// retail 0x012F3350

class BfmeBaseDQ
{
public:
	// Forced inline so the base constructor leaves no body of its own.
	__forceinline BfmeBaseDQ(void)
	{
		m_bfmeVtable = __identifier("??_7BfmeLinkedSingleton@@6B@");

		m_bfmeNext = reinterpret_cast<BfmeBaseDQ *>(g_bfmeHeadCA);

		g_bfmeHeadCA = reinterpret_cast<Gen_004902A0 *>(static_cast<BfmeBaseDQ *>(this));

		m_bfmeCount = 0;
		m_bfmeArmed = true;
	}

	int *m_bfmeVtable;					// +0x00
	BfmeBaseDQ *m_bfmeNext;					// +0x04
	int m_bfmeCount;					// +0x08
	bool m_bfmeArmed;					// +0x0C
};

class Gen_00490500 : public BfmeBaseDQ
{
public:
	Gen_00490500(void);

private:
	int m_bfmeExtra;					// +0x10
};

// ??0Gen_00490500@@QAE@XZ
Gen_00490500::Gen_00490500(void)
{
	m_bfmeVtable = __identifier("??_7Rva00490550MultiTailDtor@@6BRva0004634EMultiBase@@@");

	m_bfmeExtra = 0;
}

// ?bfmeEqual@@YA_NPBH00@Z
bool __cdecl bfmeEqual(const int *first, const int *last, const int *other)
{
	while (first != last)
	{
		if (*first != *other)
			return false;

		++first;
		++other;
	}

	return true;
}

class BfmeSwitchDR
{
public:
	int m_bfmeHead[7];					// +0x00
	bool m_bfmeUseHigh;					// +0x1C
};

class BfmeBaseDR
{
public:
	char m_bfmeHead[0xE70];					// +0x000
	int m_bfmeLow;						// +0xE70
	int m_bfmeHigh;						// +0xE74
};

// EA's GlobalData (Common/GlobalData.h) is only forward declared here; this
// global is retail 0x012ED5C8, defined once in
// GameEngine/Source/Common/GlobalData.cpp, so it must be spelled
// GlobalData * (class, not struct) to mangle to the same name.  The local
// view above supplies the members this TU reads.
class GlobalData;

// Retail's global at 0x012F1024 is EA's LivingWorldCampaignManager singleton,
// defined once in GameEngine/Source/GameLogic/LivingWorld/
// LivingWorldCampaignManager.cpp, so the reference here carries that canonical
// type (class, not struct) and the local view above is cast in at the one use.
class LivingWorldCampaignManager;

extern LivingWorldCampaignManager *TheLivingWorldCampaignManager;	// retail 0x012F1024
extern GlobalData *TheWritableGlobalData;			// retail 0x012ED5C8

// ?bfmeOffset@@YIHH@Z
int __fastcall bfmeOffset(int base)
{
	if (((BfmeSwitchDR *)TheLivingWorldCampaignManager)->m_bfmeUseHigh)
		return reinterpret_cast<BfmeBaseDR *>(TheWritableGlobalData)->m_bfmeHigh + base;

	return reinterpret_cast<BfmeBaseDR *>(TheWritableGlobalData)->m_bfmeLow + base;
}

class BfmeThingDR
{
public:
	int m_bfmeHead[3];					// +0x00
	unsigned int m_bfmeFlags;				// +0x0C
};

// ?bfmeSameMode@@YAHPBVBfmeThingDR@@0@Z
int __cdecl bfmeSameMode(const BfmeThingDR *first, const BfmeThingDR *second)
{
	int a = (first->m_bfmeFlags & 7) == 2;
	int b = (second->m_bfmeFlags & 7) == 2;

	return a == b;
}
