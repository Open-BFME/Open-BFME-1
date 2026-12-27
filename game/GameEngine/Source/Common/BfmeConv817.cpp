
class BfmeObjF62
{
public:
	void trigger(int a, int b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00014506@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?trigger@BfmeObjF62@@QAEXHH@Z=?j_00014506@@YAXXZ")
};

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
class BfmeMgrF62
{
public:
	__forceinline BfmeObjF62*find(int id)
	{
		union { void (*symbol)(); BfmeObjF62* (BfmeMgrF62::*member)(int); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(id);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// Retail 0x012f0898: use the existing data owner; retain the local pointee view.
extern class GameLogic *TheGameLogic;

class BfmeBaseF62
{
public:
	virtual void v0();
	virtual int getId();
};

struct BfmeSubF62
{
	void doAction(int dummy);
};

struct BfmeParentF62
{
	BfmeBaseF62 base;
	BfmeSubF62 sub;
};

void BfmeSubF62::doAction(int dummy)
{
	BfmeParentF62 *p = (BfmeParentF62*)((char*)this - 4);
	int id = p->base.getId();
	BfmeObjF62 *obj = reinterpret_cast<BfmeMgrF62 *>(TheGameLogic)->find(id);
	if (obj)
		obj->trigger(8, 0);
}

class BfmeFilterC9E
{
public:
	bool filter(void *arg);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000250f4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?filter@BfmeFilterC9E@@QAE_NPAX@Z=?j_000250f4@@YAXXZ")
};

struct BfmeArgC9E
{
	unsigned char pad[0x344];
	char m_flag344;
};

struct BfmeThingC9E
{
	unsigned char pad[8];
	BfmeFilterC9E *m_filter;
	int check(BfmeArgC9E *arg);
};

int BfmeThingC9E::check(BfmeArgC9E *arg)
{
	if (m_filter && m_filter->filter(arg)) {
		if ((arg->m_flag344 & 1) == 0)
			return 1;
	}
	return 0;
}

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
class BfmeSubInnerD77
{
public:
	__forceinline void*getFinal()
	{
		union { void (*symbol)(); void* (BfmeSubInnerD77::*member)(); } call;
		call.symbol = &__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000022bb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

struct BfmeSubD77
{
	unsigned char pad[4];
	BfmeSubInnerD77 *m_inner;
};

struct BfmeArgD77
{
	unsigned char pad[4];
	BfmeSubD77 *m_sub;
};

class BfmeHelperD77
{
public:
	char query(void *p);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003e80b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?query@BfmeHelperD77@@QAEDPAX@Z=?j_0003e80b@@YAXXZ")
};

struct BfmeThingD77
{
	unsigned char pad[8];
	BfmeHelperD77 *m_helper;
	char m_flagC;
	bool matches(BfmeArgD77 *arg);
};

bool BfmeThingD77::matches(BfmeArgD77 *arg)
{
	BfmeSubD77 *s = arg->m_sub;
	if (s && s->m_inner)
		s = (BfmeSubD77*)s->m_inner->getFinal();
	return m_helper->query(s) == m_flagC;
}

class BfmeSubVfnD1B
{
public:
	virtual void v0();
	virtual void v1();
	virtual char vfn2();
};

struct BfmeArgD1B
{
	unsigned char pad[0x1fc];
	BfmeSubVfnD1B *m_sub;
};

class Object;

class PartitionFilterGarrisonable
{
protected:
	virtual bool Allow(const Object &object) const;

private:
	void *m_next;
	char m_match;
};

bool PartitionFilterGarrisonable::Allow(const Object &object) const
{
	BfmeSubVfnD1B *sub = reinterpret_cast<const BfmeArgD1B *>(&object)->m_sub;
	if (!sub)
		return m_match == 0;
	return sub->vfn2() == m_match;
}

class BfmeItemVfn404
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void vfn8();
};

struct BfmeListNode404
{
	BfmeListNode404 *next;
	BfmeListNode404 *prev;
	BfmeItemVfn404 *item;
};

// Retail 0x012ef1d8: use the existing data owner; retain the local pointee view.
extern class ThingFactory *TheThingFactory;

struct BfmeThing404
{
	unsigned char pad[0x538];
	BfmeListNode404 *m_listHead;
	void notifyAll();
};

void BfmeThing404::notifyAll()
{
	if (reinterpret_cast<void *>(TheThingFactory)) {
		for (BfmeListNode404 *curr = m_listHead->next; curr != m_listHead; curr = curr->next) {
			curr->item->vfn8();
		}
	}
}
