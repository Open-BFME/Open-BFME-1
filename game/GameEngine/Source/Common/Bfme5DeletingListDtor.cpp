// A deleting list destructor.
//
// It walks the list, clears a flag on what each node holds and deletes it,
// then unlinks and frees the node, and finally chains to the base.
//
// The flag store belongs to the loop body, not to the held object's
// destructor: retail emits it before the unwind slot that registers the object
// for deletion, and a destructor body would land after that registration. The
// held object's own destructor is empty -- what runs is its two members, in
// reverse order, before the free.
//
// The state word is byte-wide for the inner transitions and dword-wide for the
// outer ones, which is the usual "only the low byte changes" saving.

class BfmeSubFBodyView {};
extern "C" void __identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" )() throw( ... );

namespace _STL
{
// retail 0x0082E5F0 is STLport's private node-pool entry; reach it under its real name.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}
static inline void bfmeDeallocate(void *block, unsigned int bytes) { _STL::nodePoolDeallocate(block, bytes); }

class BfmeSubF
{
public:
	__declspec( noinline ) ~BfmeSubF()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( BfmeSubFBodyView::*member )(); } call;
		call.symbol = &__identifier( "?releaseBuffer@?$StringBase@D@@AAEXXZ" );
		( ( ( BfmeSubFBodyView * )( void * )this )->*call.member )();
	}					// retail 0x00887940

private:
	int m_bfmeValue;
};

class BfmeHeldF
{
public:
	~BfmeHeldF(void) {}

	int m_bfmeFlag;						// +0x00
	BfmeSubF m_bfmeA;					// +0x04
	BfmeSubF m_bfmeB;					// +0x08
};

struct BfmeNodeF
{
	BfmeNodeF *m_bfmeNext;					// +0x00
	BfmeNodeF *m_bfmePrev;					// +0x04
	BfmeHeldF *m_bfmeValue;					// +0x08
};

class BfmeBaseF
{
public:
	~BfmeBaseF(void);					// retail 0x00029537

	BfmeNodeF *m_bfmeList;					// +0x00
};

class Gen_0048C5B0 : public BfmeBaseF
{
public:
	~Gen_0048C5B0(void);
};

// ??1Gen_0048C5B0@@QAE@XZ
Gen_0048C5B0::~Gen_0048C5B0(void)
{
	BfmeNodeF *node = m_bfmeList->m_bfmeNext;

	while (node != m_bfmeList)
	{
		BfmeHeldF *held = node->m_bfmeValue;

		if (held)
		{
			held->m_bfmeFlag = 0;

			delete held;
		}

		BfmeNodeF *next = node->m_bfmeNext;
		BfmeNodeF *previous = node->m_bfmePrev;

		previous->m_bfmeNext = next;
		next->m_bfmePrev = previous;

		bfmeDeallocate(node, sizeof(BfmeNodeF));

		node = next;
	}
}
