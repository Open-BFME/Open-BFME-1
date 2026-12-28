// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport
//
// ??0CastleBehavior@@QAE@PAVThing@@PBVModuleData@@@Z, retail 0x00376250 (661 B,
// ret 8 at +0x290 then INT3).
//
// BFME 1 retail evidence: the body runs the matched FoundationAIUpdate
// constructor (0x002BA040), stores the four CastleBehavior vtables the matched
// destructor (0x003728E0, CastleBehaviorDestructorThunk.cpp) restores, and
// builds the members that destructor tears down, in its layout: scalars
// +0x9C..+0xB4, five pointer vectors at +0xB8..+0xE8, the set at +0xF4, the
// string at +0x100 and the map<int, unsigned int> at +0x108. It then gives the
// object a 10-high, 50 x 50 cylinder footprint through a temporary GeometryInfo
// (constructor 0x00100580, Object::lazySet 0x001D5C20, destructor 0x000FFCA0),
// clears the first three vectors and the set, runs the shared owned-object
// clear 0x00371120, marks +0xA4 when the module data's +0x1C string is
// non-empty, and wakes the module next frame.
//
// [BFME 2 donor] open-bfme-2 76f0baefa6
// Code/GameEngine/Source/GameLogic/Object/Behavior/CastleBehaviorCtor.cpp
// (BFME 2 0x003983D4, 329 B) supplied the statement order: initialiser list,
// vector clears, set reset, the owned-object clear, the pre-built-player flag,
// then setWakeFrame. BFME 1 adds the GeometryInfo footprint, which BFME 2 lacks.
//
// Codegen notes: the cleared vectors hold ObjectID (an enum, so STLport's
// clear copies element by element as retail does; a pointer element type
// takes the trivial-copy path), and the Object pointer is read into a local
// before the lazySet call, which loads ECX ahead of the &geometry argument
// as retail does.

#include <map>
#include <set>
#include <vector>

class Thing;
class ModuleData;


#include "../../../../Include/Common/ScalarTypes.h"


#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




#include "../../../../Include/Common/Enums/GeometryType.h"






#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?get@Rva002B9E30@@QAEPAV1@XZ" )() throw( ... );
extern "C" void __identifier( "?handle@Rva002B9F70@@WBE@AEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva002BAA30@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002b9e40@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeRunETC@BfmeHostETC@@QAEPAXPAX00000@Z" )() throw( ... );
extern "C" void __identifier( "?handle@FoundationAIUpdate@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002BA1E0@@QBEPAVObject@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva002BA390@FoundationAIUpdate@@UAEPAVObject@@PBVThingTemplate@@PBVCoord3D@@MPAVPlayer@@_N3@Z" )() throw( ... );
extern "C" void __identifier( "?loadPostProcess@Rva0036BAE0Update@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00372B00Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@Rva00375A00Owner@@QAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@CastleBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?startBuildingSound@DozerAIUpdate@@UAEXPBVAudioEventRTS@@W4ObjectID@@@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva002B9EA0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002BA160ChainedFloat@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?slot14@Rva002BAA40@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EC0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001B2AC0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119ed0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EE0@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119EF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f00@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f10@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f20@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119f30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F40ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F50ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F60ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F70ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F80ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119F90ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fa0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00119fb0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FC0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FD0Zero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FE0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00119FF0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A000ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A010ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A020ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A030ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A040ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A050ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A060ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A070ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a080@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a090@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0A0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0B0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0C0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a0d0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A0E0ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_002b9e10@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0011A100ReturnZero@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?check@Rva0036BD50Module@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_003702A0@@QAEXPAX@Z" )() throw( ... );

class GeometryInfo
{
public:
	GeometryInfo(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius);
	virtual ~GeometryInfo();

private:
	unsigned char m_data[0x58];
};

// The ledger names the 0x001D5C20 GeometryInfo install on Object lazySet.
class Object
{
public:
	void lazySet(void *geometry);
};

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

protected:
	const void *m_moduleData;
public:
	BFME_TABLE_BASE
	virtual void gen_dtor_00113f20Slot01() = 0;
	virtual void gen_dtor_00113f20Slot02() = 0;
	virtual void gen_dtor_00113f20Slot03() = 0;
	virtual void gen_dtor_00113f20Slot04() = 0;
	virtual void gen_dtor_00113f20Slot05() = 0;
	virtual void gen_dtor_00113f20Slot06() = 0;
	virtual void gen_dtor_00113f20Slot07() = 0;
	virtual void gen_dtor_00113f20Slot08() = 0;
	virtual void gen_dtor_00113f20Slot09() = 0;
	virtual void gen_dtor_00113f20Slot10() = 0;
	virtual void gen_dtor_00113f20Slot11() = 0;
	virtual void gen_dtor_00113f20Slot12() = 0;
	virtual void gen_dtor_00113f20Slot13() = 0;
	virtual void gen_dtor_00113f20Slot14() = 0;
};

