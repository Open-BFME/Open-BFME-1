// Open-BFME5 conversions.

class W3DShadowManager;
extern W3DShadowManager *TheW3DShadowManager;

extern "C" char __identifier( "??_7W3DHordeModelDraw@@6BDrawModule@@@" )[];
extern "C" char __identifier( "??_7W3DHordeModelDraw@@6BW3DModelDrawInterface@@@" )[];
extern int TheW3DHordeModelDrawCount;

struct BfmeSubQB
{
	int m_bfmeFirst;
};

extern "C" void __identifier("??1W3DModelDraw@@MAE@XZ")() throw(...);
class BfmeThingQB
{
public:
	void bfmeGoQB();
	__forceinline void bfmeTailQB()
	{
		union { void (*symbol)(); void (BfmeThingQB::*member)(); } call;
		call.symbol = &__identifier("??1W3DModelDraw@@MAE@XZ");
		(this->*call.member)();
	}
	char *m_bfmeVfA;
	char m_bfmePad[8];
	char *m_bfmeVfB;
	char m_bfmePad2[0x26c];
	BfmeSubQB *m_bfmeSub;
};

void BfmeThingQB::bfmeGoQB()
{
	m_bfmeVfA = __identifier( "??_7W3DHordeModelDraw@@6BDrawModule@@@" );
	m_bfmeVfB = __identifier( "??_7W3DHordeModelDraw@@6BW3DModelDrawInterface@@@" );
	--TheW3DHordeModelDrawCount;
	BfmeSubQB *s = m_bfmeSub;
	if (s)
		s->m_bfmeFirst = 0;
	bfmeTailQB();
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DScene.h
class RTS3DScene
{
public:
	virtual void bfmeSlotQC00();
	virtual void bfmeSlotQC01();
	virtual void bfmeSlotQC02();
	virtual void bfmeSlotQC03();
	virtual void bfmeSlotQC04();
	virtual void bfmeSlotQC05();
	virtual void bfmeSlotQC06();
	virtual void bfmeSlotQC07();
	virtual void bfmeSlotQC08();
	virtual void bfmeSlotQC09();
	virtual void bfmeSlotQC10();
	virtual void bfmeSlotQC11();
	virtual void bfmeSlotQC12();
	virtual void bfmeSlotQC13();
	virtual void bfmeSlotQC14();
	virtual void bfmeSlotQC15();
	virtual void bfmeSlotQC16();
	virtual void bfmeSlotQC17();
	virtual void bfmeOneQC(void *a);
	virtual void bfmeTwoQC(int f);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DDisplay.h
class W3DDisplay
{
public:
	static RTS3DScene *m_3DScene;					// 0x00EF8058
};

void __stdcall bfmeGoQC(void *a)
{
	W3DDisplay::m_3DScene->bfmeOneQC(a);
	W3DDisplay::m_3DScene->bfmeTwoQC(8);
}

extern "C" void __identifier("?m@Gen_00602c20@@QAEXXZ")() throw(...);
extern "C" void __identifier("?Rva007B7600@@YAXXZ")() throw(...);
extern "C" void __identifier("?update@WaterRenderObjClass@@QAEXXZ")() throw(...);

class BfmeSubQE
{
public:
	__forceinline void bfmeTwoQE()
	{
		union { void (*symbol)(); void (BfmeSubQE::*member)(); } call;
		call.symbol = &__identifier("?update@WaterRenderObjClass@@QAEXXZ");
		(this->*call.member)();
	}
};

class BfmeGlobQE
{
public:
	__forceinline void bfmeThreeQE()
	{
		union { void (*symbol)(); void (BfmeGlobQE::*member)(); } call;
		call.symbol = &__identifier("?Rva007B7600@@YAXXZ");
		(this->*call.member)();
	}
};



class BfmeThingQE
{
public:
	void bfmeGoQE();
	__forceinline void bfmeOneQE()
	{
		union { void (*symbol)(); void (BfmeThingQE::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_00602c20@@QAEXXZ");
		(this->*call.member)();
	}
	char m_bfmePad[0x10];
	BfmeSubQE *m_bfmeSub;
};

void BfmeThingQE::bfmeGoQE()
{
	bfmeOneQE();
	if (m_bfmeSub)
		m_bfmeSub->bfmeTwoQE();
	if (((BfmeGlobQE *&)TheW3DShadowManager))
		((BfmeGlobQE *&)TheW3DShadowManager)->bfmeThreeQE();
}

class BfmeObjQF
{
public:
	virtual void bfmeSlotQF00();
	virtual void bfmeSlotQF01();
	virtual void bfmeSlotQF02();
	virtual void bfmeSlotQF03();
	virtual void bfmeSlotQF04();
	virtual void bfmeSlotQF05();
	virtual void bfmeSlotQF06();
	virtual void bfmeSlotQF07();
	virtual void bfmeSlotQF08();
	virtual void bfmeSlotQF09();
	virtual void bfmeSlotQF10();
	virtual void bfmeSlotQF11();
	virtual void bfmeSlotQF12();
	virtual void bfmeSlotQF13();
	virtual void bfmeSlotQF14();
	virtual void bfmeSlotQF15();
	virtual void bfmeSlotQF16();
	virtual void bfmeSlotQF17();
	virtual void bfmeSlotQF18();
	virtual void bfmeSlotQF19();
	virtual void bfmeSlotQF20();
	virtual void bfmeSlotQF21();
	virtual void bfmeSlotQF22();
	virtual void bfmeSlotQF23();
	virtual void bfmeSlotQF24();
	virtual void bfmeSlotQF25();
	virtual void bfmeSlotQF26();
	virtual void bfmeSlotQF27();
	virtual void bfmeSlotQF28();
	virtual void bfmeSlotQF29();
	virtual void bfmeSlotQF30();
	virtual void bfmeSlotQF31();
	virtual void bfmeSlotQF32();
	virtual void bfmeSlotQF33();
	virtual void bfmeSlotQF34();
	virtual void bfmeSlotQF35();
	virtual void bfmeSlotQF36();
	virtual void bfmeSlotQF37();
	virtual void bfmeSlotQF38();
	virtual void bfmeSlotQF39();
	virtual void bfmeSlotQF40();
	virtual void bfmeSlotQF41();
	virtual void bfmeSlotQF42();
	virtual void bfmeSlotQF43();
	virtual void bfmeVirtQF(int a, int b, int c);
};

class BfmeThingQF
{
public:
	void bfmeGoQF(BfmeObjQF *a);
	char m_bfmePad[0xdc];
	int m_bfmeA;
	int m_bfmeB;
};

void BfmeThingQF::bfmeGoQF(BfmeObjQF *a)
{
	if (a)
		a->bfmeVirtQF(m_bfmeA, m_bfmeB, 0);
}

