// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@Team@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@Team@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000F44B0Named@@QBEPBDXZ")() throw(...);

#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// ??1Team@@MAE@XZ, retail RVA 0x000F4250 (480 bytes).
//
// The public Team declaration is the Zero Hour layout.  BFME's constructor,
// Team.cpp's BFME views, and the destructor's own field operands establish a
// different object: the member list is at +0x0c, the two relation pointers at
// +0xec/+0xf0, and the transfer-list/gate-set pair at +0x100/+0x104.  Keep
// those views in this TU so the shared Team ABI is not changed.

#include "../../../Include/Common/ScalarTypes.h"

class Team;
class Player;


// The calls below are incremental-link thunks at the exact retail call sites.
// The receiver and argument types are carried by the local shims; their
// address-derived names do not claim an unproven source-level callee.
extern "C" void __identifier("?notifyOfTeamDestruction@ScriptEngine@@QAEXPAVTeam@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSetNeedsGateOpenRaw@Team@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?getNthPlayer@PlayerList@@QAEPAVPlayer@@H@Z")() throw(...);
extern "C" void __identifier("?preTeamDestroy@Player@@QAEXPBVTeam@@@Z")() throw(...);
extern "C" void __identifier("?removeFrom_TeamInstanceList@TeamPrototype@@QAEXPAVTeam@@@Z")() throw(...);
extern "C" void __identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@@2@@_STL@@QAEXXZ")() throw(...);
extern "C" void __identifier("??1?$_Rb_tree@UGen_t_000ef440_k4@@U1@U?$_Identity@UGen_t_000ef440_k4@@@_STL@@U?$less@UGen_t_000ef440_k4@@@3@V?$allocator@UGen_t_000ef440_k4@@@3@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("??1?$hashtable@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);

// Receiver views for the thunked calls below.  They carry no members: the
// thiscall shape of each call travels in the function-local member-pointer
// typedefs, so no source-level callee identity is claimed here.
class Rva000F4250ScriptCall
{
};

class Rva000F4250GateCall
{
};

class Rva000F4250PlayerListCall
{
};

class Rva000F4250PlayerCall
{
};

class Rva000F4250PrototypeCall
{
};

class Rva000F4250Hash
{
public:
	// Retail reaches both bodies through incremental-link thunks; the
	// function-local unions below carry the thiscall shape without inventing a
	// source-level member identity for them.
	void clear()
	{
		typedef void (Rva000F4250Hash::*Fn)();
		union { void (*fn)(); Fn call; } u = { __identifier("?clear@?$hashtable@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000f1c80_m4cd@@@_STL@@@2@@_STL@@QAEXXZ") };
		(this->*u.call)();
	}

	void destroy()
	{
		typedef void (Rva000F4250Hash::*Fn)();
		union { void (*fn)(); Fn call; } u = { __identifier("??1?$hashtable@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000f3980_p12cd@@@_STL@@@2@@_STL@@QAE@XZ") };
		(this->*u.call)();
	}

	~Rva000F4250Hash() { destroy(); }

private:
	unsigned char m_storage[ 0x14 ];
};

class Rva000F4250GateSet
{
public:
	void destroy()
	{
		typedef void (Rva000F4250GateSet::*Fn)();
		union { void (*fn)(); Fn call; } u = { __identifier("??1?$_Rb_tree@UGen_t_000ef440_k4@@U1@U?$_Identity@UGen_t_000ef440_k4@@@_STL@@U?$less@UGen_t_000ef440_k4@@@3@V?$allocator@UGen_t_000ef440_k4@@@3@@_STL@@QAE@XZ") };
		(this->*u.call)();
	}

	~Rva000F4250GateSet() { destroy(); }

	struct TreeHeader;
	TreeHeader *m_tree;
	UnsignedInt m_count;
};

struct Rva000F4250GateSet::TreeHeader
{
	unsigned char m_pad[ 8 ];
	struct Node *m_root;
};

struct Rva000F4250GateSetNode
{
	unsigned char m_pad[ 0x10 ];
	UnsignedInt m_gateID;
};

// The Object virtual used by Team::~Team is slot 20 (+0x50).  The preceding
// slots are intentionally unnamed: the destructor only establishes the slot
// and does not establish those source-level method identities.
class Rva000F4250MemberCall
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void setTeam( Team *team ) = 0;
};

class Rva000F4250RelationMap
{
public:
	virtual void destroy( UnsignedInt deleting );
};

// The transfer list deliberately has a non-trivial destructor.  Team's
// explicit clear() is the first walk in retail; its implicit member dtor is
// the second walk and then releases the 0xc-byte sentinel.  Keeping both as
// ordinary C++ lifetime operations reproduces the observed EH states.
namespace _STL
{
// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}

struct Rva000F4250TransferNode
{
	Rva000F4250TransferNode *m_next;
	Rva000F4250TransferNode *m_previous;
};

class Rva000F4250TransferList
{
public:
	void clear()
	{
		Rva000F4250TransferNode *node = m_node->m_next;
		while (node != m_node)
		{
			Rva000F4250TransferNode *old = node;
			node = node->m_next;
			_STL::nodePoolDeallocate( old, 0xc );
		}
		m_node->m_next = m_node;
		m_node->m_previous = m_node;
	}

	~Rva000F4250TransferList()
	{
		Rva000F4250TransferNode *node = m_node->m_next;
		while (node != m_node)
		{
			Rva000F4250TransferNode *old = node;
			node = node->m_next;
			_STL::nodePoolDeallocate( old, 0xc );
		}
		m_node->m_next = m_node;
		m_node->m_previous = m_node;
		if (m_node != 0)
			_STL::nodePoolDeallocate( m_node, 0xc );
	}

