// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/gameinfo /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME5: a destructor at retail 0x00075D70, 106 bytes.  Two bases: the
// array member goes first, then the second base restores its vftable, then the
// first base's string is released.  The null test before the vftable store is
// the this-adjustment to a base that does not sit at offset zero.

#include "Common/INI.h"
#include "GameNetwork/GameInfo.h"
extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);

extern "C" void *bfmeVftableBZ[];

class StringBaseNarrowBZ
{
protected:
	__forceinline ~StringBaseNarrowBZ() { union { void (*raw)(); void (StringBaseNarrowBZ::*call)(); } u; u.raw = __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ"); (this->*u.call)(); }

	char *m_bfmeNarrowBZ;
};

class AsciiStringBZ : public StringBaseNarrowBZ
{
public:
	~AsciiStringBZ(void)
	{
	}
};

class BfmeFirstBZ
{
public:
	~BfmeFirstBZ(void)
	{
	}

	char m_bfmePadABZ[0x3c];
	AsciiStringBZ m_bfmeNameBZ;
	char m_bfmePadBBZ[0x18];
};

class BfmeSecondBZ
{
public:
	~BfmeSecondBZ(void)
	{
		m_bfmeVfptrBZ = bfmeVftableBZ;
	}

	void *volatile m_bfmeVfptrBZ;
};

class BfmeOwnerBZ : public BfmeFirstBZ, public BfmeSecondBZ
{
public:
	~BfmeOwnerBZ(void);

	GameSlot m_bfmeElemsBZ[8];
};

BfmeOwnerBZ::~BfmeOwnerBZ(void)
{
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z")() throw(...);
extern "C" int __cdecl _purecall( void );
extern "C" int __cdecl _purecall( void );
extern "C" int __cdecl _purecall( void );
extern "C" void __identifier("??_GGen_dtor_00192770@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?rva001916f0@BfmeOwnCP@@QAE_NPAX0@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00450520@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00450550@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00194120@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?parse@LibraryMapsParser@@QAE_NAAVDataChunkInput@@PAVDataChunkInfo@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00351010@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?parse@Rva0035DF10ScriptParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")() throw(...);
// retail 0x01073744: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * bfmeVftableBZ[4] =
{
	(void *)__identifier("?bfmeGoDMB@BfmeThingDMB@@QAEPAXE@Z"),
	(void *)_purecall,
	(void *)_purecall,
	(void *)_purecall
};
// retail 0x0109BFC8: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * _bfmeVftXB[2] =
{
	(void *)__identifier("??_GGen_dtor_00192770@@UAEPAXI@Z"),
	(void *)__identifier("?rva001916f0@BfmeOwnCP@@QAE_NPAX0@Z")
};
// retail 0x010F5E84: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * g_Va010F5E84[2] =
{
	(void *)__identifier("??_GGen_dtor_00450520@@UAEPAXI@Z"),
	(void *)__identifier("?invoke@Rva00450550@@QAEXXZ")
};
// retail 0x0109C030: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * g_Va0109C030[2] =
{
	(void *)__identifier("??_GGen_dtor_00194120@@UAEPAXI@Z"),
	(void *)__identifier("?parse@LibraryMapsParser@@QAE_NAAVDataChunkInput@@PAVDataChunkInfo@@@Z")
};
// retail 0x010E84E4: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern "C" void * g_Va010E84E4[2] =
{
	(void *)__identifier("??_GGen_dtor_00351010@@UAEPAXI@Z"),
	(void *)__identifier("?parse@Rva0035DF10ScriptParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")
};
