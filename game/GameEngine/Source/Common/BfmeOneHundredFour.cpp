// Two sibling record copies with three names each.

extern "C" char *strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

class BfmeRecOA
{
public:
	int m_bfmeGap;								// +0x000
	int m_bfmeId;								// +0x004
	char m_bfmeName[82];						// +0x008
	char m_bfmeSecond[205];						// +0x05a
	char m_bfmeThird[64];						// +0x127
};

class BfmeRecOB
{
public:
	int m_bfmeGap;								// +0x00
	int m_bfmeId;								// +0x04
	int m_bfmeGap2;								// +0x08
	char m_bfmeName[31];						// +0x0c
	char m_bfmeSecond[51];						// +0x2b
	char m_bfmeThird[64];						// +0x5e
};

void bfmeCopyRec(int unused, const BfmeRecOA *src, BfmeRecOB *dst)
{
	dst->m_bfmeId = src->m_bfmeId;

	strcpy(dst->m_bfmeName, src->m_bfmeName);
	strcpy(dst->m_bfmeSecond, src->m_bfmeSecond);
	strcpy(dst->m_bfmeThird, src->m_bfmeThird);
}

void bfmeCopyRecAgain(int unused, const BfmeRecOA *src, BfmeRecOB *dst)
{
	dst->m_bfmeId = src->m_bfmeId;

	strcpy(dst->m_bfmeName, src->m_bfmeName);
	strcpy(dst->m_bfmeSecond, src->m_bfmeSecond);
	strcpy(dst->m_bfmeThird, src->m_bfmeThird);
}
