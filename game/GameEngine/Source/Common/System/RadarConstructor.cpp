// cl: /DNDEBUG /MD /EHsc
// Real C++ reconstruction of ??0Radar@@QAE@XZ (BFME Radar constructor).
//
// IDENTITY.  The body installs the same primary vftable (0x010888AC) the
// matched Radar::~Radar at 0x00107620 installs, and the Radar-as-SubsystemInterface
// view (0x01088880) that only a Radar constructor/destructor pair writes.  Its
// one caller is ??0W3DRadar@@QAE@XZ at 0x006C1D70 -- itself a matched real-C++
// body whose `class W3DRadar : public Radar' leaves the base construction
// implicit, so a matched caller names this symbol.  The name is kept; nothing
// about it is inferred.
//
// WHY NOT game/GameEngine/Source/Common/System/Radar.cpp.  That TU is the
// class home, but it compiles against inputs/reference/shims/radar/Common/Radar.h,
// whose layout is the ZH one: BFME stores m_radarForceOn at +0x09 (proved by the
// matched ?reset@Radar@@UAEXXZ at 0x001077A0) where the shim puts it at +0x0D,
// and its nested RadarEvent is a POD with no ctor/dtor.  Retail's constructor
// needs the BFME shape, so the declaration stays local here, as the sibling
// Radar destructor body (RadarDestructorThunk.cpp) already does.
//
// WHAT THE BYTES SHOW.  0x00107FE0 pushes the SEH frame, copies `this` into
// the saved ECX slot, inlines the Snapshot base constructor (the 0x01073744
// vftable store at +0x1F), calls the real SubsystemInterface constructor, then
// runs the 64-element m_event array through the STLport `eh vector constructor
// iterator' - ??_L@YGXPAXIHP6EX0@Z1@Z with size 0x50, count 0x40 and the
// element ctor/dtor pair.  That is what a member array of a CLASS type with an
// out-of-line ctor compiles to under /EHsc, and it is why the frame carries two
// EH state stores (byte 1 before the helper, byte 2 after) and an unwind
// funclet: state 1 destroys the constructed prefix, state 2 all 64 elements.
//
// The element is Radar::RadarEvent, nested as Zero Hour's Radar.h nests it: 0x50
// bytes, its ctor (0x001075E0) writes the reference pointer at +0x4C and its dtor
// (0x001075F0) releases it.  Retail's incremental-link thunk table places both
// nested names exactly and rules out the file-scope spelling; evidence in
// targets/game/reverse/identity_evidence/001075E0-radar-event.md.  The dtor is
// only declared here, so the array unwinds through RadarDestructorThunk.cpp's body.
//
// The constructor stores +0x1454/+0x1458 with 0xFFFF0001 and +0x145C/+0x1460
// with 0x0000FFFF, the same four words and the byte at +0x1464 the matched
// sibling 0x001073F0 writes on the same offsets.  Their meaning is not
// recovered, so they are named by address; the constants are the bytes.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001076C0Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?newMap@Radar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?queueTerrainRefresh@Radar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?refreshTerrain@Radar@@UAEXPAVTerrainLogic@@@Z")() throw(...);
extern "C" void __identifier("?reset@Radar@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@Rva001077D0Radar@@QAEXXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
	BFME_TABLE_BASE
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
// novtable so this TU references the pinned vftable instead of emitting one.
class __declspec(novtable) SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

private:
	unsigned int m_name;
public:
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct RadarCoord3D
{
	float m_x, m_y, m_z;
};

struct Region3D
{
	RadarCoord3D m_lo, m_hi;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Radar.h
// with the BFME member offsets retail's own bodies read.
class Radar : public Snapshot, public SubsystemInterface
{
public:
	Radar();
	virtual ~Radar();

protected:
	// BFME's radar event: 0x50 bytes with a ref-counted payload at +0x4C.
	struct RadarEvent
	{
		int m_type;
		bool m_active;
		unsigned char m_unmodeled008[ 0x47 ];
		void *m_reference;

		// 0x001075E0: mov eax,ecx / mov dword ptr [eax+0x4c],0 / ret
		RadarEvent() : m_reference( 0 ) {}

		// 0x001075F0, the matched body in RadarDestructorThunk.cpp
		~RadarEvent();
	};

	void clearAllEvents( void );				///< the matched body at 0x001076F0

	// +0x0C and +0x0D are the two bytes retail's constructor clears.  They are
	// NOT the hide/force-on pair: the matched ?reset@Radar@@UAEXXZ at 0x001077A0
	// clears +0x09, which is where the ZH source's m_radarForceOn lives in BFME.
	// Nothing else in the tree names these two, so they stay address-derived.
	bool m_bfme000c;							///< +0x0C
	bool m_bfme000d;							///< +0x0D
	void *m_objectList;						///< +0x10, the list deleteListResources walks second
	void *m_localObjectList;					///< +0x14, and first (0x00106A90)
	float m_terrainAverageZ;					///< +0x18
	float m_waterAverageZ;					///< +0x1C
	float m_xSample;							///< +0x20
	float m_ySample;							///< +0x24
	RadarEvent m_event[ 64 ];					///< +0x28, 0x50 bytes each
	unsigned int m_unmodeled1428[ 4 ];		///< +0x1428, owned by clearAllEvents
	void *m_radarWindow;						///< +0x1438 (matched isRadarWindow)
	Region3D m_mapExtent;					///< +0x143C (matched newMap)
	unsigned int m_bfme1454;					///< +0x1454
	unsigned int m_bfme1458;					///< +0x1458
	unsigned int m_bfme145c;					///< +0x145C
	unsigned int m_bfme1460;					///< +0x1460
	bool m_bfme1464;							///< +0x1464
	unsigned int m_bfme1468;					///< +0x1468
public:
	BFME_TABLE_SLOT( tableSlot04, Snapshot, "?refreshTerrain@Radar@@UAEXPAVTerrainLogic@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, Snapshot, "?queueTerrainRefresh@Radar@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, Snapshot, "?newMap@Radar@@UAEXPAVTerrainLogic@@@Z" )
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	BFME_TABLE_SLOT( table2Slot01, SubsystemInterface, "?Rva001076C0Empty@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?reset@Radar@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?update@Rva001077D0Radar@@QAEXXZ" )
};

// ??0Radar@@QAE@XZ
Radar::Radar( void )
{

	m_bfme1454 = 0xFFFF0001;
	m_bfme1458 = 0xFFFF0001;

	m_radarWindow = 0;
	m_objectList = 0;
	m_localObjectList = 0;
	m_bfme000c = false;
	m_bfme000d = false;
	m_terrainAverageZ = 0.0f;
	m_waterAverageZ = 0.0f;
	m_xSample = 0.0f;
	m_ySample = 0.0f;
	m_mapExtent.m_lo.m_x = 0.0f;
	m_mapExtent.m_lo.m_y = 0.0f;
	m_mapExtent.m_lo.m_z = 0.0f;
	m_mapExtent.m_hi.m_x = 0.0f;
	m_mapExtent.m_hi.m_y = 0.0f;
	m_mapExtent.m_hi.m_z = 0.0f;
	m_bfme145c = 0x0000FFFF;
	m_bfme1460 = 0x0000FFFF;
	m_bfme1464 = false;
	m_bfme1468 = 0;

	// clear the radar events
	clearAllEvents();

}  // end Radar
