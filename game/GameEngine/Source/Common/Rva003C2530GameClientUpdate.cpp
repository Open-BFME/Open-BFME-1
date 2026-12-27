// LivingWorldLogic::update at 0x003C2530, slot 5 of the table 0x010EDBDC, and the
// address-named prepare step it calls first.
// cl: /DNDEBUG /MD /O2 /EHsc

class BfmeB1083
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	char m_pad18[ 0x19C ];
	int m_frameCounter;
};

// The shell singleton is defined at 0x012F4B58 as Shell *TheShell.
class Shell;
extern Shell *TheShell;

// ILT 0x00022C96 reaches the matched pause accessor at 0x00383480.
class BfmeGameLogicPause
{
public:
	bool isGamePaused();
};
// The living-world singleton at 0x012F706C is EA's
// `LivingWorldManager *TheLivingWorldManager` (data_rows.csv row
// ?TheLivingWorldManager@@3PAVLivingWorldManager@@A), defined once in
// LivingWorldManager.cpp. This TU keeps its own BfmeB1083 view of the pointee,
// whose slot14 and member-pointer contracts are proven here, and reaches it
// through a cast; only the global's spelling is shared.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;

static inline BfmeB1083 *livingWorld012F706C()
{
	return (BfmeB1083 *)TheLivingWorldManager;
}
// Retail's frame-counter owner is TheGameLogic at 0x012F0898 (declared as
// GameLogic * in GameLogic.cpp); BfmeB1083 is this TU's view of that pointee.
// The final slot14 dispatch below uses the distinct living-world singleton at
// 0x012F706C.
class GameLogic;
extern GameLogic *TheGameLogic;

class Gen_00609320
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0C(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C(); virtual void slot20();
	virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38();
	virtual void slot3C(); virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual void slot4C(); virtual unsigned char slot50();
	virtual unsigned char slot54(); virtual void slot58(); virtual void slot5C();
	char m_pad04[ 4 ];
	unsigned char m_flag08;
};

// The client living-world singleton at 0x012F7048 is defined in LivingWorld.cpp.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
extern void setFPMode();
extern "C" void __identifier("?prepare@Rva003C2530Owner@@QAEXXZ")();
extern "C" void __identifier("?rva00613d60@Rva00613D60Owner@@QAEXPAURva00613D60Region@@@Z")();
extern "C" void __identifier("?rva0060F3C0@BfmeLivingWorldManager@@QAEXXZ")();
extern "C" void __identifier("?rva003CB290@LivingWorldRegionManager@@QAEXXZ")();
extern "C" void __identifier("?tick@Rva003C1A50Tick@@QAEXXZ")();
extern "C" void __identifier("?processAll@Rva003BDE80Owner@@QAEXXZ")();
extern "C" void __identifier("?run@Rva003BF540@@QAEXXZ")();
extern "C" void __identifier("?rva003c22e0@Rva003C2530Owner@@QAEXXZ")();
extern "C" void __identifier("?update@Rva003BF540@@QAEXXZ")();

class Rva003C2530Owner
{
public:
	void prepare();

private:
	char m_pad00[ 0x28 ];
	void *m_callback;
	unsigned char m_enabled;
	unsigned char m_ready;
};

class LivingWorldLogic
{
public:
	virtual void update();

private:
	char m_pad04[ 0x24 ];
	void *m_callback;
	unsigned char m_enabled;
	unsigned char m_ready;
};

class Rva003C2530Callback
{
public:
	void notify();
};

void LivingWorldLogic::update()
{
	typedef void (LivingWorldLogic::*OwnerCall)();
	typedef void (Rva003C2530Callback::*CallbackCall)();
	union
	{
		void (*plain)();
		OwnerCall member;
	} ownerCall;
	union
	{
		void (*plain)();
		CallbackCall member;
	} callbackCall;
	if( m_enabled )
	{
		if( TheShell != 0 )
			((BfmeB1083 *)TheShell)->slot14();

		if( ((BfmeGameLogicPause *)TheGameLogic)->isGamePaused() )
			return;

		ownerCall.plain = __identifier("?prepare@Rva003C2530Owner@@QAEXXZ");
		( this->*ownerCall.member )();
		if( !m_ready )
			return;

		BfmeB1083 *game = (BfmeB1083 *)TheGameLogic;
		int &frameCounter = game->m_frameCounter;
		if( frameCounter == 0 )
			setFPMode();
		++frameCounter;
		callbackCall.plain = __identifier("?rva003CB290@LivingWorldRegionManager@@QAEXXZ");
		if( m_callback != 0 )
			( ( ( Rva003C2530Callback * )m_callback )->*callbackCall.member )();
		ownerCall.plain = __identifier("?tick@Rva003C1A50Tick@@QAEXXZ");
		( this->*ownerCall.member )();
		ownerCall.plain = __identifier("?processAll@Rva003BDE80Owner@@QAEXXZ");
		( this->*ownerCall.member )();
		ownerCall.plain = __identifier("?run@Rva003BF540@@QAEXXZ");
		( this->*ownerCall.member )();
		ownerCall.plain = __identifier("?rva003c22e0@Rva003C2530Owner@@QAEXXZ");
		( this->*ownerCall.member )();
		ownerCall.plain = __identifier("?update@Rva003BF540@@QAEXXZ");
		( this->*ownerCall.member )();
		livingWorld012F706C()->slot14();
		--((BfmeB1083 *)TheGameLogic)->m_frameCounter;
	}
}

void Rva003C2530Owner::prepare()
{
	typedef void (BfmeB1083::*GameCall)();
	typedef void (BfmeB1083::*GameArgumentCall)(void *);
	union
	{
		void (*plain)();
		GameCall member;
	} gameCall;
	union
	{
		void (*plain)();
		GameArgumentCall member;
	} gameArgumentCall;

	if (((Gen_00609320 *)g_rva012F7048LivingWorld)->slot50())
	{
		((Gen_00609320 *)g_rva012F7048LivingWorld)->slot58();

		void *value = *(void **)((char *)m_callback + 8);
		if (value != 0)
		{
			gameArgumentCall.plain = __identifier("?rva00613d60@Rva00613D60Owner@@QAEXPAURva00613D60Region@@@Z");
			(livingWorld012F706C()->*gameArgumentCall.member)(value);
		}
	}

	if (((Gen_00609320 *)g_rva012F7048LivingWorld)->slot54())
	{
		((Gen_00609320 *)g_rva012F7048LivingWorld)->slot5C();
		gameCall.plain = __identifier("?rva0060F3C0@BfmeLivingWorldManager@@QAEXXZ");
		(livingWorld012F706C()->*gameCall.member)();
	}

	if (m_ready && !((Gen_00609320 *)g_rva012F7048LivingWorld)->m_flag08)
		m_ready = false;
	else if (!m_ready && ((Gen_00609320 *)g_rva012F7048LivingWorld)->m_flag08)
		m_ready = true;
}
