// cl: /DNDEBUG /MD /O2 /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	AsciiString getNextQuotedAsciiString();
};

class BfmeObjD540
{
public:
	void bfmeGoD540(AsciiString s);
// Nothing defines this name; its pin is the five-byte ILT ?j_00033302@@YAXXZ
// (game/gen_small/thunks_024.cpp, matched gen-thunk, target 0x0080d540), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeGoD540@BfmeObjD540@@QAEXVAsciiString@@@Z=?addText@CreditsManager@@QAEXVAsciiString@@@Z")

};

void bfmeParseD780(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
{
	AsciiString s = ini->getNextQuotedAsciiString();
	((BfmeObjD540 *)instance)->bfmeGoD540(s);
}
