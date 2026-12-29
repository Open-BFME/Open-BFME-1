// Open-BFME5 conversions.

class BfmeG1023
{
public:
	virtual void bfmeVG01023();
	virtual void bfmeVG11023();
	virtual void bfmeVG21023();
	virtual void bfmeVG31023();
	virtual void bfmeVG41023();
	virtual void bfmeVG51023();
	virtual void bfmeVG61023();
	virtual void bfmeVG71023();
	virtual void bfmeVG81023();
	virtual void bfmeVG91023();
	virtual void bfmeVG101023();
	virtual void bfmeVG111023();
	virtual void bfmeVG121023();
	virtual void bfmeVG131023();
	virtual void bfmeVG141023();
	virtual void bfmeVG151023();
	virtual void bfmeVG161023();
	virtual void bfmeVG171023();
	virtual void bfmeVG181023();
	virtual void bfmeKill1023(int v);
};

// retail reads the audio manager singleton (0x012ED668) here; defined in
// game/GameEngine/Source/Common/Audio/GameAudio.cpp.
class AudioManager;
extern AudioManager *TheAudio;

extern "C" void __identifier("?isCurrentlyPlaying@AudioEventRTS@@QBE_NXZ")() throw(...);
class BfmeSub1023
{
public:
	__forceinline bool bfmeAsk1023()
	{
		union { void (*symbol)(); bool (BfmeSub1023::*member)(); } call;
		call.symbol = &__identifier("?isCurrentlyPlaying@AudioEventRTS@@QBE_NXZ");
		return (this->*call.member)();
	}
};

class TurretAI
{
private:
	void stopRotOrPitchSound();

	char m_bfmePad[0x20];
	BfmeSub1023 m_bfmeSub;
	char m_bfmePad2[0xb];
	int m_bfmeVal;
};

void TurretAI::stopRotOrPitchSound()
{
	if (m_bfmeSub.bfmeAsk1023() != 0)
		((BfmeG1023 *)TheAudio)->bfmeKill1023(m_bfmeVal);
}

class BfmeC1023
{
public:
	virtual void bfmeVC01023();
	virtual void bfmeVC11023();
	virtual void bfmeVC21023();
	virtual void bfmeVC31023();
	virtual void bfmeVC41023();
	virtual void bfmeVC51023();
	virtual void bfmeVC61023();
	virtual void bfmeVC71023();
	virtual void bfmeVC81023();
	virtual void bfmeVC91023();
	virtual void bfmeStop1023(int n);
};

// Retail 0x012f7714: use the existing data owner; retain the local pointee view.
extern class NetworkInterface *TheNetwork;

extern "C" void __identifier("?update@LoadScreen@@UAEXH@Z")() throw(...);
class BfmeB1023
{
public:
	void bfmeGo1023B(int a);
	__forceinline void bfmeApply1023(int a)
	{
		union { void (*symbol)(); void (BfmeB1023::*member)(int); } call;
		call.symbol = &__identifier("?update@LoadScreen@@UAEXH@Z");
		(this->*call.member)(a);
	}
};

void BfmeB1023::bfmeGo1023B(int a)
{
	if (reinterpret_cast<BfmeC1023 *>(TheNetwork) != 0)
		reinterpret_cast<BfmeC1023 *>(TheNetwork)->bfmeStop1023(0);

	bfmeApply1023(a);
}

