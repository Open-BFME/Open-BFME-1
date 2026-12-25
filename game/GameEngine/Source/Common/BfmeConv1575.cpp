// cl: /O2 /MD /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include "ascii_string.h"
#include <string.h>

struct BfmeInfoVSF
{
	int m_bfme00;
	const char *m_bfme04;
	const char *m_bfme08;
};

// The four-byte globals at VA 0x012ED4EC and 0x012ED4F0 are AsciiString
// objects. Retail's 0x00C6A8F0 constructs the first and registers its
// cleanup. The neighboring initializer owns the second object.
extern "C" char g_bfmeFlagVSF = 0;
extern "C" { AsciiString g_bfmeNameVSF; }
extern "C" AsciiString g_bfmeHostVSF;

int bfmeApplyVSF(const BfmeInfoVSF *info)
{
	int length;

	g_bfmeFlagVSF = 1;

	if (info->m_bfme04 != 0)
		length = strlen(info->m_bfme04);
	else
		length = 0;

	g_bfmeNameVSF.StringBase<char>::set(info->m_bfme04, length);

	if (info->m_bfme08 != 0)
		length = strlen(info->m_bfme08);
	else
		length = 0;

	g_bfmeHostVSF.StringBase<char>::set(info->m_bfme08, length);

	return 1;
}
