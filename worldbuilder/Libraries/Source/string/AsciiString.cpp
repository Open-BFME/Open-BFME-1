// cl:
// The editor's AsciiString constructors that take a length (0x0001E964, 0x0001E995).
// Both only pass their arguments to the StringBase<char> constructor. They need the
// editor's header: with the game's, this file would also emit the inline
// ~StringBase and validate bodies, which no row here can claim.
#include "ascii_string.h"

AsciiString::AsciiString(const char *str, int len) : StringBase<char>(str, len)
{
}

AsciiString::AsciiString(const AsciiString &that, int start, int len) : StringBase<char>(that, start, len)
{
}
