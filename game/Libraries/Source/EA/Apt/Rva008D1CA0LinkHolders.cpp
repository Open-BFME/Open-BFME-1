// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// Apt's dispatch table at VA 0x012D5A68 points to this body from slot 105.
// Opcode 0x69 is ActionExtends in the SWF bytecode, which fits what the body does;
// no retail string names the function, so the source name remains address-derived.
// It creates an object, gives each of the top two stack values a 0x1C-byte
// holder if it has none, stores the object in the lower value and the upper
// value's holder in the object, and pops both values.

class Rva8D0D80String;
class Rva8D0D80Value
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	void getName(Rva8D0D80String *name);
	int toInteger();
	unsigned int m_flags;
};

class Rva8D0D80Result;
extern "C" void __identifier("?_createObject@AptActionInterpreter@@QAEPAVAptObject@@PAVAptValue@@0PBVEAStringC@@H_N@Z")() throw(...);
class Rva8D0D80State
{
public:
	__forceinline Rva8D0D80Result *create(void *const &a1, void *const &a2, void *a3, int a4, int a5)
	{
		union { void (*symbol)(); Rva8D0D80Result * (Rva8D0D80State::*member)(void *, void *, void *, int, int); } call;
		call.symbol = &__identifier("?_createObject@AptActionInterpreter@@QAEPAVAptObject@@PAVAptValue@@0PBVEAStringC@@H_N@Z");
		return (this->*call.member)(a1, a2, a3, a4, a5);
	}
	int m_count;
	int m_unused;
	Rva8D0D80Value **m_stack;
};

struct Rva8D0D80Context
{
	void *m_zero;
	void *m_owner;
	void *m_scope;
};

class Gen_008C5E80
{
public:
	bool bfmeIsKind(void) const;
	int m_bfmeHead;
	unsigned int m_bfmeBits;
};

class BfmeTaggedItem
{
public:
	virtual void bfmeSlot0();
	virtual void bfmeSlot1();
	virtual void bfmeSlot2();
	virtual void bfmeSlot3();
	virtual void bfmeSlot4();
	virtual char bfmeKind();
};

class Rva89ACB0Holder;

class Gen_00899320
{
public:
	// The low bit of the stored pointer is a flag.
	__forceinline Rva89ACB0Holder *getHeld() const
	{
		unsigned int held = m_bfmeTagged;
		held &= ~1U;
		return (Rva89ACB0Holder *)held;
	}
	void bfmeSet(BfmeTaggedItem *value);
	int m_bfmeFields[3];
	unsigned int m_bfmeTagged;
};

class Gen_008992C0
{
public:
	void bfmeSet(BfmeTaggedItem *value);
	int m_bfmeFields[2];
	unsigned int m_bfmeTagged;
};

class Rva008D1CA0ValueView
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual Gen_00899320 *slot18();
	virtual void slot1C();
	virtual void slot20(int);
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40(unsigned int *, int);
};

class Rva008D1CA0ResultView
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual Gen_008992C0 *slot18();
};

// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	~Rva0089C860State();
private:
	int m_value;
	int m_first;
	int m_second;
	int m_third;
};

class BfmeHeld99CB0
{
public:
	virtual void addref();
};

// The holder cleanup passes 0x1c to the headered delete at 0x00897590.
class Rva00897590HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

class BfmeBase99CB0 : public Rva00897590HeaderedDelete
{
public:
	__forceinline BfmeBase99CB0()
	{
		unsigned int flags = m_flags;
		flags &= 0xb000801c;
		flags |= 0x0000801c;
		m_flags = flags;
	}
	virtual ~BfmeBase99CB0();
protected:
	unsigned int m_flags;
};

extern void *Rva00897560(unsigned int bytes);

class Rva89ACB0Holder : public BfmeBase99CB0
{
public:
	static void *operator new(unsigned int bytes) { return Rva00897560(bytes); }
	Rva89ACB0Holder(BfmeHeld99CB0 *held);
	virtual ~Rva89ACB0Holder();
private:
	Rva0089C860State m_state;
	BfmeHeld99CB0 *m_held;
};

typedef char CheckHolderSize[sizeof(Rva89ACB0Holder) == 0x1c ? 1 : -1];

extern char g_rva8D0D80CreateTag;
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);

void rva008D1CA0(Rva8D0D80State *state, Rva8D0D80Context *context)
{
	Rva8D0D80Value *top = state->m_stack[state->m_count - 1];
	Rva8D0D80Value *under = state->m_stack[state->m_count - 2];
	Rva008D1CA0ValueView *topView = (Rva008D1CA0ValueView *)top;
	Rva008D1CA0ValueView *underView = (Rva008D1CA0ValueView *)under;
	Rva8D0D80Result *created = state->create(context->m_owner, context->m_scope,
		&g_rva8D0D80CreateTag, 0, 0);

	if (created != 0 && ((Gen_008C5E80 *)top)->bfmeIsKind() &&
		((Gen_008C5E80 *)under)->bfmeIsKind())
	{
		Rva89ACB0Holder *topHeld;
		Rva89ACB0Holder *underHeld;
		topHeld = topView->slot18()->getHeld();
		underHeld = underView->slot18()->getHeld();
		if (topHeld == 0)
		{
			topHeld = new Rva89ACB0Holder((BfmeHeld99CB0 *)top);
			topView->slot18()->bfmeSet((BfmeTaggedItem *)topHeld);
		}
		if (underHeld == 0)
		{
			underHeld = new Rva89ACB0Holder((BfmeHeld99CB0 *)under);
			underView->slot18()->bfmeSet((BfmeTaggedItem *)underHeld);
		}

		topView->slot20(1);
		underView->slot20(1);
		underView->slot18()->bfmeSet((BfmeTaggedItem *)created);
		((Rva008D1CA0ResultView *)created)->slot18()->bfmeSet((BfmeTaggedItem *)topHeld);
		unsigned int *holderSlot = (unsigned int *)Rva008C5D70Alloc(4);
		*holderSlot = (unsigned int)topHeld;
		underView->slot40(holderSlot, 1);
	}

	for (int index = 1; index <= 2; ++index)
	{
		Rva8D0D80Value *old = state->m_stack[state->m_count - index];
		if (!((unsigned char)(old->m_flags >> 30) & 1))
			old->release();
	}
	state->m_count -= 2;
}
