// cl: -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/Common
// The WorldBuilder target keeps the engine's assertion paths; these are the
// editor's copies of AsciiString's out-of-line forwarders. Only the bodies whose
// WorldBuilder rows this file claims are defined: the verifier requires the
// compile's authored PROC set to equal the claimed set exactly, so each body is
// added with its row.
#include "ascii_string.h"
#include "string_base.h"

AsciiString &AsciiString::operator=(const char *str)
{
    StringBase<char>::set(str);
    return *this;
}

AsciiString &AsciiString::operator+=(const char *str)
{
    StringBase<char>::concat(str);
    return *this;
}

AsciiString &AsciiString::operator+=(const AsciiString &that)
{
    StringBase<char>::concat(that);
    return *this;
}
