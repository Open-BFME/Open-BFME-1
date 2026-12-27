// Retail 0x008BDE60 (1117 bytes): merges an incoming Apt display list into this
// one by depth. A matching item is updated in place or replaced, a new item is
// spliced in, and an item that is no longer present is dropped.
// Called from BfmeThingCBC::bfmeStepCBC (0x008D2130).
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// VA 0x01337830 (one pointer) and VA 0x013377D8 (one pointer) are defined under
// other types in Rva00F37830SizedDeallocation.cpp and as g_bfmeHolderBU.
#pragma comment(linker, "/alternatename:?TheBfmeBufferFree@@3P6AXPAXH@ZA=?TheBfmeFree@@3P6AXPAXI@ZA")
extern "C" void (*__identifier("?TheBfmeFree@@3P6AXPAXI@ZA"))(void *, int);
#define TheBfmeBufferFree __identifier("?TheBfmeFree@@3P6AXPAXI@ZA")

class EAStringC
{
public:
	class StringDataC
	{
	public:
		unsigned short refCount;
		unsigned short size;
		unsigned short maxSize;
		unsigned short hash;
	};
};
struct BfmeStringPool3AF0
{
	void *unused;
	void (__cdecl *free)(void *);
};
extern EAStringC::StringDataC g_rva012D5298Empty;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8D0D80String
{
public:
	bool isEmpty(void) const { return m_data == &g_rva012D5298Empty; }
	__forceinline Rva8D0D80String &operator=(const Rva8D0D80String &other)
	{
		++other.m_data->refCount;
		EAStringC::StringDataC *old = m_data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}
	EAStringC::StringDataC *m_data;
};
class Rva8D0D80Value;
class Rva8D0D80Table { public: void add(Rva8D0D80String *key, Rva8D0D80Value *value); };
struct BfmeKey1279;
class BfmeLookup1279 { public: void bfmeErase1279(BfmeKey1279 &key); };
class BfmeTab1024 { public: int bfmeFind1024(int key); };
class BfmeProvider1279
{
public:
	virtual void v00(); virtual void v04(); virtual void v08();
	virtual void v0C(); virtual void v10(); virtual void v14();
	virtual BfmeLookup1279 *getLookup();
};
class BfmeObj4310 { public: void bfmeDrop(); };
class Rva008C3F10Value { public: void cleanup(char full); };
class BfmeWrapper1279 { public: void bfmeProcess1279(void *value); };
class BfmeNodeDX;
class BfmeSubmitter1283 { public: void bfmeRouteNode1282(BfmeNodeDX *node, int emit); };
class BfmeRingRef0890;
class BfmeRing008A0890 { public: void removeRva008A09D0(BfmeRingRef0890 *ref); };
class BfmeItemHH;
class AptAnimationPoolData { public: void removeFromBIL(BfmeItemHH *item); };
class Rva008A0E00Owner { public: int remove(void *value); };
class Gen0089C880 { public: void handle(); };
extern void j_008976e0();

struct Matrix008BDE60 { float v[6]; };
struct Color008BDE60 { float v[8]; };
struct Inst008BDE60 { int m_00, m_04, m_08, m_0c; };

struct Node008BDE60
{
	virtual void addRef();
	virtual void release();
	virtual void destroy();
	unsigned int m_flags; // bits 0-5 hold the type, bit 15 says it is defined
	int m_depth;
	Rva8D0D80String m_name;
	Matrix008BDE60 m_matrix;
	Color008BDE60 m_color;
	void *m_48;
	BfmeProvider1279 *m_4c;
	Inst008BDE60 *m_50;
	Node008BDE60 *m_prev;
	Node008BDE60 *m_next;
	int m_5c;
	unsigned char m_60[2];
	unsigned char m_62;
	unsigned char m_63;

	int type(void) const { return m_flags & 0x3f; }
	bool isUndefined(void) const { return (static_cast<unsigned char>(~(m_flags >> 15)) & 1) != 0; }
	void setType(int type) { m_flags &= ~0x3fU; m_flags |= type; }
	void setDefined(unsigned int on)
	{
		m_flags &= ~0x8000U;
		if (on)
			m_flags |= 0x8000U;
	}
	bool isA(int kind) const { return type() == kind && !isUndefined(); }
};

struct Pool008BDE60
{
	char m_pad000[0x0c];
	Node008BDE60 **m_new;
	int m_newCount;
	char m_pad014[0x126c - 0x14];
	Node008BDE60 *m_126c;
};
extern "C" char *__identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A");
#define Rva008A5380Holder __identifier("?g_bfmeHolderBU@@3PAUBfmePickWorld1284@@A")
#define POOL ((Pool008BDE60 *)Rva008A5380Holder)

class BfmeThingBE
{
public:
	~BfmeThingBE() { m_head->m_50 = 0; m_head->destroy(); }
	static void operator delete(void *p, unsigned int bytes) { TheBfmeBufferFree(p, bytes); }
	Node008BDE60 *m_head;
};
struct Rva0089C860Members
{
	void destroy(void)
	{
		union { void (*raw)(); void (Rva0089C860Members::*member)(); } call;
		call.raw = j_008976e0;
		(this->*call.member)();
	}
};
class Rva0089C860State
{
public:
	int m_00[4];
};
// The destructor that retail expands in rva008BDE60. It has a name of its own, so
// that its copy does not claim ??1Rva0089C860State, the body at 0x0089CC70.
// ??1Rva0089C860StateInlined@@QAE@XZ absent-from-retail
class Rva0089C860StateInlined : public Rva0089C860State
{
public:
	~Rva0089C860StateInlined() { ((Gen0089C880 *)this)->handle(); ((Rva0089C860Members *)this)->destroy(); }
	static void operator delete(void *p, unsigned int bytes) { TheBfmeBufferFree(p, bytes); }
};

