// cl: /DNDEBUG /MD /EHsc

class INI;

typedef void (*INIFieldParseProc)(INI *ini, void *instance, void *store, const void *userData);

#include "../../Include/Common/FieldParse.h"

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

class BfmeC1137
{
public:
	BfmeC1137();

private:
	unsigned char m_pad[0x40];
};

class INI
{
public:
	void initFromINI(void *what, const FieldParse *fieldParse);
};

class Gen_00489270
{
public:
	void m(int value);
};

// Retail .rdata VA 0x0110CAA4: an empty table, the terminator alone (16 B).
extern const FieldParse TheRva0059EB90FieldParse[] =
{
	{ 0, 0, 0, 0 }
};

// ?rva0059EB90@@YAXPAVINI@@PAVGen_00489270@@@Z
void rva0059EB90(INI *ini, Gen_00489270 *store)
{
	BfmeC1137 *item = new BfmeC1137;
	ini->initFromINI(item, TheRva0059EB90FieldParse);
	store->m((int)item);
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?rva0059EB90@@YAXPAVINI@@PAVGen_00489270@@@Z" )();
// ?createMainMenuSmallScaleDownTransition@@YAPAVTransition@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?createMainMenuSmallScaleDownTransition@@YAPAVTransition@@XZ" )()
{
	__identifier( "?rva0059EB90@@YAXPAVINI@@PAVGen_00489270@@@Z" )();
}
