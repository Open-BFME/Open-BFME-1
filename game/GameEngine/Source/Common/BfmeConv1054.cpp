// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
#include "dx8wrapper.h"

// Open-BFME5 conversions.

extern void j_00008b39();
extern void j_00011897();
extern void j_00041de9();
extern void j_000410dd();
extern void j_0002ed75();
extern void j_00041c09();
extern void j_0003c9cf();
extern void j_00014556();
extern void j_000391a8();

struct BfmeA1054
{
	char m_bfmePad[0x50];
	int m_bfmeH;
	void (*volatile m_bfmeFn)(void);
	volatile int m_bfme58;
	volatile int m_bfme5c;
	int m_bfmeH6;
	void (*m_bfmeFn6)(void);
	int m_bfme68;
	int m_bfme6c;
	int m_bfmeH7;
	void (*m_bfmeFn7)(void);
	int m_bfme78;
	int m_bfme7c;
	int m_bfmeH8;
	void (*m_bfmeFn8)(void);
	int m_bfme88;
	int m_bfme8c;
};

struct BfmeB1054
{
	char m_bfmePad[0x20];
	int m_bfmeH;
	void (*volatile m_bfmeFn)(void);
	volatile int m_bfme28;
	volatile int m_bfme2c;
	int m_bfmeH3;
	void (*m_bfmeFn3)(void);
	int m_bfme38;
	int m_bfme3c;
	int m_bfmeH4;
	void (*m_bfmeFn4)(void);
	int m_bfme48;
	int m_bfme4c;
	int m_bfmeH5;
	void (*m_bfmeFn5)(void);
	int m_bfme58;
	int m_bfme5c;
};

int bfmeMake1054(int n);
void __stdcall bfmeTailA1054(BfmeA1054 *p);
void __stdcall bfmeTailB1054(BfmeB1054 *p);
void bfmeTailA1054Cdecl(BfmeA1054 *p);
void bfmeTailB1054Cdecl(BfmeB1054 *p);

void __stdcall bfmeGo1054A(BfmeA1054 *p)
{
	int h = bfmeMake1054(5);
	int z = 0;

	p->m_bfmeH = h;
	p->m_bfmeFn = j_00008b39;
	p->m_bfme58 = z;
	p->m_bfme5c = z;
	bfmeTailA1054(p);
}

void __stdcall bfmeGo1054B(BfmeB1054 *p)
{
	int h = bfmeMake1054(2);
	int z = 0;

	p->m_bfmeH = h;
	p->m_bfmeFn = j_00011897;
	p->m_bfme28 = z;
	p->m_bfme2c = z;
	bfmeTailB1054(p);
}

void bfmeTailB1054Impl(BfmeB1054 *p)
{
	int z = 0;
	p->m_bfmeH3 = bfmeMake1054(3);
	p->m_bfmeFn3 = j_00041de9;
	p->m_bfme38 = z;
	p->m_bfme3c = z;
	p->m_bfmeH4 = bfmeMake1054(4);
	p->m_bfmeFn4 = j_000410dd;
	p->m_bfme48 = z;
	p->m_bfme4c = z;
	p->m_bfmeH5 = bfmeMake1054(5);
	p->m_bfmeFn5 = j_00008b39;
	p->m_bfme58 = z;
	p->m_bfme5c = z;
	bfmeTailA1054Cdecl(reinterpret_cast<BfmeA1054 *>(p));
}

void bfmeTailA1054Impl(BfmeA1054 *p)
{
	int z = 0;
	p->m_bfmeH6 = bfmeMake1054(6);
	p->m_bfmeFn6 = j_0002ed75;
	p->m_bfme68 = z;
	p->m_bfme6c = z;
	p->m_bfmeH7 = bfmeMake1054(7);
	p->m_bfmeFn7 = j_00041c09;
	p->m_bfme78 = z;
	p->m_bfme7c = z;
	p->m_bfmeH8 = bfmeMake1054(8);
	p->m_bfmeFn8 = j_0003c9cf;
	p->m_bfme88 = z;
	p->m_bfme8c = z;
}

struct BfmeCategoryHead1054
{
	int m_key0;
	void (*m_callback0)(void);
	int m_zero08;
	int m_zero0c;
	int m_key1;
	void (*m_callback1)(void);
	int m_zero18;
	int m_zero1c;
	int m_key2;
	void (*m_callback2)(void);
	int m_zero28;
	int m_zero2c;
};

void bfmeCategoryHead1054(BfmeCategoryHead1054 *p)
{
	int z = 0;
	p->m_key0 = bfmeMake1054(z);
	p->m_callback0 = j_00014556;
	p->m_zero08 = z;
	p->m_zero0c = z;
	p->m_key1 = bfmeMake1054(1);
	p->m_callback1 = j_000391a8;
	p->m_zero18 = z;
	p->m_zero1c = z;
	p->m_key2 = bfmeMake1054(2);
	p->m_callback2 = j_00011897;
	p->m_zero28 = z;
	p->m_zero2c = z;
	bfmeTailB1054Cdecl(reinterpret_cast<BfmeB1054 *>(p));
}

class BfmeSubC1054
{
public:
	char m_bfmePad[4];
};

class BfmeD1054
{
};

// Retail's two calls go through ILTs 0x00012F5D and 0x000361CE, which jump to
// the matched BfmeSub1CC_EC3::copyMatrixAndGo (0x001B9C50) and
// Thing::rva00132200 (0x00132200).
struct Mat12;
class BfmeSub1CC_EC3
{
public:
	void copyMatrixAndGo(Mat12 *m, int a, int b);
};

class Matrix3D;
class Thing
{
public:
	void rva00132200(const Matrix3D *m);
};

class BfmeC1054
{
public:
	void bfmeGo1054C(BfmeD1054 *p, int b, int c);

	char m_bfmePad[0x64];
	BfmeSubC1054 m_bfmeSub;
};

void BfmeC1054::bfmeGo1054C(BfmeD1054 *p, int b, int c)
{
	((BfmeSub1CC_EC3 *)this)->copyMatrixAndGo((Mat12 *)p, b, c);
	((Thing *)p)->rva00132200((const Matrix3D *)&m_bfmeSub);
}

struct BfmeVt1054
{
	char m_bfmePad[0xb0];
	void (__stdcall *m_bfmeFn)(void *o, int a, int b);
};

struct BfmeE1054
{
	BfmeVt1054 *m_bfmeVt;
};

extern "C" unsigned int __identifier("?matrix_changes@DX8Wrapper@@1IA");
#define g_bfmeCount1054 (*(int *)&__identifier("?matrix_changes@DX8Wrapper@@1IA"))
extern unsigned int number_of_DX8_calls;

void bfmeGo1054E(int a, int b)
{
	g_bfmeCount1054++;

	BfmeE1054 *p = reinterpret_cast<BfmeE1054 *>(DX8Wrapper::_Get_D3D_Device8());

	p->m_bfmeVt->m_bfmeFn(p, a, b);
	number_of_DX8_calls++;
}
