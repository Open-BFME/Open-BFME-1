// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: PartTheHeavensUpdate::friend_newModuleData factory.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class INI;
class ModuleData;

void *__cdecl operator new(unsigned int);
void __cdecl operator delete(void *);

struct Rva0006AA90Element;

class Rva0006AA90Vector
{
public:
	Rva0006AA90Vector()
	{
		m_start = 0;
		m_finish = 0;
		m_end = 0;
	}

	Rva0006AA90Element *end() const { return m_finish; }

	Rva0006AA90Element *m_start;
	Rva0006AA90Element *volatile m_finish;
	Rva0006AA90Element *m_end;
	unsigned char m_padding;
	unsigned char m_flag;
	unsigned char m_reserved[2];
};

class Rva0006A3C0
{
public:
	Rva0006A3C0()
		: m_field0( 0 )
		, m_field4( 0 )
		, m_points()
	{
	}

	~Rva0006A3C0();

	int m_field0;
	int m_field4;
	Rva0006AA90Vector m_points;
};

class Rva0006AB10Curve
{
public:
	void set(float time, float value, int inTangent, int outTangent);

	int m_field0;
	int m_field4;
	Rva0006AA90Vector m_points;
	Rva0006AA90Element *m_current;
};

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Rva000299E10String
{
public:
	Rva000299E10String() {}
	~Rva000299E10String() {}

	AsciiString m_name;
};

class Rva000299E10Record
{
public:
	Rva000299E10Record()
		: m_current( m_curve.m_points.end() )
	{
		m_tail3 = 0;
		m_tail2 = 0;
		m_tail1 = 0;
		m_tail0 = 0;
	}

	__forceinline ~Rva000299E10Record() {}

	Rva0006A3C0 m_curve;
	Rva0006AA90Element *m_current;
	int m_tail0;
	int m_tail1;
	int m_tail2;
	int m_tail3;
};

class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class PartTheHeavensUpdateModuleData : public Snapshot
{
public:
	PartTheHeavensUpdateModuleData();
	virtual ~PartTheHeavensUpdateModuleData();

private:
	int m_unnamed0;
	Rva000299E10String m_name;
	int m_opaque0c;
	Rva000299E10Record m_record0;
	Rva000299E10Record m_record1;
	Rva000299E10Record m_record2;
public:
	BFME_TABLE_SLOT( tableSlot01, Snapshot, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Snapshot, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Snapshot, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Snapshot, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Snapshot, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Snapshot, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, Snapshot, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, Snapshot, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, Snapshot, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Snapshot, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, Snapshot, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, Snapshot, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Snapshot, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, Snapshot, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, Snapshot, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Snapshot, "?Rva00113AA0@@YA_NXZ" )
};

PartTheHeavensUpdateModuleData::PartTheHeavensUpdateModuleData()
	: m_opaque0c(0)
{
	((Rva0006AB10Curve *)&m_record0.m_curve)->set(0.0f, 0.0f, 0, 0);
	((Rva0006AB10Curve *)&m_record1.m_curve)->set(0.0f, 1.0f, 0, 0);
	((Rva0006AB10Curve *)&m_record2.m_curve)->set(0.0f, 0.0f, 0, 0);
}

class MultiIniFieldParse;

// Retail's module-data factories reach INI through initFromINIMultiProc
// (0x00852130), which takes the class's buildFieldParse proc; the
// FieldParse-table overload this TU used to name lives at 0x008520A0.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	void initFromINIMultiProc(void *what,
		void (__cdecl *buildFieldParse)(MultiIniFieldParse &));
};

// The jump to Rva002999B0, whose address retail passes.
extern "C" void __identifier( "?j_000248a2@@YAXXZ" )() throw( ... );

class PartTheHeavensUpdate
{
public:
	static ModuleData *friend_newModuleData(INI *ini);
};

// ?friend_newModuleData@PartTheHeavensUpdate@@SAPAVModuleData@@PAVINI@@@Z
ModuleData *PartTheHeavensUpdate::friend_newModuleData(INI *ini)
{
	PartTheHeavensUpdateModuleData *data = new PartTheHeavensUpdateModuleData;
	if (ini)
		ini->initFromINIMultiProc(data, (void (__cdecl *)(MultiIniFieldParse &))&__identifier( "?j_000248a2@@YAXXZ" ));
	return (ModuleData *)data;
}
