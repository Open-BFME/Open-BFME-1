// Retail 0x0043DED0 is the removed InGameUI message(AsciiString, ...) layer.
// The carved body loads the by-value string at +8 and tail-jumps to the retail
// AsciiString releaseBuffer body at 0x00887940.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

void rva0043ded0( void *, AsciiString, ... )
{
}
