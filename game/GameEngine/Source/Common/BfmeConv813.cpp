// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAllocEFA@@YAPAXI@Z=?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")
#pragma comment(linker, "/alternatename:?bfmeCalcEFC@@YGMH@Z=?j_0001feec@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeInitSubEFA@@YAXPAX0@Z=?j_0000129e@@YAXXZ")

class BfmeSubEFB;
// 0x002566B0 by its ledger row, called as the bool getter this site proves.
void dup_002566b0();

struct BfmeThingEFB
{
	unsigned char m_pad[0x1e8];
	BfmeSubEFB *m_sub;
	bool bfmeCheckReady();
};

bool BfmeThingEFB::bfmeCheckReady()
{
	if (!m_sub)
		return false;
	typedef bool (BfmeThingEFB::*IsReady)();
	union { void (*body)(); IsReady call; } ready = { dup_002566b0 };
	return (reinterpret_cast<BfmeThingEFB *>(m_sub)->*ready.call)();
}

float __stdcall bfmeCalcEFC(int val);

struct BfmeThingEFC
{
	unsigned char m_pad[0x8];
	float m_f8;
	int m_valC;
	void bfmeUpdate(int val);
};

void BfmeThingEFC::bfmeUpdate(int val)
{
	m_valC = val;
	m_f8 = bfmeCalcEFC(val);
}

void* __cdecl bfmeAllocEFA(unsigned int sz);
void __cdecl bfmeInitSubEFA(void *dst, void *arg);

struct BfmeMadeEFA
{
	int m_zero;
	unsigned char m_buf[0x64];
};

BfmeMadeEFA* __stdcall bfmeMakeEFA(void *arg)
{
	BfmeMadeEFA *p = (BfmeMadeEFA *)bfmeAllocEFA(0x68);
	p->m_zero = 0;
	bfmeInitSubEFA(p->m_buf, arg);
	return p;
}

extern "C" void *__identifier("?s_bitNameList@?$BitFlags@$0BDA@@@0PAPBDA")[];
#define bfmeGlobalTable12A6918 __identifier("?s_bitNameList@?$BitFlags@$0BDA@@@0PAPBDA")

struct BfmeBitSetEFA
{
	unsigned int m_words[8];
	void* bfmeGetEntry(unsigned int index);
};

void* BfmeBitSetEFA::bfmeGetEntry(unsigned int index)
{
	if (m_words[index >> 5] & (1 << (index & 0x1f)))
		return bfmeGlobalTable12A6918[index];
	return 0;
}

struct BfmeVec
{
	int *start;
	int *end;
	int size() const { return (int)(end - start); }
};

struct BfmeThingEFE
{
	unsigned char m_pad[0xc];
	int m_baseCount;
	BfmeVec *m_vec;
};

// The chain walk is retail's ?getFinalOverride@Overridable@@QBEPBV1@XZ at
// 0x00087A80 (through ILT 0x000022BB).  Declaration only, no layout: the node
// is reached by cast so no inheritance is invented here.
class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class BfmeSubInnerEFF
{
public:
};

struct BfmeSubEFF
{
	unsigned char m_pad[0x4];
	BfmeSubInnerEFF *m_inner;
	unsigned char m_padFC[0xfc - 0x8];
	char m_flagFC;
};

struct BfmeArgEFF
{
	unsigned char m_pad90[0x90];
	int m_mask90;
	unsigned char m_pad1F5[0x1f5 - 0x94];
	char m_byte1F5;
};

struct BfmeThingEFF
{
	unsigned char m_pad[0x4];
	BfmeSubEFF *m_sub;
	char bfmeCheckEFF(BfmeArgEFF *arg);
};

char BfmeThingEFF::bfmeCheckEFF(BfmeArgEFF *arg)
{
	BfmeSubEFF *s = m_sub;
	if (s) {
		BfmeSubInnerEFF *in = s->m_inner;
		if (in)
			s = (BfmeSubEFF*)((const Overridable *)in)->getFinalOverride();
	}
	if (s->m_flagFC) {
		if (arg->m_mask90 & 0x400000)
			return 1;
	}
	if (arg)
		return arg->m_byte1F5;
	return 0;
}
