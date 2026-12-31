// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Rva003C1A50::start, retail 0x003C1AD0, 306 bytes.
//
// After the sibling reset at 0x003C1A50: GameLogic +0x1A0 FP-guard, then
// TheWritableGlobalData +0x94 campaign name or MordorCampaign/GondorCampaign
// from the bool argument, then owner notify/clear.

#include "../../../Libraries/Source/string/StringBase.h"

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const char *text)
		: StringBase<char>(text)
	{
	}
	AsciiString(const AsciiString &other)
		: StringBase<char>(other)
	{
	}
	~AsciiString() {}
	void *data() const { return m_data; }
};

class GameLogicFp
{
public:
	char m_pad[0x1A0];
	int m_fp;
};

class GameLogic;

// The retail global at 0x012F0898 is EA's GameLogic *TheGameLogic; this TU
// reads it through a local view holding only the FP guard.
extern GameLogic *TheGameLogic;

static __forceinline GameLogicFp *TheBfmeGameLogicView()
{
	return (GameLogicFp *)TheGameLogic;
}
extern void setFPMode();

class Glo012ED5C8Type
{
public:
	char m_pad00[0x8E];
	unsigned char m_at8E;
	char m_pad8F[0x94 - 0x8F];
	AsciiString m_at94;
};

// The canonical global at 0x012ED5C8 lives in game/GameEngine/Source/Common/GlobalData.cpp
// as ?TheWritableGlobalData@@3PAVGlobalData@@A.  This TU keeps its own view of the object and
// casts at the use.
class GlobalData;
extern GlobalData *TheWritableGlobalData;

static inline Glo012ED5C8Type *localTheWritableGlobalData()
{
	return reinterpret_cast<Glo012ED5C8Type *>(TheWritableGlobalData);
}

class Glo012F1024Type
{
public:
	void setCampaign(AsciiString *name);
};

// The retail global at 0x012F1024 is EA's
// `LivingWorldCampaignManager *TheLivingWorldCampaignManager`, defined once in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldCampaignManager.cpp.
// This TU keeps its own view of the object and casts at the use.
class LivingWorldCampaignManager;

extern LivingWorldCampaignManager *TheLivingWorldCampaignManager;

static inline Glo012F1024Type *localTheLivingWorldCampaignManager()
{
	return reinterpret_cast<Glo012F1024Type *>(TheLivingWorldCampaignManager);
}

class Glo012F1028Sub
{
public:
	void bfmeNotify();
};

// ILT 0x00028051 -> 0x003C7350, matched as Rva003C7350Owner::markAll (sets
// byte +0xA8 on every item of the holder vector at +0x30).
class Rva003C7350Owner
{
public:
	void markAll();
};

// ILT 0x0000A754 -> 0x003BEC30, matched as Rva003BEED0::finish on this same
// object.
class Rva003BEED0
{
public:
	void finish();
};

class Glo012F4B98Type
{
public:
	void after();
};

class AptPalantir;
extern AptPalantir *TheAptPalantir;

class Rva003C1A50
{
public:
	void run();
	void start(unsigned char mordor);

private:
	char m_pad00[0x28];
	Glo012F1028Sub *m_at28;
};

static int stringLive(void *data)
{
	if (!data)
		return 0;
	if (*(short *)((char *)data + 4) == 0)
		return 0;
	return 1;
}

void Rva003C1A50::start(unsigned char mordor)
{
	run();

	GameLogicFp *logic = TheBfmeGameLogicView();
	int *fp = &logic->m_fp;
	if (*fp == 0)
		setFPMode();
	++*fp;

	Glo012ED5C8Type *gd = localTheWritableGlobalData();
	AsciiString *slot = &gd->m_at94;
	if (stringLive(slot->data()))
		localTheLivingWorldCampaignManager()->setCampaign(slot);
	else if (mordor)
	{
		AsciiString name("MordorCampaign");
		localTheLivingWorldCampaignManager()->setCampaign(&name);
	}
	else
	{
		AsciiString name("GondorCampaign");
		localTheLivingWorldCampaignManager()->setCampaign(&name);
	}

	gd = localTheWritableGlobalData();
	if (!gd->m_at8E)
	{
		if (!stringLive(gd->m_at94.data()))
			((Rva003C7350Owner *)m_at28)->markAll();
	}
	m_at28->bfmeNotify();
	((Rva003BEED0 *)this)->finish();
	reinterpret_cast<Glo012F4B98Type *>(TheAptPalantir)->after();
	--TheBfmeGameLogicView()->m_fp;
}
