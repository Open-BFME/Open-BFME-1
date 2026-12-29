// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib

#include <stddef.h>
#include "Common/UnicodeString.h"

inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class Rva005127A0InGameChat
{
public:
	bool handle(UnicodeString text, int channel);
// Nothing defines this name; its pin is the five-byte ILT ?j_00010c6c@@YAXXZ
// (game/gen_small/thunks_007.cpp, matched gen-thunk, target 0x00912170), so bind it there.
#pragma comment(linker, "/alternatename:?handle@Rva005127A0InGameChat@@QAE_NVUnicodeString@@H@Z=?addEntry@AptInGameChat@@QAE_NVUnicodeString@@H@Z")

};

extern Rva005127A0InGameChat *g_Rva005127A0InGameChat;

bool Rva005127A0Forward(UnicodeString text, int channel)
{
	if (!g_Rva005127A0InGameChat)
		return false;

	return g_Rva005127A0InGameChat->handle(text, channel);
}
