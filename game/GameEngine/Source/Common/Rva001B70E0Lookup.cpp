// Address-derived identity: the callers establish a string-to-key lookup followed
// by a map search, but do not establish the retail owner or value type.
extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

// Retail 0x0107388B is matched as ?g_bfmeEmptyAscii@@3QBDB.
// Retail ILT 0x0003DB09 is matched as ?j_0003db09@@YAXXZ.
extern "C" void __identifier("?j_0003db09@@YAXXZ")(void);
extern const char g_bfmeEmptyAscii[];

struct BfmeStrDataERA
{
	int m_bfmeRefERA;
	int m_bfmeLenERA;
	char m_bfmeTextERA[1];
};

class BfmeStrERA
{
public:
	const char *bfmeTextERA() const
	{
		return m_bfmeDataERA ? m_bfmeDataERA->m_bfmeTextERA : g_bfmeEmptyAscii;
	}

	BfmeStrDataERA *m_bfmeDataERA;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
#include "../../Include/Common/NameKeyType.h"

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

class BfmeNodeERA
{
public:
	unsigned char m_bfmeHeadERA[0x14];
	void *m_bfmeValueERA;
};

class BfmeMapERA
{
public:
	__forceinline void bfmeFindERA(BfmeNodeERA **out, int *key)
	{
		typedef void (BfmeMapERA::*Fn)(BfmeNodeERA **, int *);
		union { void (*raw)(void); Fn fn; } u;
		u.raw = __identifier("?j_0003db09@@YAXXZ");
		(this->*u.fn)(out, key);
	}

	BfmeNodeERA *m_bfmeEndERA;
};

// 0x012EF504 is retail's TheLocomotorStore (dir32 record
// ?TheLocomotorStore@@3PAVLocomotorStore@@A); the real class and global are
// declared by GameLogic/Locomotor.h, which this TU does not include, so the
// global is named by forward declaration here and the layout view below stays
// TU-local.
class LocomotorStore;

extern LocomotorStore *TheLocomotorStore;

class BfmeOwnerERA
{
public:
	unsigned char m_bfmeHeadERA[8];
	BfmeMapERA m_bfmeMapERA;
};

void * __stdcall Rva001B70E0Lookup(BfmeStrERA *name)
{
	// The map shim keys on int; the value is the same 32-bit NameKeyType.
	int key = (int)TheNameKeyGenerator->nameToKey(name->bfmeTextERA());

	if (key == 0)
	{
		// Preserve retail's inline zero-return block; the later zero return
		// cross-jumps back to it without emitting an instruction here.
		_WriteBarrier();
		return 0;
	}

	BfmeMapERA *map = &reinterpret_cast<BfmeOwnerERA *>(TheLocomotorStore)->m_bfmeMapERA;
	BfmeNodeERA *node;
	map->bfmeFindERA(&node, &key);

	if (node == map->m_bfmeEndERA)
		return 0;

	return node->m_bfmeValueERA;
}
