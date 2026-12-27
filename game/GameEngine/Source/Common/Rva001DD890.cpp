// cl: /DNDEBUG /MD /EHsc

// Retail's call goes through the ILT thunk at 0x00008E68, whose ledger row is
// ?j_00008e68@@YAXXZ (game/gen_small/thunks_003.cpp).
extern "C" void __identifier("?testSetAndClear@?$BitFlags@$0FG@@@QBE_NABV1@0@Z")() throw(...);

struct BfmePartBMC492
{
	unsigned char m_bfmeHead[4];
};

class BfmeSubBMC492
{
};

struct BfmeOwnerBMC492
{
	unsigned char m_bfmeHead[0x90];
	BfmeSubBMC492 m_bfmeSub;
};

class Object;

class PartitionFilterRejectByObjectStatus
{
public:
	virtual bool Allow(const Object &object) const;
	void *m_next;
	BfmePartBMC492 m_bfmeA;
	unsigned char m_bfmeGap[8];
	BfmePartBMC492 m_bfmeB;
};

template <class R, class A, class B>
__forceinline R call2(void (*p)(), void *self, A a, B b)
{
	typedef R (BfmeSubBMC492::*F)(A, B);
	union { void (*p)(); F f; } u;
	u.p = p;
	return (((BfmeSubBMC492 *)self)->*u.f)(a, b);
}

// ?Allow@PartitionFilterRejectByObjectStatus@@UBE_NABVObject@@@Z
bool PartitionFilterRejectByObjectStatus::Allow(const Object &object) const
{
	BfmeOwnerBMC492 *owner = (BfmeOwnerBMC492 *)&object;
	return !call2<unsigned char>(__identifier("?testSetAndClear@?$BitFlags@$0FG@@@QBE_NABV1@0@Z"), &owner->m_bfmeSub, &m_bfmeA, &m_bfmeB);
}