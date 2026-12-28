extern "C" void __identifier("?bfmeReadScripts_0035BFB0@Rva00352810ParserRegistration@@QAE_NAAVDataChunkInput@@ABVAsciiString@@@Z")() throw(...);
// Retail vtable 0x0107C7D0: BfmeParserBindingBaseVE's vftable, i.e.
// ??_7BfmeParserBindingBaseVE@@6B@ (targets/game/reverse/dir32_addresses.csv).
// The declaration carries no C++ name: __identifier spells the retail symbol
// exactly, so the store below references the defining name.
extern "C" int __identifier("??_7BfmeParserBindingBaseVE@@6B@")[];
extern "C" int _bfmeVftXB[];
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __identifier("?handle@Q1Forwardee0000871A@@QAEXH@Z")() throw(...);
class BfmeInnerCN
{
public:
	__forceinline void bfmeCloseCN(void *value)
	{
		union { void (*symbol)(); void (BfmeInnerCN::*member)(void *); } call;
		call.symbol = &__identifier("?handle@Q1Forwardee0000871A@@QAEXH@Z");
		(this->*call.member)(value);
	}

	int m_bfmeDataCN;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0000871a@@YAXXZ
// (game/gen_small/thunks_003.cpp, matched gen-thunk, target 0x00502610), so bind it there.

class BfmeBaseVE
{
public:
	~BfmeBaseVE()
	{
		m_bfmeVfVE = __identifier("??_7BfmeParserBindingBaseVE@@6B@");

		m_bfmeInnerVE->bfmeCloseCN(m_bfmeArgVE);
	}

	int *volatile m_bfmeVfVE;
	BfmeInnerCN *m_bfmeInnerVE;
	void *m_bfmeArgVE;
	int m_bfmePadVE[2];
};

class BfmeItemCP
{
public:
	virtual void bfmeReleaseCP(int flag);
};

class BfmeEntryCP
{
public:
	char m_bfmeHeadCP[8];
	BfmeItemCP *m_bfmeItemCP;
	char m_bfmeTailCP[12];
};

class BfmeContainerCP
{
public:
	char m_bfmeHeadCP[0x28];
	int m_bfmeCountCP;
	BfmeEntryCP m_bfmeEntriesCP[1];

	BfmeEntryCP *bfmeAtCP(int index)
	{
		if (index < 0 || index >= m_bfmeCountCP)
			return 0;

		return &m_bfmeEntriesCP[index];
	}

	BfmeEntryCP *bfmeAtWithLimitCP(int index, int limit)
	{
		if (index < 0 || index >= limit)
			return 0;

		return &m_bfmeEntriesCP[index];
	}
};

class Rva0035BFB0CallTarget
{
public:
	__declspec(dllimport) __forceinline bool invoke(void * a0, void * a1) { union { void (*raw)(); bool (Rva0035BFB0CallTarget::*call)(void *, void *); } u; u.raw = __identifier("?bfmeReadScripts_0035BFB0@Rva00352810ParserRegistration@@QAE_NAAVDataChunkInput@@ABVAsciiString@@@Z"); return (this->*u.call)(a0, a1); }
};

class BfmeOwnCP : public BfmeBaseVE
{
public:
	~BfmeOwnCP(void);
	bool rva001916f0(void *first, void *second);

	BfmeContainerCP *m_bfmeContainerCP;
	BfmeItemCP *m_bfmeItemsCP[32];
	union
	{
		int m_bfmeCountCP;
		volatile int m_bfmeVolatileCountCP;
	};
};

BfmeOwnCP::~BfmeOwnCP(void)
{
	m_bfmeVfVE = _bfmeVftXB;

	for (int index = 0; index < m_bfmeVolatileCountCP; ++index)
	{
		BfmeItemCP *item = m_bfmeItemsCP[index];

		if (item)
			item->bfmeReleaseCP(1);
	}
}

bool BfmeOwnCP::rva001916f0(void *first, void *second)
{
	if (!reinterpret_cast<Rva0035BFB0CallTarget *>(this)->invoke(first, second))
		return false;

	while (m_bfmeCountCP > 0)
	{
		--m_bfmeCountCP;
		BfmeContainerCP *container = m_bfmeContainerCP;
		const int limit = container->m_bfmeCountCP;
		const int innerLimit = container->m_bfmeCountCP;
		int index = m_bfmeCountCP;
		_ReadWriteBarrier();

		if (index < limit)
		{
			BfmeEntryCP *entry = container->bfmeAtWithLimitCP(index, innerLimit);

			BfmeItemCP *oldItem = entry->m_bfmeItemCP;
			if (oldItem)
				oldItem->bfmeReleaseCP(1);

			entry = m_bfmeContainerCP->bfmeAtCP(m_bfmeCountCP);
			entry->m_bfmeItemCP = m_bfmeItemsCP[m_bfmeCountCP];
		}
		else
		{
			BfmeItemCP *item = m_bfmeItemsCP[index];
			if (item)
				item->bfmeReleaseCP(1);
		}
	}

	return true;
}
