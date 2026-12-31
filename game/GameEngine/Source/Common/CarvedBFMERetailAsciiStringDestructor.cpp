// cl: /DNDEBUG /MD /O2 /EHsc
// ?d_0000d828@@YAXXZ present-unmatched
// The carved thunk is the independently witnessed BFME-retail AsciiString
// destructor ILT at 0x0000D828 -> 0x0005EE90.
//
// BFMERetailAsciiString was a private copy of the string class in 217 files. They
// use AsciiString now. This name stays for generated game/gen_asm and
// game/gen_small sources, which call the destructor under it.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BFMERetailAsciiString : public AsciiString
{
public:
	~BFMERetailAsciiString();
};

// Select-any COMDAT, so a generated copy of the name does not collide with it.
inline __declspec(noinline) BFMERetailAsciiString::~BFMERetailAsciiString()
{
}

// ?forceBFMERetailAsciiStringDtorBFMERetailAsciiString@@YAXPAVBFMERetailAsciiString@@@Z absent-from-retail
void forceBFMERetailAsciiStringDtorBFMERetailAsciiString(BFMERetailAsciiString *object)
{
	object->BFMERetailAsciiString::~BFMERetailAsciiString();
}
