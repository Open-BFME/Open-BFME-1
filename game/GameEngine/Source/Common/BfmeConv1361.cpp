// Open-BFME5 conversions.

class BfmeMsgVHE
{
public:
	void bfmeSetVHE(void *k, int v);
	int m_bfme00;
	int m_bfme04;
	int m_bfme08;
	int m_bfme0c;
	char m_bfmePad[0xc];
	int m_bfme1c;
};

// Retail body at 0x007E8900 is BfmeThingRF::bfmeGoRF; declared here (no real
// header owns it) so this call spells its defining mangled name.
class BfmeThingRF
{
public:
	void *bfmeGoRF(void *key, void *fallback);
};

extern const char g_feslTransactionIdKey[4];

void __stdcall bfmeCopyVHE(BfmeMsgVHE *dst, BfmeMsgVHE *src)
{
	dst->m_bfme1c = src->m_bfme1c;
	int v = (int)(long)reinterpret_cast<BfmeThingRF *>(src)->bfmeGoRF(const_cast<char *>(g_feslTransactionIdKey), (void *)-1);
	if (v != -1)
		dst->bfmeSetVHE(const_cast<char *>(g_feslTransactionIdKey), v);
	dst->m_bfme04 = src->m_bfme04;
	dst->m_bfme08 = src->m_bfme08;
	dst->m_bfme0c = src->m_bfme0c;
}

struct BfmeParseVHG;

extern "C" __declspec(dllimport) int __cdecl atoi(const char *s);

struct BfmeFieldVHG
{
	char m_bfmePad[20];
};

class BfmeThingVHG
{
public:
	char m_bfmePad[0xb0];
	BfmeFieldVHG m_bfmeArr[64];
};

// Retail 0x01083270: the fields of one player slot.
struct BfmeParseVHG
{
	const char *m_token;
	void (*m_parse)(class INI *, void *, void *, const void *);
	const void *m_userData;
	int m_offset;
};

extern "C" void __identifier("?parseHuman@@YAXPAVINI@@PAX1PBX@Z")(class INI *, void *, void *, const void *);
extern "C" void __identifier("?parseComputer@@YAXPAVINI@@PAX1PBX@Z")(class INI *, void *, void *, const void *);
extern "C" void __identifier("?parseLoadAIScripts@@YAXPAVINI@@PAX1PBX@Z")(class INI *, void *, void *, const void *);
extern "C" void __identifier("?parseForcePlayerTeam@@YAXPAVINI@@PAX1PBX@Z")(class INI *, void *, void *, const void *);
extern "C" void __identifier("?Rva000C15A0ParseAsciiSet@@YAXPAVINI@@PAX1PBX@Z")(class INI *, void *, void *, const void *);
BfmeParseVHG g_bfmeParseVHG[] =
{
	{ "Human", __identifier("?parseHuman@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "Computer", __identifier("?parseComputer@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "LoadAIScripts", __identifier("?parseLoadAIScripts@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "ForcePlayerTeam", __identifier("?parseForcePlayerTeam@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "AllowedFactions", __identifier("?Rva000C15A0ParseAsciiSet@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ 0, 0, 0, 0 }
};

extern "C" void __identifier("?getNextToken@INI@@QAEPBDPBD@Z")() throw(...);
extern "C" void __identifier("?initFromINI@INI@@QAEXPAXPBUFieldParse@@@Z")() throw(...);
class BfmeIniVHG
{
public:
	__forceinline const char*bfmeNextTokenVHG( const char *sep )
	{
		union { void (*symbol)(); const char* (BfmeIniVHG::*member)( const char * ); } call;
		call.symbol = &__identifier("?getNextToken@INI@@QAEPBDPBD@Z");
		return (this->*call.member)( sep );
	}
	__forceinline void bfmeInitFromVHG( void *o, const BfmeParseVHG *p )
	{
		union { void (*symbol)(); void (BfmeIniVHG::*member)( void *, const BfmeParseVHG * ); } call;
		call.symbol = &__identifier("?initFromINI@INI@@QAEXPAXPBUFieldParse@@@Z");
		(this->*call.member)( o, p );
	}
};

void __cdecl bfmeGoVHG(BfmeIniVHG *ini, BfmeThingVHG *obj)
{
	int n = atoi(ini->bfmeNextTokenVHG(0)) - 1;
	ini->bfmeInitFromVHG(&obj->m_bfmeArr[n], g_bfmeParseVHG);
}

extern "C" unsigned strlen(const char *s);
#pragma intrinsic(strlen)

extern "C" void __identifier("?concat@?$StringBase@D@@QAEXPBDH@Z")() throw(...);
extern "C" void __identifier("?set@?$StringBase@D@@QAEXPBDH@Z")() throw(...);
class BfmeLayoutVHH
{
public:
	__forceinline void bfmeSetVHH(const char *s, int n)
	{
		union { void (*symbol)(); void (BfmeLayoutVHH::*member)(const char *, int); } call;
		call.symbol = &__identifier("?set@?$StringBase@D@@QAEXPBDH@Z");
		(this->*call.member)(s, n);
	}
	__forceinline void bfmeCatVHH(const char *s, int n)
	{
		union { void (*symbol)(); void (BfmeLayoutVHH::*member)(const char *, int); } call;
		call.symbol = &__identifier("?concat@?$StringBase@D@@QAEXPBDH@Z");
		(this->*call.member)(s, n);
	}
};

void __cdecl bfmeGoVHH(char d, BfmeLayoutVHH *s)
{
	char buf[2];
	s->bfmeSetVHH("CommandButtons/Command", 0x16);
	buf[0] = d + 0x31;
	buf[1] = 0;
	s->bfmeCatVHH(buf, strlen(buf));
}
