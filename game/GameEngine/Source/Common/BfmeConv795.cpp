// cl: /MD
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>

struct BfmeThingDYA
{
	void bfmeGoDYA(void *a);
	unsigned char m_bfmeHead[0x20];
	unsigned char m_bfmeFlags;
	unsigned char m_bfmePadA[3];
	int m_bfmeX;
	void *m_bfmeA;
	int m_bfmeT;
};

void BfmeThingDYA::bfmeGoDYA(void *a)
{
	m_bfmeFlags |= 4;
	m_bfmeA = a;
	m_bfmeT = timeGetTime();
	m_bfmeX = -1;
}

char g_bfmeInitDYB = 0;				// retail 0x012ED8B0
extern int g_bfmeT0DYB;				// 0x012ED8A0 shares a home with g_bfmeStartDYB
int g_bfmeAccDYB = 0;				// retail 0x012ED8A4
extern unsigned __int64 g_bfmeStartDYB;
unsigned __int64 g_bfmeElapsedDYB = 0;		// retail 0x012ED8A8

void bfmeGoDYB()
{
	if (!g_bfmeInitDYB)
	{
		g_bfmeInitDYB = 1;
		g_bfmeT0DYB = timeGetTime();
		g_bfmeAccDYB = 0;
	}
}

void Rva001057C0()
{
	if (g_bfmeInitDYB)
	{
		g_bfmeInitDYB = 0;
		g_bfmeElapsedDYB +=
			static_cast<unsigned __int64>(static_cast<unsigned int>(timeGetTime())) -
			g_bfmeStartDYB;
	}
}
struct BfmeThingDYC
{
	void bfmeGoDYC(void *a);
	unsigned char m_bfmeHead[0x18];
	void *m_bfmeP;
};

void BfmeThingDYC::bfmeGoDYC(void *a)
{
	if (m_bfmeP)
	{
		fputs(static_cast<const char *>(a), static_cast<FILE *>(m_bfmeP));
		fflush(static_cast<FILE *>(m_bfmeP));
	}
}
