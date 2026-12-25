// cl: /EHs-c-
//
// Two heap allocations followed by a constructor -- MSVC 7.1's whole `new T`
// sequence, and nothing else.
//
// 0x005EA530 (34 bytes):
//
//     push esi / push 0xB0 / mov esi,ecx / call ??2@YAPAXI@Z / add esp,4
//     test eax,eax / je NULL / push esi / mov ecx,eax / call <CTOR>
//     pop esi / ret
//     NULL: xor eax,eax / pop esi / ret
//
// WHAT THE BYTES SHOW.  `operator new` is called with a literal size, its
// result is tested, and on success it becomes the `this` of a __thiscall
// constructor whose one argument is the RECEIVER OF THIS FUNCTION.  That
// null-test-then-construct, with a `xor eax,eax` arm that returns the null the
// allocator gave back, is exactly what MSVC 7.1 emits for `new T(args)` under
// the non-throwing operator new this image links -- the source contains no test
// of its own.  0xB0 is `sizeof(T)`, and the object being constructed is
// returned unchanged, so the whole body is `return new T(this);`.
//
// 0x0060CD80 (56 bytes) allocates 0x74 the same way and then does two more
// things with the result:
//
//     ... new (0x74) ... / mov esi,eax  (or esi=0)
//     mov ecx,[esp+8] / push <TABLE> / push esi
//     call ?initFromINI@INI@@QAEXPAXPBUFieldParse@@@Z
//     mov eax,[<GLOBAL>] / mov [eax+0x28C],esi / pop esi / ret
//
// `initFromINI` is already in the ledger at 0x008520A0 and is __thiscall on an
// `INI *`; the receiver it gets is this function's only stack argument, so this
// is an INI block handler.  Its two pushed arguments are the fresh object and a
// .rdata address -- a `FieldParse` table -- in that order.  Then a global
// pointer is loaded and the fresh object is parked at +0x28C of whatever it
// points at.  The `eb 02 / xor esi,esi` merge is the same allocator null arm as
// above, here folded into a register rather than duplicated returns because the
// tail is shared.
//
// EXCEPTION FLAGS ARE EVIDENCE.  Under the project default (`-EHsc-`, which cl
// reads as EHs ON) both bodies gain a three-push fs:[0] frame and, in
// 0x0060CD80, an EH-state store around the constructed object -- 62 and 50
// bytes of difference.  Retail has neither, hence this file's `/EHs-c-`.
//
// WHICH INI KEY REACHES 0x0060CD80 IS READ OUT OF THE EXE.  The
// LivingWorldMapInfo block (parsed by 0x0060D6B0) has a 71-entry FieldParse
// table at 0x01116000, and its `EyeTower` entry points here; the .rdata address
// this body pushes is that key's own four-field sub-table -- PupilAnimObject,
// PupilBeamAnimObject, EyeDecalAnimObject, EyeDecalBeamAnimObject
// (docs/ini_schema.md). Hence the name: this is the `EyeTower = ` handler, and
// the global it parks the parsed block in at +0x28C is the map-info singleton.
//
// THE REST IS NOT RECOVERED.  0x005EA530 has no INI reach and keeps its
// address-derived name, as do both constructors (pinned by the addresses their
// REL32s resolve to), the FieldParse table and the global (DIR32 operands
// copied from retail); `char m_body[]` carries only the size `operator new`
// was asked for.

class U4Made005EA530;
class U4Maker005EA530
{
public:
	U4Made005EA530 *make( void );
};

class U4Made005EA530
{
public:
	U4Made005EA530( U4Maker005EA530 *owner );
	char m_body[ 0xB0 ];
};

U4Made005EA530 *U4Maker005EA530::make( void )
{
	return new U4Made005EA530( this );
}

#include "../../Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINI( void *what, const FieldParse *parse );

	static void parseAsciiString( INI *ini, void *instance, void *store, const void *userData );
};

class U4Thing0060CD80
{
public:
	U4Thing0060CD80();
	char m_body[ 0x74 ];
};

// retail 0x012F706C: the map-info singleton, which is EA's `LivingWorldManager
// *TheLivingWorldManager`, defined once in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldManager.cpp.  The
// only member this TU needs is the EyeTower block parked at +0x28C, reached
// through the local view BfmeGameCW.
class BfmeGameCW
{
public:
	char m_pad[ 0x28C ];
	U4Thing0060CD80 *m_thing;
};

class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
extern const FieldParse g_u4FieldParse0060CD80[];

void parseEyeTower( INI *ini )
{
	U4Thing0060CD80 *thing = new U4Thing0060CD80;
	ini->initFromINI( thing, g_u4FieldParse0060CD80 );
	reinterpret_cast< BfmeGameCW * >( TheLivingWorldManager )->m_thing = thing;
}

// Retail .rdata VA 0x01115FA0 (80 B), the table parseEyeTower hands to
// INI::initFromINI: four AsciiString object names at +0x04..+0x10, closed by the
// all-zero 16-byte FieldParse.  All four keywords occur exactly once as
// standalone strings in the image (0x01115F88, 0x01115F70, 0x01115F58,
// 0x01115F3C) and every parser slot is ?parseAsciiString@INI's ILT 0x00C51EE0.
// Retail .rdata at 0x01116000, immediately after this table's terminator, is the
// 71-entry LivingWorldMapInfo table whose EyeTower entry reaches 0x0060CD80, so
// this is that key's own four-field sub-table -- see
// targets/game/reverse/identity_evidence/010F76AC-g_010F76AC.md.
const FieldParse g_u4FieldParse0060CD80[] =
{
	{ "PupilAnimObject", INI::parseAsciiString, 0, 0x04 },
	{ "PupilBeamAnimObject", INI::parseAsciiString, 0, 0x08 },
	{ "EyeDecalAnimObject", INI::parseAsciiString, 0, 0x0C },
	{ "EyeDecalBeamAnimObject", INI::parseAsciiString, 0, 0x10 },
	{ 0, 0, 0, 0 }
};

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0U4Made005EA530@@QAE@PAVU4Maker005EA530@@@Z=??0Rva005EA560@@QAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:??0U4Thing0060CD80@@QAE@XZ=??0LivingWorldEyeTower@@QAE@XZ")
