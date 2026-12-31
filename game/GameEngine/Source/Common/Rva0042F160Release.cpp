// cl: /O2

#include "../../../Libraries/Source/WWVegas/WWLib/string_base.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
// Retail 0x0042F160 only releases its by-value argument, and calls 0x00887940 for it,
// StringBase<char>::releaseBuffer. The argument is a narrow string, whatever the ledger's
// name says; that name stays until a better one is proven.
class UnicodeString : public StringBase<char>
{
};

void __stdcall rva0042f160(UnicodeString)
{
}
