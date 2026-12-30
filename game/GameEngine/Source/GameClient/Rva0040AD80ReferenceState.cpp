// cl: /DNDEBUG /MD /EHsc
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?sync@Rva004095F0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00409540Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_004095A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
// The runtime label is "GlowMaterial"; the original C++ class spelling is unknown.
// Preserve retail's second referent reload after registry erasure.

#include "../../Include/Common/ScalarTypes.h"

struct Gen_t_0040abb0_p12cd
{
	char m_bfmeBody[12];
};

namespace _STL
{

template <class _T1, class _T2> struct pair
{
	_T1 first;
	_T2 second;
};

template <class _Pair> struct _Select1st
{
};

template <class _Tp> struct less
{
};

template <class _Tp> class allocator
{
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare,
		class _Alloc> class _Rb_tree
{
public:
	unsigned int erase(const _Key &key);

private:
	char m_bfmeBody[0x18];
};

}

typedef _STL::_Rb_tree<Int, _STL::pair<const Int, Gen_t_0040abb0_p12cd>,
		_STL::_Select1st<_STL::pair<const Int, Gen_t_0040abb0_p12cd> >,
		_STL::less<Int>,
		_STL::allocator<_STL::pair<const Int, Gen_t_0040abb0_p12cd> > >
	ReferenceStateTree;

// 0x012F10DC holds the tree instance; retail's dynamic initializer
// (retail 0x00C6B3D0) constructs it, so the one definition of the storage is
// the init struct in game/GameEngine/Source/Common/Rva00C6B390StaticInitializers.cpp.
// Retire ?g_rva012F10DC@@3URva00C6B3D0Init@@A: VA 0x012F10DC is recorded (DIR32) as
// ?TheBfmeObject_00C6FF10@@3VGen_00C6FF10Target@@A (same pattern as 0x012F19B8 in Rva00462DE0HashLookup.cpp).
extern "C" char __identifier("?TheBfmeObject_00C6FF10@@3VGen_00C6FF10Target@@A");

class ReferenceStateReferent
{
public:
	virtual void destroy(void);				// slot 0

	Int m_referenceCount;					// +0x04
	char m_bfmeBody[0x38 - 0x08];
	Int m_key;						// +0x38
};

// PE exports identify the Snapshot base; only its used lifetime interface is declared here.
class Xfer;
class Snapshot
{
public:
    virtual ~Snapshot() {}
	BFME_TABLE_BASE

protected:
	virtual void crc() = 0;
	virtual void xfer() = 0;
	virtual void loadPostProcess() = 0;
};

class Rva0040AD80ReferenceState : public Snapshot
{
public:
	virtual ~Rva0040AD80ReferenceState();
	BFME_TABLE_SLOT( crc, Snapshot, "?sync@Rva004095F0@@QAEXXZ" )
	BFME_TABLE_SLOT( xfer, Snapshot, "?name@Rva00409540Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( loadPostProcess, Snapshot, "?bfmeSeed@Gen_004095A0@@QAEXPAVBfmeSeedTarget@@@Z" )
	__declspec(noinline) void releaseReferences(void);

private:
	ReferenceStateReferent *m_firstReferent;				// +0x04
	ReferenceStateReferent *m_secondReferent;				// +0x08
};

// ?releaseReferences@Rva0040AD80ReferenceState@@QAEXXZ
void Rva0040AD80ReferenceState::releaseReferences(void)
{
	ReferenceStateReferent *second = m_secondReferent;

	if (second)
	{
		if (second->m_referenceCount == 1)
		{
			Int key = second->m_key;

			((ReferenceStateTree *)&__identifier("?TheBfmeObject_00C6FF10@@3VGen_00C6FF10Target@@A"))->erase(key);
		}

		ReferenceStateReferent *again = m_secondReferent;

		if (again)
		{
			if (--again->m_referenceCount == 0)
				again->destroy();

			m_secondReferent = 0;
		}
	}

	ReferenceStateReferent *first = m_firstReferent;

	if (first)
	{
		if (--first->m_referenceCount == 0)
			first->destroy();

		m_firstReferent = 0;
	}
}

Rva0040AD80ReferenceState::~Rva0040AD80ReferenceState()
{
    releaseReferences();
}
