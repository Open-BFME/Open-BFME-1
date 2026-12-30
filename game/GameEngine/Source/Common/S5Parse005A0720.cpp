// cl: /DNDEBUG /MD /EHsc
// ?s5parse005A0720@@YAXPAVINI@@PAUGen_00489270@@@Z at retail 0x005A0720.
//
// Retail allocates a 0x38-byte virtual definition record, fills its fields,
// parses its INI table, and registers it with the shared definition sink.
// The virtual base layout reproduces the vtable store at object offset zero.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GTextTypeTransition@@UAEPAXI@Z")() throw(...);

struct FieldParse;

class INI
{
public:
	void initFromINI(void *what, const FieldParse *table);
};

struct Gen_00489270
{
	void m(int value);
};

class Rva00489210
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( slot, Rva00489210, "??_GTextTypeTransition@@UAEPAXI@Z" )
	Rva00489210();
	int m_04;
	char m_08;
	char m_09;
	char m_0A;
	int m_0C;
};

struct S5ZeroPair
{
	int m_a;
	int m_b;
	S5ZeroPair() : m_a(0), m_b(0) {}
};

struct S5Built005A0720 : public Rva00489210
{
	int m_10;
	int m_14;
	int m_18;
	int m_1C;
	int m_20;
	int m_24;
	int m_28;
	S5ZeroPair m_2C;
	int m_34;

	S5Built005A0720()
	{
		m_10 = 0;
		m_14 = 30;
		m_04 = m_14;
		m_0C = 0;
		m_28 = -1;
		m_09 = 1;
		m_34 = 0;
	}
};

extern const FieldParse s5Table005A0720;

void s5parse005A0720(INI *ini, Gen_00489270 *sink)
{
	S5Built005A0720 *record = new S5Built005A0720;
	ini->initFromINI(record, &s5Table005A0720);
	record->m_04 = record->m_14;
	sink->m((int)record);
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?s5parse005A0720@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
// ?createTextTypeTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createTextTypeTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?s5parse005A0720@@YAXPAVINI@@PAUGen_00489270@@@Z" )();
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0110CD24, read from the retail image: name, parser, user data, offset.
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void * const __identifier("?s5Table005A0720@@3UFieldParse@@B")[12] =
{
	(void *)"StartFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x10,
	(void *)"EndFrame", (void *)&__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), (void *)0x0, (void *)0x14,
	(void *)0x0, (void *)0x0, (void *)0x0, (void *)0x0,
};
