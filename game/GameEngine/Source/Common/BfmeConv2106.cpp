// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /Ob0 /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
#include "Common/GameMemory.h"
#include "Common/Overridable.h"

void __cdecl operator delete[](void *p);

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@SnowManager@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@SnowManager@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?updateIniSettings@SnowManager@@UAEXXZ" )() throw( ... );

class BfmeOverride1137
{
public:
	virtual void bfmeDeleteZB(int flag) = 0;

	const Overridable *m_bfme04ZB;
};

class WeatherSetting;

template <class T> class OVERRIDE
{
public:
	T *ptr;
};

extern OVERRIDE<WeatherSetting> TheWeatherSetting;

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
};

static __forceinline BfmeOverride1137 *bfmeWalkZB(BfmeOverride1137 *p)
{
	if (p->m_bfme04ZB == 0)
		return p;

	return (BfmeOverride1137 *)p->m_bfme04ZB->getFinalOverride();
}

class BfmeHostZB : public SubsystemInterface
{
public:
	virtual ~BfmeHostZB();

	unsigned char m_bfme04ZB[4];
	char *m_bfme08ZB;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?init@SnowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?reset@SnowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?updateIniSettings@SnowManager@@UAEXXZ" )
};

BfmeHostZB::~BfmeHostZB()
{
	operator delete[](m_bfme08ZB);

	m_bfme08ZB = 0;

	BfmeOverride1137 *g = (BfmeOverride1137 *)TheWeatherSetting.ptr;

	if (g != 0)
	{
		const Overridable *n = g->m_bfme04ZB;

		if ((n != 0 ? (BfmeOverride1137 *)n->getFinalOverride() : g) != 0)
		{
			BfmeOverride1137 *ov = (n != 0 ? (BfmeOverride1137 *)n->getFinalOverride() : g);

			if (ov != 0)
				ov->bfmeDeleteZB(1);

			TheWeatherSetting.ptr = 0;
		}
	}
}
