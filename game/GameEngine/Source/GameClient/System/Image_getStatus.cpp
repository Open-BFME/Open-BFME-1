// cl: /O2

#include "../../../Include/Common/ScalarTypes.h"

class Image
{
private:
	char m_unmodeled_00[0x30];
	UnsignedInt m_status;

public:
	UnsignedInt getStatus(void) const;
};

// ?getStatus@Image@@QBEIXZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in W3DDisplay.cpp.
inline __declspec(noinline) UnsignedInt Image::getStatus(void) const
{
	return m_status;
}

// ?forceImageGetStatus@@YAPAXXZ absent-from-retail
void *forceImageGetStatus()
{
	UnsignedInt (Image::*function)(void) const = &Image::getStatus;
	return *(void **)&function;
}
