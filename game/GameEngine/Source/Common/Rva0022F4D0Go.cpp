// cl: /DNDEBUG /MD /EHsc

struct Coord3D;

class BfmeClear4D0
{
public:
	bool bfmeClear4D0(int);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003c06a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeClear4D0@BfmeClear4D0@@QAE_NH@Z=?j_0003c06a@@YAXXZ")
};

class BfmeRva491F0Object
{
public:
	void activate();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae5f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?activate@BfmeRva491F0Object@@QAEXXZ=?j_0002ae5f@@YAXXZ")
};

class BfmeThingPositionSetter
{
public:
	void setPosition(const Coord3D *);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a1a7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?setPosition@BfmeThingPositionSetter@@QAEXPBUCoord3D@@@Z=?j_0003a1a7@@YAXXZ")
};

class BfmeXCQE
{
public:
	void bfmeRunCQE(int);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00008337@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunCQE@BfmeXCQE@@QAEXH@Z=?j_00008337@@YAXXZ")
};

class BfmeV28NoArg
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0;
	virtual void slot03() = 0; virtual void slot04() = 0; virtual void slot05() = 0;
	virtual void slot06() = 0; virtual void slot07() = 0; virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual BfmeXCQE *slot28();
};

class BfmeV28Arg
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0;
	virtual void slot03() = 0; virtual void slot04() = 0; virtual void slot05() = 0;
	virtual void slot06() = 0; virtual void slot07() = 0; virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual BfmeXCQE *slot28();
};

class BfmeSubBIA
{
public:
	void *m_vtable;
	BfmeSubBIA *m_nextOverride;
	int ask();
};

// This TU's view of the pointee; the global itself is EA's canonical
// `GameLogic *TheGameLogic` (retail 0x012F0898, defined once in
// game/GameEngine/Source/GameLogic/System/GameLogic.cpp).  Only the symbol name
// matters here, so the view is kept and cast at the use.
class Rva0022F4D0GameLogicView
{
public:
	char m_pad[0x3C];
	volatile int m_frame;
};

class GameLogic;
extern GameLogic *TheGameLogic;

static inline Rva0022F4D0GameLogicView *theGameLogic()
{
	return (Rva0022F4D0GameLogicView *)TheGameLogic;
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class BfmeOwner4D0
{
public:
	virtual void slot00() = 0; virtual void slot01() = 0; virtual void slot02() = 0;
	virtual void slot03() = 0; virtual void slot04() = 0; virtual void slot05() = 0;
	virtual void slot06() = 0; virtual void slot07() = 0; virtual void slot08() = 0;
	virtual void slot09() = 0; virtual void slot10() = 0; virtual void slot11() = 0;
	virtual void slot12() = 0; virtual void slot13() = 0; virtual void slot14() = 0;
	virtual void slot15() = 0; virtual void slot16() = 0; virtual void slot17() = 0;
	virtual void slot18() = 0; virtual void slot19() = 0; virtual void slot20() = 0;
	virtual void finish();
};

class BfmeObject4D0
{
public:
	void *m_vtable;
	BfmeSubBIA *m_override;
	char m_pad[0x330 - 8];
	int m_stamp;
	char m_pad2[0x424 - 0x334];
	int m_delay;
};

class Gen_0022F4D0
{
public:
	void bfmeInit4D0(void *);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00032e61@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeInit4D0@Gen_0022F4D0@@QAEXPAX@Z=?j_00032e61@@YAXXZ")
	void bfmeGo4D0(void *);
};

// ?bfmeGo4D0@Gen_0022F4D0@@QAEXPAX@Z
void Gen_0022F4D0::bfmeGo4D0(void *payload)
{
	BfmeObject4D0 *object = (BfmeObject4D0 *)payload;
	bfmeInit4D0(payload);
	((BfmeClear4D0 *)object)->bfmeClear4D0(3);
	((BfmeRva491F0Object *)object)->activate();
	((BfmeThingPositionSetter *)object)->setPosition((const Coord3D *)((char *)*(void **)((char *)this - 0x18) + 0x38));

	BfmeV28NoArg *first = (BfmeV28NoArg *)object;
	if (first->slot28() != 0)
	{
		int frame = theGameLogic()->m_frame;
		_ReadWriteBarrier();
		BfmeSubBIA *over = object->m_override;
		if (over != 0 && over->m_nextOverride != 0)
			over = (BfmeSubBIA *)over->m_nextOverride->ask();
		object->m_stamp = ((BfmeObject4D0 *)over)->m_delay + frame;

		BfmeV28Arg *second = (BfmeV28Arg *)object;
		second->slot28()->bfmeRunCQE(0);
	}
	((BfmeOwner4D0 *)((char *)this - 0x20))->finish();
}