class ObjectModule : public Gen_dtor_00113f20
{
protected:
	Object *m_object;
};

class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void behaviorModuleInterfaceSlot01() = 0;
	virtual void behaviorModuleInterfaceSlot02() = 0;
	virtual void behaviorModuleInterfaceSlot03() = 0;
	virtual void behaviorModuleInterfaceSlot04() = 0;
	virtual void behaviorModuleInterfaceSlot05() = 0;
	virtual void behaviorModuleInterfaceSlot06() = 0;
	virtual void behaviorModuleInterfaceSlot07() = 0;
	virtual void behaviorModuleInterfaceSlot08() = 0;
	virtual void behaviorModuleInterfaceSlot09() = 0;
	virtual void behaviorModuleInterfaceSlot10() = 0;
	virtual void behaviorModuleInterfaceSlot11() = 0;
	virtual void behaviorModuleInterfaceSlot12() = 0;
	virtual void behaviorModuleInterfaceSlot13() = 0;
	virtual void behaviorModuleInterfaceSlot14() = 0;
	virtual void behaviorModuleInterfaceSlot15() = 0;
	virtual void behaviorModuleInterfaceSlot16() = 0;
	virtual void behaviorModuleInterfaceSlot17() = 0;
	virtual void behaviorModuleInterfaceSlot18() = 0;
	virtual void behaviorModuleInterfaceSlot19() = 0;
	virtual void behaviorModuleInterfaceSlot20() = 0;
	virtual void behaviorModuleInterfaceSlot21() = 0;
	virtual void behaviorModuleInterfaceSlot22() = 0;
	virtual void behaviorModuleInterfaceSlot23() = 0;
	virtual void behaviorModuleInterfaceSlot24() = 0;
	virtual void behaviorModuleInterfaceSlot25() = 0;
	virtual void behaviorModuleInterfaceSlot26() = 0;
	virtual void behaviorModuleInterfaceSlot27() = 0;
	virtual void behaviorModuleInterfaceSlot28() = 0;
	virtual void behaviorModuleInterfaceSlot29() = 0;
	virtual void behaviorModuleInterfaceSlot30() = 0;
	virtual void behaviorModuleInterfaceSlot31() = 0;
	virtual void behaviorModuleInterfaceSlot32() = 0;
	virtual void behaviorModuleInterfaceSlot33() = 0;
	virtual void behaviorModuleInterfaceSlot34() = 0;
	virtual void behaviorModuleInterfaceSlot35() = 0;
	virtual void behaviorModuleInterfaceSlot36() = 0;
	virtual void behaviorModuleInterfaceSlot37() = 0;
	virtual void behaviorModuleInterfaceSlot38() = 0;
	virtual void behaviorModuleInterfaceSlot39() = 0;
	virtual void behaviorModuleInterfaceSlot40() = 0;
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModule() {}
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	virtual ~UpdateModule() {}

protected:
	void setWakeFrame(Object *object, UpdateSleepTime frame);

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_updateState;
};

class FoundationAIUpdateIface3
{
public:
	virtual void interface3Anchor() = 0;
public:
	BFME_TABLE_BASE
	virtual void foundationAIUpdateIface3Slot01() = 0;
	virtual void foundationAIUpdateIface3Slot02() = 0;
	virtual void foundationAIUpdateIface3Slot03() = 0;
	virtual void foundationAIUpdateIface3Slot04() = 0;
	virtual void foundationAIUpdateIface3Slot05() = 0;
	virtual void foundationAIUpdateIface3Slot06() = 0;
	virtual void foundationAIUpdateIface3Slot07() = 0;
};

class Gen_dtor_000b33c0
{
public:
	virtual ~Gen_dtor_000b33c0();

private:
	unsigned char m_data[0x6c];
};

class FoundationAIUpdate : public UpdateModule, public FoundationAIUpdateIface3
{
public:
	FoundationAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	virtual ~FoundationAIUpdate();

private:
	Gen_dtor_000b33c0 m_member;
	void *m_pendingFoundation;
	bool m_pendingFlag;
};

struct Gen_t_000ef440_k4
{
	int a[1];
	Gen_t_000ef440_k4();
	Gen_t_000ef440_k4(const Gen_t_000ef440_k4&);
	// Retail emits no out-of-line ??1Gen_t_000ef440_k4 (the 0x000EF440 body is the
	// enclosing _Rb_tree dtor), so the element dtor is trivial and inline.
	~Gen_t_000ef440_k4() {}
	Gen_t_000ef440_k4& operator=(const Gen_t_000ef440_k4&);
};

bool operator==(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);
bool operator<(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);

class Gen_00371120
{
public:
	void bfmeClear();
};

class CastleOwnedObject;

#include "../../../../Include/Common/ObjectID.h"





class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data(0), m_length(-1) {}
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
	int m_length;
};

// The module data's +0x1C AsciiString: empty when it has no buffer or the
// buffer's length word is zero.
struct CastleBehaviorStringData
{
	int m_refCount;
	unsigned short m_length;
};

