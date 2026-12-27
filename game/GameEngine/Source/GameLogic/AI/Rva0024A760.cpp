// cl: /DNDEBUG /MD /EHsc
// Open-BFME: Horde member refresh and status update at retail 0x0024A760.

extern "C" void __identifier("?handle@Gen001C9AC0@@QAEXH@Z")() throw(...);
class BfmeRvaA760Object
{
public:
	char m_head[0x128];
	union
	{
		unsigned char m_flagsByte;
		unsigned int m_flags;
	};
	unsigned int m_status;

	__forceinline void apply(int value)
	{
		union { void (*symbol)(); void (BfmeRvaA760Object::*member)(int); } call;
		call.symbol = &__identifier("?handle@Gen001C9AC0@@QAEXH@Z");
		(this->*call.member)(value);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000122ab@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	void notify(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002191d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?notify@BfmeRvaA760Object@@QAEXXZ=?j_0002191d@@YAXXZ")
};

class BfmeRvaA760CountOwner
{
public:
	int getCount(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00020824@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?getCount@BfmeRvaA760CountOwner@@QAEHXZ=?j_00020824@@YAXXZ")
};

class BfmeRvaA760Probe
{
public:
	char m_head[0x228];
	int m_capacity;
};

class BfmeRvaA760ProbeInterface
{
public:
	bool accepts(BfmeRvaA760Object *object, int count);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001da34@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?accepts@BfmeRvaA760ProbeInterface@@QAE_NPAVBfmeRvaA760Object@@H@Z=?j_0001da34@@YAXXZ")
};

class BfmeRvaA760Output
{
public:
	void fill(int *value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00031525@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?fill@BfmeRvaA760Output@@QAEXPAH@Z=?j_00031525@@YAXXZ")
};

// Retail ILT 0x0003DEE7 reaches Rva223440PointerList::remove with this object as receiver.
class Rva223440PointerList
{
public:
	void remove(void *value);
};

class Rva0024A760
{
public:
	void update(BfmeRvaA760Object *object);

	char m_head[4];
	BfmeRvaA760Probe *m_probe;
	BfmeRvaA760CountOwner *m_countOwner;
	char m_gap[0xec - 0x0c];
	BfmeRvaA760Output m_output;
	int m_remaining;
};

void Rva0024A760::update(BfmeRvaA760Object *object)
{
	BfmeRvaA760Object *member = object;
	BfmeRvaA760CountOwner *countOwner = m_countOwner;
	BfmeRvaA760Probe *probe = m_probe;
	int count = countOwner->getCount();
	if (((BfmeRvaA760ProbeInterface *)((char *)probe + 0x224))
		->accepts(member, count))
	{
		if (probe->m_capacity > 0)
		{
			int output;
			((BfmeRvaA760Output *)((char *)this + 0xec))->fill(&output);
			--m_remaining;
			member->apply(0x14);
			signed char status = (signed char)member->m_status;
			if ((status >> 7) == 0)
				return;
			member->m_status &= 0xffffff7f;
			member->notify();
			return;
		}
	}

	if ((member->m_flagsByte & 0x40) != 0)
	{
		member->m_flags &= 0xffffffbf;
		member->notify();
	}
	reinterpret_cast<Rva223440PointerList *>(this)->remove(member);
}
