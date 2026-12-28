// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// BattlePlanUpdate's destructor, lifted from its MASM dump to C++.
//
// The module-destructor shape from OpenContain: the UpdateModule base's vptrs
// at 0x00, 0x0C and 0x10, one interface base at 0x20, the inlined ~UpdateModule
// and ~BehaviorModule vptr restores, and the out-of-line base destructor at
// 0x00113D40.
//
// One member: a 4x4 array of 0x70-byte elements at 0x44, destroyed through the
// eh vector destructor iterator with count 0x10 and stride 0x70. Its element
// destructor is declared and never defined here, so the pushed address stays
// the DIR32 the comparison masks -- the identity is unknown.
//
// The body ahead of it is the nested loop retail unrolls as 4 outer by 4 inner:
// for every element it reads the word at element+0x0C -- the loop pointer
// starts at this+0x50, twelve past the array -- and passes it to vtable slot
// 0x4C of the global at 0x012ED668, stepping 0x70 bytes each time. The element
// stride the loop walks and the stride the iterator is given agree, which is
// what ties the loop to the same array.
//
// The named local for the argument is load-bearing, not style: retail loads the
// element word before it loads the global, and writing the member access
// directly in the argument list makes MSVC evaluate the callee's object first.
// Same instructions, opposite order.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@BattlePlanUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?onDelete@BattlePlanUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?onObjectCreated@BattlePlanUpdate@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@BattlePlanUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?Rva00286C40@Rva00286C40Self@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00285740Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00285770@@QAEPADXZ")() throw(...);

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
	unsigned int m_updateState;					///< out to sizeof() == 0x20
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// Element of the 4x4 array. Non-trivially destructible; only its size and its
// destructor's address reach the bytes, and the address is masked.
class BattlePlanUpdateSlot
{
public:
	~BattlePlanUpdateSlot();

	unsigned char m_unreconstructed_00[0x0c];
	void *m_handle;										///< element+0x0C

private:
	unsigned char m_unreconstructed_10[0x60];
};

// Only slot 0x4C is used; the slots ahead of it are placeholders that put it at
// the offset the call site encodes.
class BattlePlanUpdateOwner
{
public:
	virtual void slot00();	virtual void slot04();	virtual void slot08();
	virtual void slot0c();	virtual void slot10();	virtual void slot14();
	virtual void slot18();	virtual void slot1c();	virtual void slot20();
	virtual void slot24();	virtual void slot28();	virtual void slot2c();
	virtual void slot30();	virtual void slot34();	virtual void slot38();
	virtual void slot3c();	virtual void slot40();	virtual void slot44();
	virtual void slot48();
	virtual void slot4c(void *arg);
};

// The retail global at 0x012ED668 is EA's AudioManager *TheAudio, defined once
// in game/GameEngine/Source/Common/Audio/GameAudio.cpp.  This TU keeps its own
// address-derived view of that object and casts at the use, so the reference
// names the one linked global.
class AudioManager;
extern AudioManager *TheAudio;
static inline BattlePlanUpdateOwner *localAudio() { return (BattlePlanUpdateOwner *)TheAudio; }

// Plain virtual rather than a virtual destructor: retail gives this subobject a
// vptr write and no unwind state.
class BattlePlanUpdateSecondaryBase
{
public:
	virtual void slot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BattlePlanUpdate.h
class BattlePlanUpdate
	: public UpdateModule,
	  public BattlePlanUpdateSecondaryBase				///< vptr at 0x20
{
public:
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?m@Gen_00285770@@QAEPADXZ" )
protected:
	virtual ~BattlePlanUpdate();

private:
	unsigned char m_unreconstructed_24[0x20];
	BattlePlanUpdateSlot m_slots[4][4];					///< retail this+0x44
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00285740Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?Rva00286C40@Rva00286C40Self@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@BattlePlanUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?onObjectCreated@BattlePlanUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?onDelete@BattlePlanUpdate@@UAEXXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@BattlePlanUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1BattlePlanUpdate@@MAE@XZ
BattlePlanUpdate::~BattlePlanUpdate()
{
	for (int plan = 0; plan < 4; ++plan)
	{
		for (int slot = 0; slot < 4; ++slot)
		{
			void *handle = m_slots[plan][slot].m_handle;
			localAudio()->slot4c(handle);
		}
	}
}
