// cl: /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>

// Open-BFME5 conversions: allocate-then-initialise bodies.

extern "C" void *__identifier("??_7Rva00385E50VptrZeroObject@@6B@");
#define g_bfme5RefVtable __identifier("??_7Rva00385E50VptrZeroObject@@6B@")

struct Bfme5RefNode
{
	void *m_bfmeVptr;
	int m_refCount;
	int m_bfmePad;
};

class Bfme5RefHolderA
{
public:
	Bfme5RefHolderA(int unused);

	Bfme5RefNode *m_bfmeNode;
};

Bfme5RefHolderA::Bfme5RefHolderA(int unused)
{
	Bfme5RefNode *q = (Bfme5RefNode *)operator new(12);
	Bfme5RefNode *p;

	if (q) {
		q->m_refCount = 0;
		q->m_bfmeVptr = &g_bfme5RefVtable;
		p = q;
	} else {
		p = 0;
	}

	m_bfmeNode = p;

	if (p)
		++p->m_refCount;
}

class Bfme5RefHolderB
{
public:
	Bfme5RefHolderB(int unused);

	Bfme5RefNode *m_bfmeNode;
};

Bfme5RefHolderB::Bfme5RefHolderB(int unused)
{
	Bfme5RefNode *q = (Bfme5RefNode *)operator new(12);
	Bfme5RefNode *p;

	if (q) {
		q->m_refCount = 0;
		q->m_bfmeVptr = &g_bfme5RefVtable;
		p = q;
	} else {
		p = 0;
	}

	m_bfmeNode = p;

	if (p)
		++p->m_refCount;
}

struct Bfme5RbNode
{
	char m_color;
	char m_bfmePad[3];
	Bfme5RbNode *m_parent;
	Bfme5RbNode *m_left;
	Bfme5RbNode *m_right;
	int m_bfmeValue;
};

Bfme5RbNode * __stdcall bfme5CloneRbNodeA(const Bfme5RbNode *src)
{
	Bfme5RbNode *n = (Bfme5RbNode *)_STL::__node_alloc<true, 0>::allocate(20);
	int *p = &n->m_bfmeValue;

	if (p)
		*p = src->m_bfmeValue;

	n->m_color = src->m_color;
	n->m_left = 0;
	n->m_right = 0;
	return n;
}

Bfme5RbNode * __stdcall bfme5CloneRbNodeB(const Bfme5RbNode *src)
{
	Bfme5RbNode *n = (Bfme5RbNode *)_STL::__node_alloc<true, 0>::allocate(20);
	int *p = &n->m_bfmeValue;

	if (p)
		*p = src->m_bfmeValue;

	n->m_color = src->m_color;
	n->m_left = 0;
	n->m_right = 0;
	return n;
}

namespace _STL {

struct _Rb_tree_node_base
{
	int m_color;
	_Rb_tree_node_base *m_parent;
	_Rb_tree_node_base *m_left;
	_Rb_tree_node_base *m_right;
	int m_bfmeValue;
};

template<class T> struct _Rb_global
{
	static _Rb_tree_node_base *_M_increment(_Rb_tree_node_base *n);
};

}

struct Bfme5Key
{
	int m_bfmeKey;
};

struct Bfme5TreeIterA
{
	_STL::_Rb_tree_node_base *m_bfmeNode;

	Bfme5TreeIterA(void) {}
};

Bfme5TreeIterA __cdecl bfme5SeekKeyA(Bfme5TreeIterA cur, Bfme5TreeIterA end, const Bfme5Key *k)
{
	while (cur.m_bfmeNode != end.m_bfmeNode && cur.m_bfmeNode->m_bfmeValue != k->m_bfmeKey)
		cur.m_bfmeNode = _STL::_Rb_global<bool>::_M_increment(cur.m_bfmeNode);

	return cur;
}

struct Bfme5TreeIterB
{
	_STL::_Rb_tree_node_base *m_bfmeNode;