struct Rva008D2130List
{
	void rva008BDE60(BfmeThingBE *incoming, Rva0089C860State *temporary, Rva0089C860State *names);
	BfmeThingBE *m_state;
};

void Rva008D2130List::rva008BDE60(BfmeThingBE *incoming, Rva0089C860State *temporary, Rva0089C860State *names)
{
	Node008BDE60 *in = incoming->m_head->m_next;
	Node008BDE60 *inPrev = incoming->m_head;
	Node008BDE60 *cur = m_state->m_head->m_next;
	Node008BDE60 *prev = m_state->m_head;
	while (cur)
	{
		if (cur->m_depth >= 0x4000)
		{
			while (in && in->m_depth < cur->m_depth)
			{
				Node008BDE60 *next = in->m_next;
				inPrev->m_next = next;
				if (next)
					next->m_prev = inPrev;
				prev->m_next = in;
				in->m_prev = prev;
				in->m_next = cur;
				cur->m_prev = in;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
				prev = in;
				in = inPrev->m_next;
			}
			break;
		}
		if (in && in->m_depth == cur->m_depth && (in->m_5c == cur->m_5c || cur->type() == 18))
		{
			if (((in->isA(13) || in->isA(18) || in->isA(14) || in->isA(15)) && cur->type() == in->type()
				&& in->m_50->m_0c == cur->m_50->m_0c && in->m_50->m_08 == cur->m_50->m_08) || cur->type() == 18)
			{
				Node008BDE60 *next = in->m_next;
				if (!(cur->m_62 & 1))
				{
					cur->m_matrix = in->m_matrix;
					cur->m_color = in->m_color;
				}
				((BfmeWrapper1279 *)this)->bfmeProcess1279(in);
				in = next;
				if (in)
					inPrev = in->m_prev;
			}
			else
			{
				((Rva008C3F10Value *)cur)->cleanup(1);
				((BfmeRing008A0890 *)Rva008A5380Holder)->removeRva008A09D0((BfmeRingRef0890 *)cur);
				((AptAnimationPoolData *)Rva008A5380Holder)->removeFromBIL((BfmeItemHH *)cur);
				((Rva008A0E00Owner *)(Rva008A5380Holder + 0x14))->remove(cur);
				((Rva008A0E00Owner *)(Rva008A5380Holder + 0xa28))->remove(cur);
				if (POOL->m_126c == cur)
				{
					POOL->m_126c->release();
					POOL->m_126c = 0;
				}
				cur->m_50 = in->m_50;
				cur->setType(in->m_flags & 0x3f);
				cur->setDefined(in->m_flags & 0x8000);
				cur->m_matrix = in->m_matrix;
				cur->m_color = in->m_color;
				cur->m_48 = in->m_48;
				in->m_48 = 0;
				if (!cur->m_name.isEmpty())
					((BfmeLookup1279 *)names)->bfmeErase1279(*(BfmeKey1279 *)&cur->m_name);
				cur->m_name = in->m_name;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)cur);
				POOL->m_new[POOL->m_newCount] = cur;
				POOL->m_new[POOL->m_newCount]->addRef();
				++POOL->m_newCount;
				((BfmeSubmitter1283 *)this)->bfmeRouteNode1282((BfmeNodeDX *)cur, 0);
				Node008BDE60 *old = in;
				in = in->m_next;
				inPrev->m_next = in;
				if (in)
					in->m_prev = inPrev;
				old->m_next = 0;
				old->m_prev = 0;
				old->m_50 = 0;
				((BfmeObj4310 *)old)->bfmeDrop();
			}
			prev = cur;
			cur = cur->m_next;
		}
		else if (in && in->m_depth < cur->m_depth)
		{
			while (in && in->m_depth < cur->m_depth)
			{
				Node008BDE60 *next = in->m_next;
				inPrev->m_next = next;
				if (next)
					next->m_prev = inPrev;
				prev->m_next = in;
				in->m_prev = prev;
				in->m_next = cur;
				cur->m_prev = in;
				if (!in->m_name.isEmpty())
					((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
				prev = in;
				in = inPrev->m_next;
			}
		}
		else
		{
			Node008BDE60 *next = cur->m_next;
			if (!cur->isUndefined())
			{
				if (cur->m_4c)
				{
					BfmeLookup1279 *lookup = cur->m_4c->getLookup();
					Rva8D0D80String &key = cur->m_name;
					if (!key.isEmpty() && lookup && (Node008BDE60 *)((BfmeTab1024 *)lookup)->bfmeFind1024((int)&key) == cur)
						lookup->bfmeErase1279(*(BfmeKey1279 *)&key);
				}
				((BfmeObj4310 *)cur)->bfmeDrop();
			}
			cur = next;
		}
	}
	if (in)
	{
		inPrev->m_next = 0;
		prev->m_next = in;
		in->m_prev = prev;
		while (in)
		{
			if (!in->m_name.isEmpty())
				((Rva8D0D80Table *)names)->add(&in->m_name, (Rva8D0D80Value *)in);
			in = in->m_next;
		}
	}
	delete (Rva0089C860StateInlined *)temporary;
	delete incoming;
}