// Retail's LAN singleton (0x012F7730, `LANAPI *TheLAN`, defined in
// game/GameEngine/Source/GameNetwork/LANAPICallbacks.cpp); only slot 49 is
// read here.  Partial vtable view, no header covers it in this TU.
class LANAPI
{
public:
	virtual void bfmeVK01023();
	virtual void bfmeVK11023();
	virtual void bfmeVK21023();
	virtual void bfmeVK31023();
	virtual void bfmeVK41023();
	virtual void bfmeVK51023();
	virtual void bfmeVK61023();
	virtual void bfmeVK71023();
	virtual void bfmeVK81023();
	virtual void bfmeVK91023();
	virtual void bfmeVK101023();
	virtual void bfmeVK111023();
	virtual void bfmeVK121023();
	virtual void bfmeVK131023();
	virtual void bfmeVK141023();
	virtual void bfmeVK151023();
	virtual void bfmeVK161023();
	virtual void bfmeVK171023();
	virtual void bfmeVK181023();
	virtual void bfmeVK191023();
	virtual void bfmeVK201023();
	virtual void bfmeVK211023();
	virtual void bfmeVK221023();
	virtual void bfmeVK231023();
	virtual void bfmeVK241023();
	virtual void bfmeVK251023();
	virtual void bfmeVK261023();
	virtual void bfmeVK271023();
	virtual void bfmeVK281023();
	virtual void bfmeVK291023();
	virtual void bfmeVK301023();
	virtual void bfmeVK311023();
	virtual void bfmeVK321023();
	virtual void bfmeVK331023();
	virtual void bfmeVK341023();
	virtual void bfmeVK351023();
	virtual void bfmeVK361023();
	virtual void bfmeVK371023();
	virtual void bfmeVK381023();
	virtual void bfmeVK391023();
	virtual void bfmeVK401023();
	virtual void bfmeVK411023();
	virtual void bfmeVK421023();
	virtual void bfmeVK431023();
	virtual void bfmeVK441023();
	virtual void bfmeVK451023();
	virtual void bfmeVK461023();
	virtual void bfmeVK471023();
	virtual void *bfmeName1023();
};

extern LANAPI *TheLAN;
class GameWindow;
extern GameWindow *windowMap;
extern "C" char __identifier("?g_rva004CAF70_f@@3PADA")[];
#define g_bfmeBuf1023 __identifier("?g_rva004CAF70_f@@3PADA")
class GameInfo;
void positionStartSpots(GameInfo *game, GameWindow *buttonMapStartPositions[], GameWindow *mapWindow, bool d);

void bfmeGo1023F(void)
{
	if (windowMap != 0)
		positionStartSpots((GameInfo *)TheLAN->bfmeName1023(), (GameWindow **)g_bfmeBuf1023, windowMap, false);
}

class BfmeH1023;

extern "C" void __identifier("?run@Rva003D0FE0@@QAEXPAVY1ForEachArg@@@Z")() throw(...);
class BfmeJ1023
{
public:
	__forceinline void bfmeNote1023(BfmeH1023 *o)
	{
		union { void (*symbol)(); void (BfmeJ1023::*member)(BfmeH1023 *); } call;
		call.symbol = &__identifier("?run@Rva003D0FE0@@QAEXPAVY1ForEachArg@@@Z");
		(this->*call.member)(o);
	}
};

// Retail 0x012f1044: use the existing data owner; retain the local pointee view.
extern class LargeGroupAudio *TheLargeGroupAudio;

extern "C" void __identifier("?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z")() throw(...);
class BfmeH1023
{
public:
	__forceinline void bfmeAdd1023(int a, int b)
	{
		union { void (*symbol)(); void (BfmeH1023::*member)(int, int); } call;
		call.symbol = &__identifier("?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z");
		(this->*call.member)(a, b);
	}

	char m_bfmePad[8];
	int m_bfmeVal;
	char m_bfmePad2[0x59];
	char m_bfmeFlag;
};

class BfmeS1023
{
public:
	void bfmeGo1023H(void);

	char m_bfmePad[0x45];
	char m_bfmeFlag;
};

void BfmeS1023::bfmeGo1023H(void)
{
	BfmeH1023 *o = (BfmeH1023 *)((char *)this - 0x20);

	if (m_bfmeFlag != 0) {
		reinterpret_cast<BfmeJ1023 *>(TheLargeGroupAudio)->bfmeNote1023(o);
		o->bfmeAdd1023(o->m_bfmeVal, 0x3fffffff);
		o->m_bfmeFlag = 0;
	}
}
