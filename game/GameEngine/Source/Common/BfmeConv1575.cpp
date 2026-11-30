// Open-BFME5 conversions.

extern "C" unsigned int __cdecl strlen(const char *text);

class BfmeStrVSF
{
public:
	void bfmeSetVSF(const char *text, int length);
	char *m_bfme00;
};

struct BfmeInfoVSF
{
	int m_bfme00;
	const char *m_bfme04;
	const char *m_bfme08;
};

// Retail 0x012ED4E9 (byte, set to 1 by bfmeApplyVSF) and 0x012ED4EC (4-byte
// string object) are zero at rest and nothing else in the tree defines them, so
// this TU owns both. The 12-byte object at 0x012ED4F0 is owned by
// StaticInit/Rva012ED4F0Global.cpp and stays a declaration here.
extern "C" char g_bfmeFlagVSF = 0;
extern "C" BfmeStrVSF g_bfmeNameVSF = { 0 };
extern "C" BfmeStrVSF g_bfmeHostVSF;

int bfmeApplyVSF(const BfmeInfoVSF *info)
{
	int length;

	g_bfmeFlagVSF = 1;

	if (info->m_bfme04 != 0)
		length = strlen(info->m_bfme04);
	else
		length = 0;

	g_bfmeNameVSF.bfmeSetVSF(info->m_bfme04, length);

	if (info->m_bfme08 != 0)
		length = strlen(info->m_bfme08);
	else
		length = 0;

	g_bfmeHostVSF.bfmeSetVSF(info->m_bfme08, length);

	return 1;
}
