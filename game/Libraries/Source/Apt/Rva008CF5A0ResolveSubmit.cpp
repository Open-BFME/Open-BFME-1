// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// ?resolveSubmit@Rva008CF5A0Dispatch@@QAEXPAX0PAVRva8CCCE0Value@@PAVRva8CD130Value@@0H@Z
// Apt: duplicates a movie clip. The source value is resolved to a character
// instance and the clone is submitted to the display list of its parent with
// the source's name, transform, colours, clip actions and morph ratio. A clip
// whose +0x2C flag is 1 marks the clone the same way. Based on
// AptActionInterpreter::rva007092F0 in BFME 2; the receiver is not used here,
// so its class keeps the address.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Leaves no code: one more use of `v`, which decides retail's registers.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

struct BfmeStringData3AF0 { unsigned short m_refCount; };
struct BfmeStringPool3AF0 { void *m_unknown00; void (__cdecl *free)(void *); };
// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_bfmeDefaultString1284 ( *(BfmeStringData3AF0 *)&g_rva012D5298Empty )
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8CD130String
{
public:
	__forceinline Rva8CD130String()
	{
		m_data = &g_bfmeDefaultString1284;
		++m_data->m_refCount;
	}
	__forceinline ~Rva8CD130String()
	{
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}
	BfmeStringData3AF0 *m_data;
};

class Rva8CD130Value { public: void getName(Rva8CD130String *output); };

class BfmeSubmitter1283
{
public:
	void bfmeSubmit1283(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		float *colors, int a9, int a10, int a11, int a12);
};
// The same method with the morph ratio (a11) as the float it is.
typedef void (BfmeSubmitter1283::*BfmeSubmit1283Morph)(int, int, int, int, int, int, int,
	float *, int, int, float, int);

class BfmeQuery1279
{
public:
	void bfmeQuery1279(void *key, int name, void **previousResult, void **nodeResult);
};

struct Rva008CF5A0Payload
{
	char m_gap00[0xc];
	int m_raw0c;
	char m_gap10[8];
	float m_raw18;
	char m_gap1c[4];
	int m_raw20;
	BfmeQuery1279 *m_query24;
	char m_gap28[4];
	int m_raw2c;
};

class Rva8CCCE0Value
{
public:
	__forceinline bool undefined() const { return (~(m_flags >> 15) & 1) != 0; }
	__forceinline int kind() const { return m_flags & 0x3f; }
	__forceinline bool kind17() const { return kind() == 17 && !undefined(); }
	__forceinline bool kind13() const { return kind() == 13 && !undefined(); }
	__forceinline bool kind18() const { return kind() == 18 && !undefined(); }
	__forceinline bool isSprite() const { return kind13() || kind18(); }
	__forceinline bool kind12to19() const { return kind() >= 12 && kind() <= 19 && !undefined(); }
	__forceinline Rva8CCCE0Value *parent() const { return m_parent4c; }
	__forceinline Rva008CF5A0Payload *payload() const { return m_payload50; }

	void *m_unknown00;
	unsigned m_flags;
	char m_gap08[8];
	char m_raw10[0x18];
	float m_raw28[9];
	Rva8CCCE0Value *m_parent4c;
	Rva008CF5A0Payload *m_payload50;
};

void rva8CCCE0ResolveValue(void *first, void *second, Rva8CCCE0Value *value, Rva8CCCE0Value **result);

class Rva008A18C0Holder { public: void clear(); };
// retail 0x013377D8 is EA's gpPool; its one definition is ?gpPool@@3PAUBfmePickWorld1284@@A
// (AptInput.cpp), so it is declared under that type and cast to this file's view.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *gpPool;

class Rva008CF5A0Dispatch
{
public:
	void resolveSubmit(void *first, void *second, Rva8CCCE0Value *input, Rva8CD130Value *nameValue, void *key, int last);
};

void Rva008CF5A0Dispatch::resolveSubmit(void *first, void *second, Rva8CCCE0Value *input,
	Rva8CD130Value *nameValue, void *key, int last)
{
	Rva8CCCE0Value *value = 0;
	rva8CCCE0ResolveValue(first, second, input, &value);
	Rva8CD130String name;
	nameValue->getName(&name);
	_ReadWriteBarrier();
	if (value)
	{
		if (!value->parent())
			return;
		Rva8CCCE0Value *child = value;
		_ReadWriteBarrier();
		KEEP_USE(child);
		(((BfmeSubmitter1283 *)&child->parent()->payload()->m_query24)->*(BfmeSubmit1283Morph)&BfmeSubmitter1283::bfmeSubmit1283)(
			0, (int)key, child->payload()->m_raw0c, (int)&name, (int)child->parent(), 1, -1,
			child->m_raw28, (int)child->m_raw10,
			child->isSprite() ? child->payload()->m_raw20 : 0,
			child->kind17() ? child->payload()->m_raw18 : 0.0f,
			last);
		if (child->payload()->m_raw2c == 1)
		{
			Rva8CCCE0Value *clone = 0;
			void *previous = 0;
			child->m_parent4c->payload()->m_query24->bfmeQuery1279(key, (int)&name, (void **)&previous, (void **)&clone);
			_ReadWriteBarrier();
			if (clone->kind12to19())
				clone->payload()->m_raw2c = 1;
		}
		((Rva008A18C0Holder *)gpPool)->clear();
	}
}

// Same address as the defined data row (dir32_addresses.csv).
