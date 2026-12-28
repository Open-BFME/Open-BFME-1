// cl: /DNDEBUG /MD /EHsc
// readable body of ??0StealthUpdate@@: game/GameEngine/Source/GameLogic/Object/Update/StealthUpdate.cpp
//
// Retail 0x002ACB70, 252 bytes (ret 8 at +0xF9). BFME keeps the Zero Hour
// constructor order minus the pulse phase, the black-market frame and the
// granted-by-special-power branch, and adds four flags at +0x2D..+0x30.

#include <string.h>

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00119EE0@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119EF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F40ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F50ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F60ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F70ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F80ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119F90ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FD0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FE0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00119FF0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A000ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A010ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A020ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A030ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A040ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A050ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A060ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A070ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0A0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0B0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0C0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0E0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A0F0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A100ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva0011A110NoOp@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva001B2AC0Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva001B2AE0Noop@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119ed0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f00@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f10@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f20@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119f30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fa0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00119fb0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a080@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a090@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0011a0d0@@QAEHXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };
	BitFlags(BogusInitType, int bit)
	{
		memset(m_bits, 0, sizeof(m_bits));
		m_bits[bit >> 5] |= 1u << (bit & 31);
	}

private:
	unsigned int m_bits[(NUMBITS + 31) / 32];
};

typedef BitFlags<86> ObjectStatusMaskType;

enum
{
	OBJECT_STATUS_CAN_STEALTH = 18
};

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	void setStatus(const ObjectStatusMaskType &objectStatus, bool set = true);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/StealthUpdate.h
struct StealthUpdateModuleData
{
	unsigned char m_pad00[0x08];
	unsigned int m_stealthDelay;		///< +0x08
	unsigned char m_pad0C[0x2C - 0x0C];
	bool m_teamDisguised;			///< +0x2C
	unsigned char m_pad2D[0x50 - 0x2D];
	bool m_innateStealth;			///< +0x50
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();

protected:
	const ModuleData *m_moduleData;		///< +0x04
	Object *m_object;			///< +0x08
};

class BehaviorModuleInterface { public: virtual void slot();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
	virtual void tableSlot38() = 0;
	virtual void tableSlot39() = 0;
	virtual void tableSlot40() = 0;
};
class UpdateModuleInterface { public: virtual void slot(); };

// The three subobjects' names are opaque and keep the address of the table
// StealthUpdate installs in each (0x010C457C at +0x00, 0x010C44B8 at +0x0C,
// 0x010C44AC at +0x10), so MSVC spells its vftables
// ??_7StealthUpdate@@6BVa010C44B8Subobject@@@ and so on: retail proves which
// table sits at which offset, not what BFME called the base that introduced
// it (MSVC 7.1 derives that part of the name from the whole declared
// hierarchy). novtable keeps the two interface subobjects from installing
// tables of their own, so the inlined base stores stay
// BehaviorModuleInterface's and UpdateModuleInterface's, as in retail.
// Same pattern as AutoFindHealingUpdateConstructor.cpp.
class Va010C457CSubobject : public ObjectModule
{
public:
	Va010C457CSubobject(Thing *thing, const ModuleData *moduleData) : ObjectModule(thing, moduleData) {}
};

class __declspec(novtable) Va010C44B8Subobject : public BehaviorModuleInterface
{
};

class __declspec(novtable) Va010C44ACSubobject : public UpdateModuleInterface
{
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public Va010C457CSubobject,
                     public Va010C44B8Subobject,
                     public Va010C44ACSubobject
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: Va010C457CSubobject(thing, moduleData),
		  m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1)
	{
	}

protected:
	void setWakeFrame(Object *obj, UpdateSleepTime wakeDelay);
	Object *getObject() const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;	///< +0x14
	int m_indexInLogic;			///< +0x18
	int m_updateState;			///< +0x1C