	Bfme5TreeIterB(void) {}
};

Bfme5TreeIterB __cdecl bfme5SeekKeyB(Bfme5TreeIterB cur, Bfme5TreeIterB end, const Bfme5Key *k)
{
	while (cur.m_bfmeNode != end.m_bfmeNode && cur.m_bfmeNode->m_bfmeValue != k->m_bfmeKey)
		cur.m_bfmeNode = _STL::_Rb_global<bool>::_M_increment(cur.m_bfmeNode);

	return cur;
}

class MultiIniFieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMultiProc(void *p, void (__cdecl *proc)(MultiIniFieldParse &));
};

// Two DISTINCT vtables, one per factory. They shared a single name until
// the DIR32 check caught it resolving to three addresses -- one name
// asserting three globals are one object, which failed the gate tree-wide.
// (A third, g_bfmeRva0108D748ParseVtable, was here: the DIR32 table is keyed
// on that recorded name, so the extern moved to the TU that actually stores
// through it -- OathbreakersFadeAwayBehavior::friend_newModuleData, whose
// registration-chain identity owns 0x001246F0.  See
// game/GameEngine/Source/GameLogic/Object/Behavior/OathbreakersFadeAwayBehaviorFriendNewModuleDataThunk.cpp.)
// Named after their own RVAs, following this file's Rva<hex> convention for
// something whose identity is not yet known: the name claims an address and
// nothing more. (g_bfme5RefVtable below is genuinely shared -- one base,
// two references -- and is deliberately left as one name.)
extern void *g_bfmeRva0108B1B8ParseVtable;
extern void *g_bfmeRva0108D638ParseVtable;
void __cdecl bfme5ParseProcA(MultiIniFieldParse &m);
void __cdecl bfme5ParseProcB(MultiIniFieldParse &m);

struct Bfme5ParseNode
{
	void *m_bfmeVptr;
	int m_bfme04;
};

void * __cdecl bfme5MakeParseNodeA(INI *ini)
{
	Bfme5ParseNode *q = (Bfme5ParseNode *)operator new(8);
	Bfme5ParseNode *p;

	if (q) {
		q->m_bfmeVptr = &g_bfmeRva0108B1B8ParseVtable;
		p = q;
	} else {
		p = 0;
	}

	if (ini)
		ini->initFromINIMultiProc(p, bfme5ParseProcA);

	return p;
}

void * __cdecl bfme5MakeParseNodeB(INI *ini)
{
	Bfme5ParseNode *q = (Bfme5ParseNode *)operator new(8);
	Bfme5ParseNode *p;

	if (q) {
		q->m_bfmeVptr = &g_bfmeRva0108D638ParseVtable;
		p = q;
	} else {
		p = 0;
	}

	if (ini)
		ini->initFromINIMultiProc(p, bfme5ParseProcB);

	return p;
}

struct Coord3D;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/TerrainLogic.h
class Bridge
{
public:
	bool isPointOnBridge(const Coord3D *p);

	char m_bfmePad[4];
	Bridge *m_next;
};

class Bfme5BridgeList
{
public:
	char bfmeAnyBridgeAt(const Coord3D *p);

	char m_bfmePad[0x858];
	Bridge *m_bridgeListHead;
};

char Bfme5BridgeList::bfmeAnyBridgeAt(const Coord3D *p)
{
	for (Bridge *b = m_bridgeListHead; b != 0; b = b->m_next)
		if (b->isPointOnBridge(p))
			return 1;

	return 0;
}

// bfme5MakeParseNodeC used to live here, at 0x001246F0.  It is gone: the body
// is OathbreakersFadeAwayBehavior::friend_newModuleData, reached only through
// the "OathbreakersFadeAwayBehavior" module registration's data-factory slot
// 0x00442078, and its only INI field is the float "FadeOutTime".  The body
// moved to that class's own TU; see the note on the externs above.
