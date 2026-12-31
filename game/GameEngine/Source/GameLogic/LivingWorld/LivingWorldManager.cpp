// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
// stlport
//
// FILE: LivingWorldManager.cpp -- the singleton, and two map entries at the end.
//
// The singleton the class's own TU owns, per EA's convention
// (`GameClient *TheGameClient = NULL;` in GameClient.cpp:210). Retail links the
// definition into whichever object holds it, so the image has no symbol for it;
// only the class name and the address are proven.
//
// Identity (build/report_0x012F1028.md, section "0x012F706C -- The
// LivingWorldManager"):
//   * GameEngine::init site RVA 0x00079CAC pushes the literal
//     "TheLivingWorldManager" (0x010762FC, the image's only occurrence of that
//     string and its only xref) into a BFMERetailAsciiString and then pushes
//     0x012F706C as the `T*&` first argument of
//     `??$initSubsystem@VLivingWorldManager@@` (RVA 0x00074810), whose
//     `mov [esi],edi` at RVA 0x00074839 is the store. That is the top evidence
//     tier of docs/naming_evidence.md: the EA literal names the global at its
//     own address.
//   * The class, not just the variable: the ctor called at that site installs
//     vtable 0x01116BFC, and that block's secondary `name()` virtual returns
//     the literal "LivingWorldManager" at 0x01116C28, followed by EA's
//     method-qualified "POTENTIAL DESYNC: Forced into EnterLogic State.
//     (LivingWorldManager::update)" -- the primary slot 5 that literal
//     describes.
//   * EA wrote the variable name into its own assertion:
//     LivingWorldObjectParser00614F50.cpp:93 throws
//     INIException(3, "TheLivingWorldManager==NULL").
//
// Type `LivingWorldManager *`: 676-byte pointee (`operator new(0x2A4)`), vtable
// at +0, with the LivingWorldMapInfo record at +0x0C (INILivingWorld.cpp:27-30)
// the ctor initialises at +0x194. Retail .data at 0x012F706C holds four zero
// bytes, so the NULL-initialised singleton is .bss.

#define NULL 0

class LivingWorldManager;

LivingWorldManager *TheLivingWorldManager = NULL;

// Entries of a map keyed by a string. Retail has the constructor of one such entry in this
// file's block and no call to it. Its four-byte value type is not known; see
// identity_evidence/shared-copies-to-their-files.md.
#include <map>
#include "StringInline.h"
bool operator<( const AsciiString &a, const AsciiString &b );
enum Rva0060F7E0Mapped {};
typedef _STL::map<AsciiString, Rva0060F7E0Mapped> Rva0060F7E0Map;

// ?useRva0060F7E0Map@@YAXAAV?$map@VAsciiString@@W4Rva0060F7E0Mapped@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva0060F7E0Mapped@@@_STL@@@4@@_STL@@ABVAsciiString@@@Z absent-from-retail
void useRva0060F7E0Map( Rva0060F7E0Map &table, const AsciiString &key )
{
	table[ key ];
}

enum Rva0060F820Mapped {};
typedef _STL::map<AsciiString, Rva0060F820Mapped> Rva0060F820Map;

// ?useRva0060F820Map@@YAXAAV?$map@VAsciiString@@W4Rva0060F820Mapped@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva0060F820Mapped@@@_STL@@@4@@_STL@@ABVAsciiString@@@Z absent-from-retail
void useRva0060F820Map( Rva0060F820Map &table, const AsciiString &key )
{
	table[ key ];
}
