// Open-BFME5 conversions.

extern "C" char __identifier( "?TheEmptyString@AsciiString@@2V1@A" )[];
#define g_bfmeEmptyUPA __identifier( "?TheEmptyString@AsciiString@@2V1@A" )

class BfmeStrUPA
{
public:
	void bfmeSetUPA(const char *s);
};

class BfmeThingUPA
{
public:
	BfmeStrUPA *bfmeGoUPA(BfmeStrUPA *out);
	char m_bfmePad[0x18];
	int m_bfmeMode;
	char m_bfmeText[4];
};

BfmeStrUPA *BfmeThingUPA::bfmeGoUPA(BfmeStrUPA *out)
{
	volatile int m_bfmeUnused = 0;
	if (m_bfmeMode == 1)
		out->bfmeSetUPA(m_bfmeText);
	else
		out->bfmeSetUPA(g_bfmeEmptyUPA);
	return out;
}

// The pinned empty-string literal (symbols.csv ?g_Rva0107301CEmptyString@@3QBDB,
// RVA 0x00C7301C); the census alias ?g_bfmeFmtUPB@@3PADA was a placeholder for
// it.  g_bfmeEmptyUPA is a different datum and keeps its own name.
extern const char g_Rva0107301CEmptyString[];

char *Rva007EBCA0(const char *record, const char *tag);
extern "C" void Rva007EEC30(void *r, char *out, void *c, const char *fmt);

class BfmeThingUPB
{
public:
	char bfmeGoUPB(void *a, char *out, void *c);
	char m_bfmePad[0x10];
	void *m_bfmeTable;
};

char BfmeThingUPB::bfmeGoUPB(void *a, char *out, void *c)
{
	char *r = Rva007EBCA0((const char *)m_bfmeTable, (const char *)a);
	if (!r) {
		*out = 0;
		return 0;
	}
	Rva007EEC30(r, out, c, g_Rva0107301CEmptyString);
	return 1;
}

// bfmeGoUPC (0x00990780) is Lua's sized lua_newtable: game/Libraries/Source/Lua/lapi.c.

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeGoUPA@BfmeThingUPA@@QAEPAVBfmeStrUPA@@PAV2@@Z" )();
// ?getCurrentReplayFilename@RecorderClass@@QAE?AVAsciiString@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?getCurrentReplayFilename@RecorderClass@@QAE?AVAsciiString@@XZ" )()
{
	__identifier( "?bfmeGoUPA@BfmeThingUPA@@QAEPAVBfmeStrUPA@@PAV2@@Z" )();
}

extern "C" void __cdecl __identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" )();
// ?bfmeSetUPA@BfmeStrUPA@@QAEXPBD@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?bfmeSetUPA@BfmeStrUPA@@QAEXPBD@Z" )()
{
	__identifier( "??0?$StringBase@D@@AAE@ABV0@@Z" )();
}
