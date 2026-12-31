#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"



extern "C" void __identifier("?rva00618980@Rva00618980Object@@QAEXH@Z")() throw(...);
class BfmeThingCA
{
public:
	virtual void bfmeDropCA(int flag);

	__forceinline void bfmeStopCA(int a)
	{
		union { void (*symbol)(); void (BfmeThingCA::*member)(int); } call;
		call.symbol = &__identifier("?rva00618980@Rva00618980Object@@QAEXH@Z");
		(this->*call.member)(a);
	}
};

class BfmeNodeCA
{
public:
	unsigned char m_bfmeHeadCA[8];
	BfmeThingCA *m_bfme08CA;
};

struct BfmeIterCA
{
	BfmeNodeCA *m_bfmeNodeCA;
	void *m_bfmeMapCA;
};

extern "C" void __identifier("?erase@?$hashtable@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@U?$_Const_traits@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@2@@Z")() throw(...);
extern "C" void __identifier("??$_M_find@VAsciiString@@@?$hashtable@URva00613BB0Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva00613BB0ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva00613BB0Value@@@7@@_STL@@ABEPAU?$_Hashtable_node@URva00613BB0Value@@@1@ABVAsciiString@@@Z")() throw(...);
class BfmeMapCA
{
public:
	__forceinline BfmeNodeCA *bfmeFindCA(const AsciiString *k)
	{
		union { void (*symbol)(); BfmeNodeCA * (BfmeMapCA::*member)(const AsciiString *); } call;
		call.symbol = &__identifier("??$_M_find@VAsciiString@@@?$hashtable@URva00613BB0Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva00613BB0ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva00613BB0Value@@@7@@_STL@@ABEPAU?$_Hashtable_node@URva00613BB0Value@@@1@ABVAsciiString@@@Z");
		return (this->*call.member)(k);
	}
	__forceinline void bfmeEraseCA(BfmeIterCA *it)
	{
		union { void (*symbol)(); void (BfmeMapCA::*member)(BfmeIterCA *); } call;
		call.symbol = &__identifier("?erase@?$hashtable@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@_STL@@QAEXABU?$_Ht_iterator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@U?$_Const_traits@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVParticleSystemTemplate@@@_STL@@@2@@2@@Z");
		(this->*call.member)(it);
	}
};

class BfmeHostCA
{
public:
	void bfmeRemoveCA(const char *name);

	unsigned char m_bfmeHeadCA[0x1a8];
	BfmeThingCA *m_bfme1A8CA;
	unsigned char m_bfmeMidCA[0x224 - 0x1ac];
	BfmeMapCA m_bfme224CA;
};

void BfmeHostCA::bfmeRemoveCA(const char *name)
{
	if (name == 0)
		return;

	AsciiString key(name);

	BfmeMapCA *m = &m_bfme224CA;

	BfmeNodeCA *n = m->bfmeFindCA(&key);

	if (n != 0)
	{
		BfmeThingCA *t = n->m_bfme08CA;

		if (t != 0)
		{
			if (m_bfme1A8CA == t)
			{
				m_bfme1A8CA->bfmeStopCA(0);

				m_bfme1A8CA = 0;
			}

			t->bfmeDropCA(1);
		}

		BfmeIterCA it;

		it.m_bfmeNodeCA = n;
		it.m_bfmeMapCA = m;

		m->bfmeEraseCA(&it);
	}
}