	Rva000F4250TransferNode *m_node;
};

// This is the one-pointer BFME StringBase object at Team+0x18.  Its private
// releaseBuffer spelling is already pinned to the canonical WWLib body.
class BFMERetailAsciiString
{
public:


public:
	void releaseBuffer();
	void *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() { }
	~BfmeRetString() { releaseBuffer(); }
};


// Only the fields used by this destructor are laid out on the global objects.
class ScriptEngine
{
};

class PlayerList
{
public:
	unsigned char m_pad[ 0x10 ];
	int m_playerCount;
};

extern ScriptEngine *TheScriptEngine;
extern PlayerList *ThePlayerList;

class Rva000F4250TeamPrototype
{
public:
	unsigned char m_pad[ 0x274 ];
	Team *m_teamInstanceList;
};

// Public, as in fx_particle_system.h, whose ??_7BfmeBaseVUQ@@6B@ copy the
// link keeps first; a protected destructor made this unit's copy differ.
class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Team : public BfmeBaseVUQ
{
protected:
	virtual ~Team();
	Rva000F4250MemberCall *getFirstItemInTeamMemberList() const
	{
		return m_firstMember;
	}

private:
	Rva000F4250TeamPrototype *m_proto;       // +0x04
	UnsignedInt m_id;                        // +0x08
	Rva000F4250MemberCall *m_firstMember;    // +0x0c
	Team *m_previous;                        // +0x10
	Team *m_next;                             // +0x14
	BfmeRetString m_state;           // +0x18
	Rva000F4250Hash m_hash;                  // +0x1c
	unsigned char m_unmodelled[ 0xec - 0x30 ];
	Rva000F4250RelationMap *m_teamRelations; // +0xec
	Rva000F4250RelationMap *m_playerRelations; // +0xf0
	unsigned char m_gap[ 0x100 - 0xf4 ];
	Rva000F4250TransferList m_xferMemberIDList; // +0x100
	Rva000F4250GateSet m_gateSet;            // +0x104
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@Team@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva000F44B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?DoXfer@Team@@MAEXAAVXfer@@@Z" )
};

// The calls below are incremental-link thunks at the exact retail call sites.
// The receiver and argument types are carried by the local unions; their
// address-derived names do not claim an unproven source-level callee.

// ??1Team@@MAE@XZ
Team::~Team()
{
	typedef void (Rva000F4250ScriptCall::*ScriptNotifyFn)( Team * );
	union { void (*fn)(); ScriptNotifyFn call; } scriptNotify = { __identifier("?notifyOfTeamDestruction@ScriptEngine@@QAEXPAVTeam@@@Z") };
	typedef void (Rva000F4250GateCall::*GateSetFn)( UnsignedInt, UnsignedInt );
	union { void (*fn)(); GateSetFn call; } gateSet = { __identifier("?bfmeSetNeedsGateOpenRaw@Team@@QAEXHH@Z") };
	typedef Player *(Rva000F4250PlayerListCall::*NthPlayerFn)( int );
	union { void (*fn)(); NthPlayerFn call; } nthPlayer = { __identifier("?getNthPlayer@PlayerList@@QAEPAVPlayer@@H@Z") };
	typedef void (Rva000F4250PlayerCall::*PreTeamDestroyFn)( const Team * );
	union { void (*fn)(); PreTeamDestroyFn call; } preTeamDestroy = { __identifier("?preTeamDestroy@Player@@QAEXPBVTeam@@@Z") };
	typedef void (Rva000F4250PrototypeCall::*RemoveFn)( Team * );
	union { void (*fn)(); RemoveFn call; } removeFromPrototype = { __identifier("?removeFrom_TeamInstanceList@TeamPrototype@@QAEXPAVTeam@@@Z") };

	if ( TheScriptEngine )
		(((Rva000F4250ScriptCall *)TheScriptEngine)->*scriptNotify.call)( this );

	while ( m_gateSet.m_count != 0 )
	{
		Rva000F4250GateSetNode *root =
			(Rva000F4250GateSetNode *)m_gateSet.m_tree->m_root;
		(((Rva000F4250GateCall *)this)->*gateSet.call)( root->m_gateID, 0 );
	}

	if ( ThePlayerList )
	{
		for ( int i = 0; i < ThePlayerList->m_playerCount; ++i )
		{
			Player *player =
				(((Rva000F4250PlayerListCall *)ThePlayerList)->*nthPlayer.call)( i );
			if ( player )
				(((Rva000F4250PlayerCall *)player)->*preTeamDestroy.call)( this );
		}
	}

	Rva000F4250MemberCall *member;
	while ( ( member = getFirstItemInTeamMemberList() ) != 0 )
	{
		member->setTeam( 0 );
	}

	if ( m_proto )
	{
		if ( ((Rva000F4250TeamPrototype *)m_proto)->m_teamInstanceList == this ||
			m_previous != 0 || m_next != 0 )
			(((Rva000F4250PrototypeCall *)m_proto)->*removeFromPrototype.call)( this );
	}

	if ( m_teamRelations )
		m_teamRelations->destroy( 1 );
	m_teamRelations = 0;

	if ( m_playerRelations )
		m_playerRelations->destroy( 1 );
	m_playerRelations = 0;

	m_hash.clear();
	m_xferMemberIDList.clear();
}