public:
	BFME_TABLE_SLOT( tableSlot01, BehaviorModuleInterface, "?Rva001B2AC0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, BehaviorModuleInterface, "?Rva00119F40ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot11, BehaviorModuleInterface, "?Rva00119F50ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, BehaviorModuleInterface, "?Rva00119F60ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, BehaviorModuleInterface, "?Rva00119F70ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, BehaviorModuleInterface, "?Rva00119F80ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, BehaviorModuleInterface, "?Rva00119F90ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, BehaviorModuleInterface, "?m@Gen_00119fa0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot17, BehaviorModuleInterface, "?m@Gen_00119fb0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot18, BehaviorModuleInterface, "?Rva00119FC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot19, BehaviorModuleInterface, "?Rva00119FD0Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot20, BehaviorModuleInterface, "?Rva00119FE0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot21, BehaviorModuleInterface, "?Rva00119FF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot22, BehaviorModuleInterface, "?Rva0011A000ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot23, BehaviorModuleInterface, "?Rva0011A010ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot25, BehaviorModuleInterface, "?Rva0011A030ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot26, BehaviorModuleInterface, "?Rva0011A040ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot27, BehaviorModuleInterface, "?Rva0011A050ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot28, BehaviorModuleInterface, "?Rva0011A060ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot29, BehaviorModuleInterface, "?Rva0011A070ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot30, BehaviorModuleInterface, "?m@Gen_0011a080@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot31, BehaviorModuleInterface, "?m@Gen_0011a090@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot32, BehaviorModuleInterface, "?Rva0011A0A0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot33, BehaviorModuleInterface, "?Rva0011A0B0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot34, BehaviorModuleInterface, "?Rva0011A0C0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot35, BehaviorModuleInterface, "?m@Gen_0011a0d0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot36, BehaviorModuleInterface, "?Rva0011A0E0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot37, BehaviorModuleInterface, "?Rva0011A0F0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot38, BehaviorModuleInterface, "?Rva0011A100ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot39, BehaviorModuleInterface, "?Rva001B2AE0Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot40, BehaviorModuleInterface, "?Rva0011A110NoOp@@YGXH@Z" )
};

// Retail [0x012F0898] is EA's GameLogic *TheGameLogic; only the +0x3C frame
// counter is read here, so the view is cast at the use.
struct StealthUpdateGameLogicView
{
	unsigned char m_pad00[0x3C];
	unsigned int m_frame;
};
class GameLogic;
extern GameLogic *TheGameLogic;

class StealthUpdate : public UpdateModule
{
public:
	StealthUpdate(Thing *thing, const ModuleData *moduleData);

private:
	const StealthUpdateModuleData *getStealthUpdateModuleData() const
	{
		return (const StealthUpdateModuleData *)m_moduleData;
	}

	unsigned int m_stealthAllowedFrame;	///< +0x20
	unsigned int m_detectionExpiresFrame;	///< +0x24
	unsigned int m_unknown28;		///< +0x28
	bool m_enabled;				///< +0x2C
	bool m_unknown2D;
	bool m_unknown2E;
	bool m_unknown2F;
	bool m_unknown30;
	int m_disguiseAsPlayerIndex;		///< +0x34
	const void *m_disguiseAsTemplate;	///< +0x38
	unsigned int m_disguiseTransitionFrames;	///< +0x3C
	bool m_disguiseHalfpointReached;	///< +0x40
	bool m_transitioningToDisguise;		///< +0x41
	bool m_disguised;			///< +0x42
	bool m_xferRestoreDisguise;		///< +0x43
};

// ??0StealthUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
StealthUpdate::StealthUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	const StealthUpdateModuleData *data = getStealthUpdateModuleData();

	m_stealthAllowedFrame = ((StealthUpdateGameLogicView *)TheGameLogic)->m_frame + data->m_stealthDelay;
	m_enabled = !data->m_teamDisguised;
	m_detectionExpiresFrame = 0;
	m_unknown28 = 0;
	m_disguiseAsPlayerIndex = -1;
	m_disguiseAsTemplate = 0;
	m_transitioningToDisguise = false;
	m_disguised = false;
	m_disguiseTransitionFrames = 0;
	m_disguiseHalfpointReached = false;
	m_unknown2D = false;
	m_unknown2E = false;
	m_unknown2F = false;
	m_unknown30 = true;

	if (data->m_innateStealth)
		getObject()->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, OBJECT_STATUS_CAN_STEALTH));

	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);

	m_xferRestoreDisguise = false;
}
