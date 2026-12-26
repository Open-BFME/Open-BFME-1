// ??0Rva01137770Value@@QAE@IIPAVRvaD60Virtual@@@Z
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x008D60C0 (414 bytes, ret 0xC): constructor of an Apt script value
// of kind 0xA. The matched callers BfmeB1055::bfmeGo1055B and bfmeGo1055C reach
// it as their base constructor and add one field at +0x30 behind it.
//
// Rva00899560Value and Rva00899F00Base (the bodies at 0x00899560 and
// 0x00899F00) are inlined here with kind 0xA and state 8. The constructor then
// keeps its three arguments, picks the node found by the parent walk or the
// undefined value, and builds a holder object whose link gets the held value of
// the entry registered under the create tag. No trusted name is known for the
// class, so it is named after its vtable (VA 0x01137770).

extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

class BfmeItemDX;
// throw(): retail has no unwind state for the fresh block around this call.
extern void bfmePush(BfmeItemDX *item) throw();

class BfmeHeld99CB0
{
public:
	virtual void addref();
};

struct RvaD60Link;

class RvaD60Virtual
{
public:
	virtual void retain();
	virtual void release();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual bool slot05();
	virtual RvaD60Link *slot06();

	bool isUndefined() const
	{
		return ((unsigned char)~(m_kind >> 15) & 1) != 0;
	}

	unsigned int m_kind;
};

// A held pointer keeps the answer of slot05 in bit 0.
struct RvaD60Link
{
	RvaD60Virtual *held() const
	{
		return (RvaD60Virtual *)((unsigned int)m_value08 & ~1u);
	}

	void hold(RvaD60Virtual *value)
	{
		RvaD60Virtual *old = held();
		if (value)
			value->retain();
		if (old)
			old->release();
		if (!value)
		{
			m_value08 = 0;
		}
		else
		{
			RvaD60Virtual *stored = value;
			if (value->slot05() == true)
				stored = (RvaD60Virtual *)((unsigned int)stored | 1);
			m_value08 = stored;
		}
	}

	char m_padding00[8];
	RvaD60Virtual *m_value08;
};

// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	~Rva0089C860State();

	RvaD60Virtual *held() const
	{
		return (RvaD60Virtual *)((unsigned int)m_third & ~1u);
	}

	void hold(RvaD60Virtual *value)
	{
		RvaD60Virtual *old = held();
		if (value)
			value->retain();
		if (old)
			old->release();
		if (!value)
		{
			m_third = 0;
		}
		else
		{
			RvaD60Virtual *stored = value;
			if (value->slot05() == true)
				stored = (RvaD60Virtual *)((unsigned int)stored | 1);
			m_third = stored;
		}
	}

	int m_value;
	int m_first;
	int m_second;
	RvaD60Virtual *m_third;
};

struct Rva008D20F0Node
{
	Rva008D20F0Node *walk();
};

class BfmeNestedBE
{
public:
	virtual void bfmeLinked1284();
};
extern BfmeNestedBE *Rva008930C0AptLookup(int value);

class Rva00897590HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

// Allocated behind an eight-byte header; retail's cleanup for the new
// expression hands the block and its 0x1c bytes to the body at 0x00897590.
class Rva89ACB0Holder : public Rva00897590HeaderedDelete
{
public:
	static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}

	Rva89ACB0Holder(BfmeHeld99CB0 *held);

	char m_padding00[0x1c];
};

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};

struct Rva00899C20Registry
{
	char m_padding00[8];
	BfmeTab1024 m_table;
};

extern Rva00899C20Registry *g_Va013387D8;
extern char g_rva8D0D80CreateTag;

class Rva00899560Value
{
public:
	virtual ~Rva00899560Value();

protected:
	__forceinline Rva00899560Value()
	{
		m_flags = (m_flags & 0xb000800a) | 0x800a;
	}

	unsigned int m_flags;
};

class Rva00899F00Base : public Rva00899560Value
{
public:
	virtual ~Rva00899F00Base();

protected:
	__forceinline Rva00899F00Base(int stateValue) : m_state(stateValue)
	{
		m_bits00 = 0;
		m_stateBits = 0;
		m_bits08 = 0;
	}

	Rva0089C860State m_state;
	unsigned int m_stateBits;
	unsigned int m_bits00 : 8;
	unsigned int m_bits08 : 2;
	unsigned int m_bits10 : 22;
};

class Rva01137770Value : public Rva00899F00Base
{
public:
	Rva01137770Value(unsigned int first, unsigned int second, RvaD60Virtual *value);
	virtual ~Rva01137770Value();

private:
	unsigned int m_first;
	unsigned int m_second;
	RvaD60Virtual *m_value;
	RvaD60Virtual *m_lookup;
};

Rva01137770Value::Rva01137770Value(unsigned int first, unsigned int second, RvaD60Virtual *value)
	: Rva00899F00Base(8)
{
	m_first = first;
	m_value = value;
	value->retain();
	m_second = second;

	const int kind = value->m_kind & 0x3f;
	if (kind >= 0x0c && kind <= 0x13 && !value->isUndefined())
		m_lookup = (RvaD60Virtual *)((Rva008D20F0Node *)m_value)->walk();
	else
		m_lookup = (RvaD60Virtual *)Rva008930C0AptLookup(0);
	((BfmeNestedBE *)m_lookup)->bfmeLinked1284();

	Rva89ACB0Holder *holder = new Rva89ACB0Holder((BfmeHeld99CB0 *)this);
	m_state.hold((RvaD60Virtual *)holder);

	((RvaD60Virtual *)holder)->slot06()->hold(
		((RvaD60Virtual *)g_Va013387D8->m_table.bfmeFind1024((int)&g_rva8D0D80CreateTag))
			->slot06()->held());
}
