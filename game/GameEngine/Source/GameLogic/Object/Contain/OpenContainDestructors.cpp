// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Complete destructor 0x002262E0 naturally emits scalar wrapper 0x00227B30.
// Constructor 0x002277A0 and the typed factories identify this class;
// wrapper ILT 0x00039D6A independently reaches the complete body.
// readable body of ??1OpenContain@@: game/GameEngine/Source/GameLogic/Object/Contain/OpenContain.cpp

// OpenContain's destructor, lifted from its MASM dump to C++.
//
// Zero Hour's body is empty apart from two DEBUG_ASSERTCRASHes; BFME's actually
// destroys what is still inside, walking m_containList and handing every object
// to TheGameLogic->destroyObject after clearing the object's containedBy slot at
// its +0x214.
//
// The base chain is the module hierarchy the Update destructor thunks already
// model: the three vptr writes just before the out-of-line base call are at
// 0x10, 0x00 and 0x0C, which is ~UpdateModule followed by ~BehaviorModule with
// their dead stores folded away, and UpdateModule ends at 0x20 -- exactly where
// OpenContain's own six interface bases start (0x20, 0x24, 0x28, 0x2C, 0x30,
// 0x34). That is the nine-vptr group every Contain destructor in this directory
// restores.
//
// The six container members are read off the destructor's own call sites and
// destroyed in reverse declaration order under an SEH funclet apiece:
//
//   0x38  _STL::list<int>                  thunk 0x0000E68D -> 0x000CEBD0
//   0x40  _STL::map<int, 4-byte pod>       thunk 0x00015C30 -> 0x00225AA0
//   0x4C  _STL::map<int, 4-byte pod>       thunk 0x0001311A -> 0x00223550
//   0x58  _STL::map<int, 4-byte pod>       thunk 0x0004313F -> 0x002236C0
//   0x70  _STL::list<int>                  thunk 0x00013449 -> 0x000E5E70
//   0xC8  _STL::map<int, 4-byte pod>       thunk 0x0002D1E6 -> 0x002237F0
//
// Every payload is spelled the way game/gen_small/tgrid_*.cpp spells that
// instantiation, so each emitted destructor mangles to the name the ledger
// already carries at its address.

#include <list>
#include <map>

// payload spellings from game/gen_small/tgrid_*.cpp
struct Gen_t_00225aa0_p4pod { int a[1]; };
bool operator==(const Gen_t_00225aa0_p4pod&, const Gen_t_00225aa0_p4pod&);
bool operator<(const Gen_t_00225aa0_p4pod&, const Gen_t_00225aa0_p4pod&);
struct Gen_t_00223550_p4pod { int a[1]; };
bool operator==(const Gen_t_00223550_p4pod&, const Gen_t_00223550_p4pod&);
bool operator<(const Gen_t_00223550_p4pod&, const Gen_t_00223550_p4pod&);
struct Gen_t_002236c0_p4pod { int a[1]; };
bool operator==(const Gen_t_002236c0_p4pod&, const Gen_t_002236c0_p4pod&);
bool operator<(const Gen_t_002236c0_p4pod&, const Gen_t_002236c0_p4pod&);
struct Gen_t_002237f0_p4pod { int a[1]; };
bool operator==(const Gen_t_002237f0_p4pod&, const Gen_t_002237f0_p4pod&);
bool operator<(const Gen_t_002237f0_p4pod&, const Gen_t_002237f0_p4pod&);

#include "../object.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@OpenContain@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_002193c0@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?onDelete@OpenContain@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@OpenContain@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?DoXfer@OpenContain@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00226440@@QAEIXZ")() throw(...);
extern "C" void __identifier("?rva00225960@Rva00225960Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?get@Rva00219380@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?field@Rva00219360Part@@QAEPAVRva00219360Field@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_0022ef00@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?Rva002207D0@@YGXPAX@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	void destroyObject(Object *obj);
};

extern GameLogic *TheGameLogic;

// --- the module base chain, as modelled by the Update destructor thunks -------

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
protected:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;							///< out to sizeof() == 0x20
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// Declared with a plain virtual rather than a virtual destructor: these are the
// interface subobjects, and in retail they cost the destructor a vptr write but
// no unwind state.
template <int Number>
class OpenContainSecondaryBase
{
public:
	virtual void slot();
};

class OpenContain
	: public UpdateModule,
	  public OpenContainSecondaryBase<2>,				///< vptr at 0x20
	  public OpenContainSecondaryBase<3>,				///< vptr at 0x24
	  public OpenContainSecondaryBase<4>,				///< vptr at 0x28
	  public OpenContainSecondaryBase<5>,				///< vptr at 0x2C
	  public OpenContainSecondaryBase<6>,				///< vptr at 0x30
	  public OpenContainSecondaryBase<7>				///< vptr at 0x34
{
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?m@Gen_0022ef00@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?get@Rva00219380@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?field@Rva00219360Part@@QAEPAVRva00219360Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?Rva002207D0@@YGXPAX@Z" )
	virtual ~OpenContain();

private:
	_STL::list<Object *> m_containList;					///< retail this+0x38
	unsigned char m_unreconstructed_3c[4];
	_STL::map<int, Gen_t_00225aa0_p4pod> m_mapA;		///< retail this+0x40
	_STL::map<int, Gen_t_00223550_p4pod> m_mapB;		///< retail this+0x4C
	_STL::map<int, Gen_t_002236c0_p4pod> m_mapC;		///< retail this+0x58
	unsigned char m_unreconstructed_64[12];
	_STL::list<int> m_xferContainIDList;				///< retail this+0x70
	unsigned char m_unreconstructed_74[0x54];
	_STL::map<int, Gen_t_002237f0_p4pod> m_mapD;		///< retail this+0xC8
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?rva00225960@Rva00225960Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_00226440@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?DoXfer@OpenContain@@MAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@OpenContain@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?onDelete@OpenContain@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?m@Gen_002193c0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@OpenContain@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1OpenContain@@UAE@XZ
OpenContain::~OpenContain()
{
	// BFME destroys whatever is still inside rather than just asserting.
	_STL::list<Object *>::iterator it = m_containList.begin();
	while (it != m_containList.end())
	{
		Object *obj = *it;
		++it;
		obj->m_containedBy = 0;
		TheGameLogic->destroyObject(obj);
	}
}
