// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: scalar-deleting destructors for the four concrete Vector3
// randomizers.  Their contiguous vtables at 0x011BC4B4..0x011BC508 name every
// class through the already-matched Get_Vector, Scale, and Clone slots; the
// matched constructors at 0x00B02150/0x00B02250/0x00B02350/0x00B02480 install
// those same tables.  The destructors themselves store the base table
// 0x0113E098 ([deleting dtor, five pure slots]): the inlined
// ~Vector3Randomizer overwrites the derived store, which is then dead.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Class_ID@Vector3HollowSphereRandomizer@@UBEIXZ")() throw(...);
extern "C" void __identifier("?Class_ID@Vector3SolidCylinderRandomizer@@UBEIXZ")() throw(...);
extern "C" void __identifier("?Class_ID@Vector3SolidSphereRandomizer@@UBEIXZ")() throw(...);
extern "C" void __identifier("?Clone@Vector3HollowSphereRandomizer@@UBEPAVVector3Randomizer@@XZ")() throw(...);
extern "C" void __identifier("?Clone@Vector3SolidBoxRandomizer@@UBEPAVVector3Randomizer@@XZ")() throw(...);
extern "C" void __identifier("?Clone@Vector3SolidCylinderRandomizer@@UBEPAVVector3Randomizer@@XZ")() throw(...);
extern "C" void __identifier("?Clone@Vector3SolidSphereRandomizer@@UBEPAVVector3Randomizer@@XZ")() throw(...);
extern "C" void __identifier("?Get_Maximum_Extent@Vector3SolidBoxRandomizer@@UAEMXZ")() throw(...);
extern "C" void __identifier("?Get_Maximum_Extent@Vector3SolidCylinderRandomizer@@UAEMXZ")() throw(...);
extern "C" void __identifier("?Get_Maximum_Extent@Vector3SolidSphereRandomizer@@UAEMXZ")() throw(...);
extern "C" void __identifier("?Get_Vector@Vector3HollowSphereRandomizer@@UAEXAAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Get_Vector@Vector3SolidBoxRandomizer@@UAEXAAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Get_Vector@Vector3SolidCylinderRandomizer@@UAEXAAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Get_Vector@Vector3SolidSphereRandomizer@@UAEXAAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Scale@Vector3HollowSphereRandomizer@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Scale@Vector3SolidBoxRandomizer@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Scale@Vector3SolidCylinderRandomizer@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Scale@Vector3SolidSphereRandomizer@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?field@Rva00B021D0FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?get@Rva00B02090FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva00B022A0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva00B023A0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva00B024F0FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva00B02500FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?value@Rva00B021C0Zero@@QBEHXZ")() throw(...);

class Vector3Randomizer
{
public:
	virtual ~Vector3Randomizer() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
};

class Vector3SolidBoxRandomizer : public Vector3Randomizer
{
public:
	virtual ~Vector3SolidBoxRandomizer();
	BFME_TABLE_SLOT( tableSlot01, Vector3Randomizer, "?value@Rva00B021C0Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot02, Vector3Randomizer, "?Get_Vector@Vector3SolidBoxRandomizer@@UAEXAAVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Vector3Randomizer, "?Get_Maximum_Extent@Vector3SolidBoxRandomizer@@UAEMXZ" )
	BFME_TABLE_SLOT( tableSlot04, Vector3Randomizer, "?Scale@Vector3SolidBoxRandomizer@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot05, Vector3Randomizer, "?Clone@Vector3SolidBoxRandomizer@@UBEPAVVector3Randomizer@@XZ" )
	BFME_TABLE_SLOT( tableSlot06, Vector3Randomizer, "?field@Rva00B021D0FieldAddress@@QAEPAHXZ" )
};

class Vector3SolidSphereRandomizer : public Vector3Randomizer
{
public:
	virtual ~Vector3SolidSphereRandomizer();
	BFME_TABLE_SLOT( tableSlot01, Vector3Randomizer, "?Class_ID@Vector3SolidSphereRandomizer@@UBEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, Vector3Randomizer, "?Get_Vector@Vector3SolidSphereRandomizer@@UAEXAAVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Vector3Randomizer, "?Get_Maximum_Extent@Vector3SolidSphereRandomizer@@UAEMXZ" )
	BFME_TABLE_SLOT( tableSlot04, Vector3Randomizer, "?Scale@Vector3SolidSphereRandomizer@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot05, Vector3Randomizer, "?Clone@Vector3SolidSphereRandomizer@@UBEPAVVector3Randomizer@@XZ" )
	BFME_TABLE_SLOT( tableSlot06, Vector3Randomizer, "?get@Rva00B022A0FloatField@@QBEMXZ" )
};

class Vector3HollowSphereRandomizer : public Vector3Randomizer
{
public:
	virtual ~Vector3HollowSphereRandomizer();
	BFME_TABLE_SLOT( tableSlot01, Vector3Randomizer, "?Class_ID@Vector3HollowSphereRandomizer@@UBEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, Vector3Randomizer, "?Get_Vector@Vector3HollowSphereRandomizer@@UAEXAAVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Vector3Randomizer, "?get@Rva00B02090FloatField@@QBEMXZ" )
	BFME_TABLE_SLOT( tableSlot04, Vector3Randomizer, "?Scale@Vector3HollowSphereRandomizer@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot05, Vector3Randomizer, "?Clone@Vector3HollowSphereRandomizer@@UBEPAVVector3Randomizer@@XZ" )
	BFME_TABLE_SLOT( tableSlot06, Vector3Randomizer, "?get@Rva00B023A0FloatField@@QBEMXZ" )
};

class Vector3SolidCylinderRandomizer : public Vector3Randomizer
{
public:
	virtual ~Vector3SolidCylinderRandomizer();
	BFME_TABLE_SLOT( tableSlot01, Vector3Randomizer, "?Class_ID@Vector3SolidCylinderRandomizer@@UBEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, Vector3Randomizer, "?Get_Vector@Vector3SolidCylinderRandomizer@@UAEXAAVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, Vector3Randomizer, "?Get_Maximum_Extent@Vector3SolidCylinderRandomizer@@UAEMXZ" )
	BFME_TABLE_SLOT( tableSlot04, Vector3Randomizer, "?Scale@Vector3SolidCylinderRandomizer@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot05, Vector3Randomizer, "?Clone@Vector3SolidCylinderRandomizer@@UBEPAVVector3Randomizer@@XZ" )
	BFME_TABLE_SLOT( tableSlot06, Vector3Randomizer, "?get@Rva00B024F0FloatField@@QBEMXZ" )
	BFME_TABLE_SLOT( tableSlot07, Vector3Randomizer, "?get@Rva00B02500FloatField@@QBEMXZ" )
};

// Keep retail out-of-line calls while allowing the identical complete
// destructor COMDATs emitted by v3_rnd.cpp to coexist.
inline __declspec(noinline) Vector3SolidBoxRandomizer::~Vector3SolidBoxRandomizer() {}
inline __declspec(noinline) Vector3SolidSphereRandomizer::~Vector3SolidSphereRandomizer() {}
inline __declspec(noinline) Vector3HollowSphereRandomizer::~Vector3HollowSphereRandomizer() {}
inline __declspec(noinline) Vector3SolidCylinderRandomizer::~Vector3SolidCylinderRandomizer() {}

void forceVector3RandomizerDeletingDestructors()
{
	Vector3SolidBoxRandomizer box;
	Vector3SolidSphereRandomizer solidSphere;
	Vector3HollowSphereRandomizer hollowSphere;
	Vector3SolidCylinderRandomizer cylinder;
}
