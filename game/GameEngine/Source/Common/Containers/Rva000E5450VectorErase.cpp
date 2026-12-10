// cl: /DNDEBUG /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <vector>

#include "ascii_string.h"
// ??1Rva000E5450Record@@QAE@XZ is pinned at 0x000E49E0 (symbols.csv), which game/GameEngine/Source/Common/MemberOffsetTailThunks.cpp already defines as the matched 8-byte body ?invoke@Rva000E49E0@@QAEXXZ (retail 0x000E49E0, 8 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:??1Rva000E5450Record@@QAE@XZ=?invoke@Rva000E49E0@@QAEXXZ")


struct Rva000E5450Record
{
	unsigned int word0;
	unsigned int word4;
	AsciiString name;

	Rva000E5450Record &operator=(const Rva000E5450Record &other)
	{
		word0 = other.word0;
		word4 = other.word4;
		name = other.name;
		return *this;
	}

	~Rva000E5450Record();
};

template Rva000E5450Record *_STL::vector<Rva000E5450Record,
	_STL::allocator<Rva000E5450Record> >::erase(
	Rva000E5450Record *, Rva000E5450Record *);