struct CastleBehaviorModuleData
{
	unsigned char m_pad00[0x1c];
	CastleBehaviorStringData *m_preBuiltPlayer;

	bool isPreBuiltPlayerEmpty() const { return !m_preBuiltPlayer || !m_preBuiltPlayer->m_length; }
};

class CastleBehavior : public FoundationAIUpdate
{
public:
	CastleBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~CastleBehavior();

private:
	int m_at9c;
	int m_ata0;
	unsigned char m_ata4;
	unsigned char m_ata5;
	int m_ata8;
	unsigned char m_atac;
	int m_atb0;
	int m_atb4;
	_STL::vector<ObjectID> m_vectorB8;
	_STL::vector<ObjectID> m_vectorC4;
	_STL::vector<ObjectID> m_vectorD0;
	_STL::vector<CastleOwnedObject *> m_vectorDC;
	_STL::vector<CastleOwnedObject *> m_vectorE8;
	_STL::set<Gen_t_000ef440_k4> m_setF4;
	BFMERetailAsciiString m_string100;
	_STL::map<int, unsigned int> m_map108;
public:
	BFME_TABLE_SLOT( behaviorModuleInterfaceAnchor, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot12, BehaviorModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot34, BehaviorModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot37, BehaviorModuleInterface, "?m@Gen_002b9e10@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot39, BehaviorModuleInterface, "?check@Rva0036BD50Module@@QAEXH@Z" )
	BFME_TABLE_SLOT( behaviorModuleInterfaceSlot40, BehaviorModuleInterface, "?bfmeDispatch@Gen_003702A0@@QAEXPAX@Z" )
public:
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot01, Gen_dtor_00113f20, "?loadPostProcess@Rva0036BAE0Update@@UAEXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot02, Gen_dtor_00113f20, "?name@Rva00372B00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot03, Gen_dtor_00113f20, "?xfer@Rva00375A00Owner@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot04, Gen_dtor_00113f20, "?getModuleNameKey@CastleBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot05, Gen_dtor_00113f20, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot06, Gen_dtor_00113f20, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot07, Gen_dtor_00113f20, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot08, Gen_dtor_00113f20, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot09, Gen_dtor_00113f20, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot10, Gen_dtor_00113f20, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot11, Gen_dtor_00113f20, "?startBuildingSound@DozerAIUpdate@@UAEXPBVAudioEventRTS@@W4ObjectID@@@Z" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot12, Gen_dtor_00113f20, "?apply@Rva002B9EA0@@QAEXXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot13, Gen_dtor_00113f20, "?get@Rva002BA160ChainedFloat@@QBEMXZ" )
	BFME_TABLE_SLOT( gen_dtor_00113f20Slot14, Gen_dtor_00113f20, "?slot14@Rva002BAA40@@UAEXXZ" )
public:
	BFME_TABLE_SLOT( interface3Anchor, FoundationAIUpdateIface3, "?get@Rva002B9E30@@QAEPAV1@XZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot01, FoundationAIUpdateIface3, "?handle@Rva002B9F70@@WBE@AEXXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot02, FoundationAIUpdateIface3, "?invoke@Rva002BAA30@@QAEXXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot03, FoundationAIUpdateIface3, "?m@Gen_002b9e40@@QAE_NXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot04, FoundationAIUpdateIface3, "?bfmeRunETC@BfmeHostETC@@QAEPAXPAX00000@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot05, FoundationAIUpdateIface3, "?handle@FoundationAIUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot06, FoundationAIUpdateIface3, "?get@Rva002BA1E0@@QBEPAVObject@@XZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot07, FoundationAIUpdateIface3, "?rva002BA390@FoundationAIUpdate@@UAEPAVObject@@PBVThingTemplate@@PBVCoord3D@@MPAVPlayer@@_N3@Z" )
};

CastleBehavior::CastleBehavior(Thing *thing, const ModuleData *moduleData)
	: FoundationAIUpdate(thing, moduleData),
	  m_at9c(0),
	  m_ata0(0),
	  m_ata4(false),
	  m_ata5(true),
	  m_ata8(0),
	  m_atac(false),
	  m_atb0(-1),
	  m_atb4(0)
{
	GeometryInfo geometry(GEOMETRY_CYLINDER, false, 10.0f, 50.0f, 50.0f);
	Object *obj = m_object;
	obj->lazySet(&geometry);

	m_vectorB8.clear();
	m_vectorC4.clear();
	m_vectorD0.clear();
	m_setF4.clear();
	reinterpret_cast<Gen_00371120 *>(this)->bfmeClear();

	if (!((const CastleBehaviorModuleData *)m_moduleData)->isPreBuiltPlayerEmpty())
		m_ata4 = true;

	setWakeFrame(m_object, UPDATE_SLEEP_NONE);
}
