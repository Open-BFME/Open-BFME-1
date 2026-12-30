// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: clean C++ conversion of the 0x0059AB00 parser body.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GButtonFlashTransition@@MAEPAXI@Z")() throw(...);

struct FieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINI( void *object, const FieldParse *table );
};

class BfmeAttackNuggetBase
{
public:
	BFME_TABLE_BASE
	BfmeAttackNuggetBase();
	BFME_TABLE_SLOT( handle, BfmeAttackNuggetBase, "??_GButtonFlashTransition@@MAEPAXI@Z" )
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001b522@@YAXXZ
// (game/gen_small/thunks_012.cpp, matched gen-thunk, target 0x00889210), so bind it there.
#pragma comment(linker, "/alternatename:??0BfmeAttackNuggetBase@@QAE@XZ=?j_0001b522@@YAXXZ")

class Gen_00489270
{
public:
	void m( int nugget );
};

extern const FieldParse Rva0059AB00FieldParse;

class Rva0059AB00 : public BfmeAttackNuggetBase
{
public:
	static void parse( INI *ini, Gen_00489270 *list );

	__forceinline Rva0059AB00()
	{
		m_24 = 0;
		m_04 = 0x11;
		m_0C = 0;
		m_20 = -1;
		m_09 = 1;
	}

private:
	int m_04;
	char m_08;
	char m_09;
	int m_0C;
	char m_gap[ 0x10 ];
	int m_20;
	int m_24;
};

// ?parse@Rva0059AB00@@SAXPAVINI@@PAVGen_00489270@@@Z
void Rva0059AB00::parse( INI *ini, Gen_00489270 *list )
{
	Rva0059AB00 *nugget = new Rva0059AB00;
	ini->initFromINI( nugget, &Rva0059AB00FieldParse );
	list->m( (int)nugget );
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?parse@Rva0059AB00@@SAXPAVINI@@PAVGen_00489270@@@Z" )();
// ?createButtonFlashTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createButtonFlashTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?parse@Rva0059AB00@@SAXPAVINI@@PAVGen_00489270@@@Z" )();
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0110C62C, read from the retail image: name, parser, user data, offset.
extern "C" void * const __identifier("?Rva0059AB00FieldParse@@3UFieldParse@@B")[4] =
{
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
