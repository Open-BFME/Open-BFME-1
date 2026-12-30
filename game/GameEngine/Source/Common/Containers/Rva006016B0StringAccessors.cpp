// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

class Rva006016B0
{
public:
	AsciiString getString();

private:
	unsigned char m_beforeString[0x48];
	AsciiString m_string;
};

AsciiString Rva006016B0::getString()
{
	return m_string;
}
