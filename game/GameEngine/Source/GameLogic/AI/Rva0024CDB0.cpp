// cl: /DNDEBUG /MD /EHsc
// Open-BFME: Horde contain member state transition at retail 0x0024CDB0.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
//
// Only the member this body calls is declared. Setting a member condition bit
// reapplies the model through Object::notifyModelConditionChanged, reached via
// ILT 0x0002191D, so the notification belongs to the Object the member belongs
// to and the call stays a cast. No Object storage is spelled here, so none is
// needed. The BfmeRvaCDB0Owner::notify pure virtual below is a different symbol
// (a vftable slot on this body) and is left alone.
class Object
{
public:
	void notifyModelConditionChanged(void);				// ILT 0x0002191D
};

extern "C" void __identifier("?handle@Gen001C9A10@@QAEXH@Z")() throw(...);
class BfmeRvaCDB0Member
{
public:
	char m_head[0x12c];
	unsigned int m_status;

	bool check(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004a74b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?check@BfmeRvaCDB0Member@@QAE_NH@Z=?j_0004a74b@@YAXXZ")
	__forceinline void set(int value)
	{
		union { void (*symbol)(); void (BfmeRvaCDB0Member::*member)(int); } call;
		call.symbol = &__identifier("?handle@Gen001C9A10@@QAEXH@Z");
		(this->*call.member)(value);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000348ec@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class BfmeRvaCDB0Result
{
public:
	virtual void unused00(void) = 0;
	virtual void unused01(void) = 0;
	virtual void unused02(void) = 0;
	virtual void unused03(void) = 0;
	virtual void unused04(void) = 0;
	virtual void unused05(void) = 0;
	virtual void unused06(void) = 0;
	virtual void unused07(void) = 0;
	virtual void doTransition(BfmeRvaCDB0Member *member) = 0;
	virtual void unused09(void) = 0;
	virtual void unused10(void) = 0;
	virtual void unused11(void) = 0;
	virtual void unused12(void) = 0;
	virtual void unused13(void) = 0;
	virtual void unused14(void) = 0;
	virtual void unused15(void) = 0;
	virtual void unused16(void) = 0;
	virtual void unused17(void) = 0;
	virtual void unused18(void) = 0;
	virtual void unused19(void) = 0;
	virtual void unused20(void) = 0;
	virtual void unused21(void) = 0;
	virtual void unused22(void) = 0;
	virtual void unused23(void) = 0;
	virtual void unused24(void) = 0;
	virtual void unused25(void) = 0;
	virtual void unused26(void) = 0;
	virtual void unused27(void) = 0;
	virtual void unused28(void) = 0;
	virtual void unused29(void) = 0;
	virtual void unused30(void) = 0;
	virtual void unused31(void) = 0;
	virtual void unused32(void) = 0;
	virtual bool ready(void) = 0;
	virtual void unused34(void) = 0;
	virtual void unused35(void) = 0;
	virtual void unused36(void) = 0;
	virtual void unused37(void) = 0;
	virtual void unused38(void) = 0;
	virtual void unused39(void) = 0;
	virtual void unused40(void) = 0;
	virtual void unused41(void) = 0;
	virtual void unused42(void) = 0;
	virtual void unused43(void) = 0;
	virtual void unused44(void) = 0;
	virtual void unused45(void) = 0;
	virtual void unused46(void) = 0;
	virtual void unused47(void) = 0;
	virtual void unused48(void) = 0;
	virtual void unused49(void) = 0;
	virtual void unused50(void) = 0;
	virtual void unused51(void) = 0;
	virtual void unused52(void) = 0;
	virtual void unused53(void) = 0;
	virtual void unused54(void) = 0;
	virtual void unused55(void) = 0;
	virtual bool canContinue(void) = 0;
};

class BfmeRvaCDB0Owner
{
public:
	BfmeRvaCDB0Result *find(BfmeRvaCDB0Member *member);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000037c4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?find@BfmeRvaCDB0Owner@@QAEPAVBfmeRvaCDB0Result@@PAVBfmeRvaCDB0Member@@@Z=?j_000037c4@@YAXXZ")
	virtual void unused00(void) = 0;
	virtual void unused01(void) = 0;
	virtual void unused02(void) = 0;
	virtual void unused03(void) = 0;
	virtual void unused04(void) = 0;
	virtual void unused05(void) = 0;
	virtual void unused06(void) = 0;
	virtual void unused07(void) = 0;
	virtual void unused08(void) = 0;
	virtual void unused09(void) = 0;
	virtual void unused10(void) = 0;
	virtual void unused11(void) = 0;
	virtual void unused12(void) = 0;
	virtual void unused13(void) = 0;
	virtual void unused14(void) = 0;
	virtual void unused15(void) = 0;
	virtual void unused16(void) = 0;
	virtual void notify(void) = 0;
};

class BfmeRvaCDB0Callback
{
public:
	void finish(BfmeRvaCDB0Member *member, int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004874d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?finish@BfmeRvaCDB0Callback@@QAEXPAVBfmeRvaCDB0Member@@H@Z=?j_0004874d@@YAXXZ")
};

class Rva0024CDB0 : public BfmeRvaCDB0Owner
{
public:
	void update(BfmeRvaCDB0Member *member);
};

void Rva0024CDB0::update(BfmeRvaCDB0Member *member)
{
	BfmeRvaCDB0Result *result = find(member);
	if (result == 0)
		return;
	if (!result->ready())
		return;
	if (result->canContinue() == true)
		return;

	if (member->check(0x14))
	{
		member->set(0x14);
		unsigned char status = (unsigned char)member->m_status;
		unsigned int mask = 0x80;
		if ((status & mask) == 0)
		{
			member->m_status |= mask;
			reinterpret_cast<Object *>(member)->notifyModelConditionChanged();
		}
	}

	result->doTransition(member);
	notify();
	((BfmeRvaCDB0Callback *)((char *)this + 0x20))->finish(member, 0);
}
