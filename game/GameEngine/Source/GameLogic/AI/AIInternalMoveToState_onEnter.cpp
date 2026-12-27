// cl: /Ob1 /Igame/Libraries/Source/WWVegas/WWMath
// AIInternalMoveToState::onEnter, retail RVA 0x00172600.
// Probe symbol: ?onEnter@AIInternalMoveToStateOnEnterShim@@QAE?AW4StateReturnType@@XZ
// This shim symbol is not an alternate owner for the 0x00021E27 ILT.
// Identity, ABI, and control-flow evidence: docs/analysis/0x00172600.md.
// Existing j_ routes are ABI adapters; no new callees are claimed.
// Retail frame is aligned8, alloc32, saved EBX/frame-EBP/ESI/EDI; no EH.
// The slot-17 EDX value is the vtable temporary from retail's register-only dispatch.
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
// stlport
#include <bitset>
#include <math.h>

#include "../../../Include/Common/ScalarTypes.h"



typedef Bool (__fastcall *Rva00172600Slot17Fn)(void *, void *);
struct Rva00172600StateVtable {
	void *slots[17];
	Rva00172600Slot17Fn slot17;
};
typedef void (__fastcall *Rva00172600Slot117Fn)(void *);
struct Rva00172600AIVtable {
	void *slots[117];
	Rva00172600Slot117Fn slot117;
};

#include "../../../Include/Common/Enums/StateReturnType.h"






// TU-local coordinate view. The retail bodies of Coord3D's default ctor,
// copy ctor, dtor, Sub2D and GetLengthEstimate2D belong to
// game/Libraries/Source/WWVegas/WWMath/coord3d.cpp, the ledger owner; retail
// linked without identical-COMDAT folding, so this TU must not emit a second
// strong definition of any of them. The arithmetic below is byte-for-byte the
// same code, kept in a TU-local type so VC7.1 still inlines it.
class Rva00172600Coord3D
{
public:
    Rva00172600Coord3D() {}
    ~Rva00172600Coord3D() {}
    Rva00172600Coord3D(const Rva00172600Coord3D &that) { x=that.x; y=that.y; z=that.z; }
    Rva00172600Coord3D &Sub2D(const Rva00172600Coord3D &that) { x-=that.x; y-=that.y; return *this; }
    Rva00172600Coord3D &Sub2D(const Rva00172600Coord3D &left, const Rva00172600Coord3D &right)
    {
        x = left.x - right.x;
        y = left.y - right.y;
        return *this;
    }
    float GetLengthEstimate2D() const
    {
        float ax = fabs(x);
        float ay = fabs(y);
        if (ax > ay) return ax + 0.25f * ay;
        return ay + 0.25f * ax;
    }
    float x;
    float y;
    float z;
};

class Object;
class Rva00172600AIUpdate;
class Rva00172600Pathfinder;

class Rva00172600StateMachine
{
public:
	unsigned char m_pad00[0x10];
	Object *m_owner;
};

class Rva00172600Override
{
public:
	void *m_vptr;
	unsigned char m_pad04[0x1c];
	void *m_name;
};

class Rva00172600Template
{
public:
	void *m_vptr;
	Rva00172600Override *m_override;
	unsigned char m_pad08[0x18];
	void *m_name;
};

template<int N>
class Rva00172600Flags {
public:
    bool testWord(unsigned int bit) const {
        if (bits._M_getword(bit) & bits._S_maskbit(bit)) return true;
        return false;
    }
    void set(unsigned int bit) { bits._Unchecked_set(bit); }
private:
    _STL::bitset<N> bits;
};

class Object
{
public:
	void *m_vptr;
	Rva00172600Template *m_template;
	unsigned char m_pad08[0x30];
	Rva00172600Coord3D m_position;
	unsigned char m_pad44[0x30];
	UnsignedInt m_id;
	unsigned char m_pad78[0x1c];
	UnsignedInt m_status;
	unsigned char m_pad98[0x78];
	Rva00172600Flags<320> m_condition;
	unsigned char m_pad138[0x204 - 0x138];
	Rva00172600AIUpdate *m_ai;
	void notifyModelConditionChanged();
    __forceinline void setCondition(unsigned int flag) {
        if (!m_condition.testWord(flag)) {
            m_condition.set(flag);
            notifyModelConditionChanged();
        }
    }
    Rva00172600AIUpdate *getAI() const { return m_ai; }
	Rva00172600Coord3D *getPosition() { return &m_position; }
};

template<int N>
class Rva00172600VirtualSlots : public Rva00172600VirtualSlots<N - 1>
{
public:
	virtual void slot(char (*)[N]) = 0;
};

template<>
class Rva00172600VirtualSlots<0>
{
};

class Rva00172600AIUpdate : public Rva00172600VirtualSlots<117>
{
public:
	virtual void slot117() = 0;

	unsigned char m_pad004[0x1a8 - 0x04];
	unsigned char m_locomotorSet[0x24];
	void *m_curLocomotor;
	unsigned char m_pad1d0[0x31e - 0x1d0];
	Bool m_waitingForPath;
};

class Rva005A00B0AudioClient : public Rva00172600VirtualSlots<19>
{
public:
	virtual void slot19(UnsignedInt) = 0;
};

class AI
{
public:
	unsigned char m_pad00[0x0c];
	Rva00172600Pathfinder *m_pathfinder;
};

// The retail global at 0x012EF4CC is EA's `TerrainLogic *TheTerrainLogic`,
// defined once in GameLogic/Map/TerrainLogic.cpp. The call below goes through
// the address-derived Rva00172600Calls route, so no local view of the pointee
// is needed here.
class TerrainLogic;

class Rva00172600StateWithComputePath
 	: public Rva00172600VirtualSlots<17>
{
public:
	virtual bool slot17() = 0;
};

class AIInternalMoveToStateOnEnterShim : public Rva00172600StateWithComputePath
{
public:
	unsigned char m_pad04[0x18];
	Rva00172600StateMachine *m_machine;
	unsigned char m_pad20[4];
	Rva00172600Coord3D m_goalPosition;
	unsigned char m_pad30[0x10];
	UnsignedInt m_ambientPlayingHandle;
	UnsignedInt m_pathTimestamp;
	UnsignedInt m_blockedRepathTimestamp;
	Bool m_adjustDestinations;
	Bool m_waitingForPath;
	Bool m_tryOneMoreRepath;

	Object *getMachineOwner() const { return m_machine->m_owner; }
	StateReturnType onEnter();
};

extern AI *TheAI;
extern TerrainLogic *TheTerrainLogic;
class AudioManager;
extern AudioManager *TheAudio;
// Retail 0x012F0239: use the existing data owner; retain the local pointee view.
extern bool Glo012F0239;
// Retail 0x012ED4FC is ?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A
// (data_rows.csv); g_012ED4FC was only a pin nothing defines.
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
#define g_012ED4FC ( (void *)TheCRCParameterCheck )
extern Real g_01083B6C;

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
extern void j_0000979b(void);
extern void j_0000ebab(void);
extern void j_00010109(void);
extern void j_0001246d(void);
extern void j_00012486(void);
extern void j_0001a36b(void);
extern void j_0001c26f(void);
extern "C" void __identifier("?getLayerForDestination@TerrainLogic@@QAE?AW4PathfindLayerEnum@@PAVObject@@PBUCoord3D@@@Z")() throw(...);
extern void j_0001c7e2(void);

extern void j_00027ffc(void);
extern void j_000294e2(void);
extern void j_0002b3f0(void);
extern void j_0003251f(void);
extern void j_000333ac(void);
extern void j_00034c16(void);
extern "C" void __identifier("bfmeRetailCritterDesyncLog")() throw(...);
extern void j_0003a391(void);
extern void j_00046ad3(void);
extern void j_00048ca7(void);

typedef void (__cdecl *Rva00172600DebugLogCall)(void *, const char *, ...);

// Address-derived member-pointer types retain the evidenced thiscall ABI.
// Local casts name the exact j_ routes in retail's call sites; the types carry
// only the contract from docs/analysis/0x00172600.md and assert no semantic
// identity beyond those routes.
class Rva00172600Calls {};
template<class MemberCall>
union Rva00172600CallCast {
	void *asVoid;
	MemberCall asMember;
};
typedef Rva00172600Override *(Rva00172600Calls::*Rva00172600FinalOverrideCall)();
union Rva00172600FinalOverrideCast {
	void *asVoid;
	Rva00172600FinalOverrideCall asMember;
};
typedef void (Rva00172600Calls::*Rva00172600VoidNoArgsCall)();
typedef Real (Rva00172600Calls::*Rva00172600RealNoArgsCall)();
typedef Bool (Rva00172600Calls::*Rva00172600BoolNoArgsCall)();
typedef Int (Rva00172600Calls::*Rva00172600IntNoArgsCall)();
typedef void (Rva00172600Calls::*Rva00172600VoidIntCall)(Int);
typedef Bool (Rva00172600Calls::*Rva00172600BoolAdjustCall)(
	Object *, void *, Rva00172600Coord3D *, const Rva00172600Coord3D *);
typedef void (Rva00172600Calls::*Rva00172600VoidObjectCoordCall)(
	Object *, Rva00172600Coord3D *);
typedef void (Rva00172600Calls::*Rva00172600VoidUpdateGoalCall)(
	Object *, Rva00172600Coord3D *, Int, const char *, Int);
typedef Int (Rva00172600Calls::*Rva00172600IntObjectCoordCall)(
	Object *, Rva00172600Coord3D *);
typedef Bool (Rva00172600Calls::*Rva00172600BoolObjectCall)(Object *);
typedef Bool (Rva00172600Calls::*Rva00172600BoolCoordIntCall)(
	Rva00172600Coord3D *, Int);
typedef Bool (Rva00172600Calls::*Rva00172600BoolIntCall)(Int);
typedef void (Rva00172600Calls::*Rva00172600VoidRealCall)(Real);


StateReturnType AIInternalMoveToStateOnEnterShim::onEnter()
{
	Rva00172600StateWithComputePath *stateObject = this;
	if (TheAudio != 0 && m_ambientPlayingHandle >= 5)
	{
		((Rva005A00B0AudioClient *)TheAudio)->slot19(m_ambientPlayingHandle);
		m_ambientPlayingHandle = 1;
	}

	Object *owner = getMachineOwner();
	Rva00172600AIUpdate *ai = owner->getAI();
	Rva00172600AIUpdate *aiObject = ai;
	m_waitingForPath = ai->m_waitingForPath;

	if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
	{
		Rva00172600Template *templateForLog = owner->m_template;
		UnsignedInt objectId = owner->m_id;
		if (templateForLog != 0 && templateForLog->m_override != 0)
		{
			Rva00172600FinalOverrideCast finalOverrideCast;
			finalOverrideCast.asVoid = (void *)__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
			templateForLog = (Rva00172600Template *)
				(((Rva00172600Calls *)templateForLog->m_override)
					->*finalOverrideCast.asMember)();
		}
		const char *objectName = templateForLog->m_name ?
            (const char *)templateForLog->m_name + 8 : "";
		((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: AIInternalMoveToState::onEnter() entered. Object %s(%d) m_goalPosition=%g,%g,%g", objectName, objectId,
			m_goalPosition.x, m_goalPosition.y, m_goalPosition.z);
	}

	if ((owner->m_status & 0x10000) != 0)
	{
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() immobile, returning STATE_FAILURE");
		}
		return STATE_FAILURE;
	}

	Rva00172600CallCast<Rva00172600RealNoArgsCall> queryFloatCall;
	queryFloatCall.asVoid = (void *)j_000333ac;
	Real queryFloat =
		(((Rva00172600Calls *)ai)->*queryFloatCall.asMember)();
	void *currentLocomotor = ai->m_curLocomotor;
	if (currentLocomotor != 0)
	{
		Rva00172600CallCast<Rva00172600VoidNoArgsCall> refreshLocomotorCall;
		refreshLocomotorCall.asVoid = (void *)j_0000979b;
		(((Rva00172600Calls *)currentLocomotor)
			->*refreshLocomotorCall.asMember)();
	}
	m_tryOneMoreRepath = 1;
	Rva00172600CallCast<Rva00172600VoidNoArgsCall> startMovingCall;
	startMovingCall.asVoid = (void *)j_0001246d;
	(((Rva00172600Calls *)ai)->*startMovingCall.asMember)();

	if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
	{
		((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: AIInternalMoveToState::onEnter() pre-adjustDestination. m_goalPosition=%g,%g,%g", m_goalPosition.x,
			m_goalPosition.y, m_goalPosition.z);
	}

	Rva00172600CallCast<Rva00172600BoolNoArgsCall> adjustsDestinationCall;
	adjustsDestinationCall.asVoid = (void *)j_00010109;
	Bool adjustsDestination =
		(((Rva00172600Calls *)this)->*adjustsDestinationCall.asMember)();
	if (adjustsDestination)
	{
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() will adjustDestination");
		}

		Rva00172600Pathfinder *pathfinder = TheAI->m_pathfinder;
		Rva00172600CallCast<Rva00172600IntNoArgsCall> getObstacleIDCall;
		getObstacleIDCall.asVoid = (void *)j_0001a36b;
		Int ignoredObstacleID =
			(((Rva00172600Calls *)ai)->*getObstacleIDCall.asMember)();
		Rva00172600CallCast<Rva00172600VoidIntCall> setPathStateCall;
		setPathStateCall.asVoid = (void *)j_0001c7e2;
		(((Rva00172600Calls *)pathfinder)->*setPathStateCall.asMember)(
			ignoredObstacleID);
		Rva00172600CallCast<Rva00172600BoolAdjustCall> adjustDestinationCall;
		adjustDestinationCall.asVoid = (void *)j_00027ffc;
		Bool adjusted =
			(((Rva00172600Calls *)pathfinder)->*adjustDestinationCall.asMember)(
				owner, (void *)ai->m_locomotorSet, &m_goalPosition, 0);
		if (!adjusted)
		{
			if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
			{
				((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
					"CritterDesync: AIInternalMoveToState::onEnter() AdjustDestination failed, snap pos. m_goalPosition=%g,%g,%g", m_goalPosition.x,
					m_goalPosition.y, m_goalPosition.z);
			}
			Rva00172600CallCast<Rva00172600VoidObjectCoordCall> snapGoalCall;
			snapGoalCall.asVoid = (void *)j_00034c16;
			(((Rva00172600Calls *)pathfinder)->*snapGoalCall.asMember)(
				owner, &m_goalPosition);
			if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
			{
				((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
					"CritterDesync: AIInternalMoveToState::onEnter() post-SnapClosestGoalPosition. m_goalPosition=%g,%g,%g", m_goalPosition.x,
					m_goalPosition.y, m_goalPosition.z);
			}
		}
		else if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() AdjustDestination succeeded. m_goalPosition=%g,%g,%g", m_goalPosition.x,
				m_goalPosition.y, m_goalPosition.z);
		}

		Rva00172600CallCast<Rva00172600IntObjectCoordCall> getLayerCall;
		getLayerCall.asVoid = (void *)__identifier("?getLayerForDestination@TerrainLogic@@QAE?AW4PathfindLayerEnum@@PAVObject@@PBUCoord3D@@@Z");
		Rva00172600CallCast<Rva00172600VoidUpdateGoalCall> updateGoalCall;
		updateGoalCall.asVoid = (void *)j_000294e2;
		(((Rva00172600Calls *)pathfinder)->*updateGoalCall.asMember)(
			owner, &m_goalPosition,
			(((Rva00172600Calls *)TheTerrainLogic)
				->*getLayerCall.asMember)(owner, &m_goalPosition),
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Ai\\AIStates.cpp", 0x909);
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() post-UpdateGoalPosition. m_goalPosition=%g,%g,%g", m_goalPosition.x,
				m_goalPosition.y, m_goalPosition.z);
		}
		(((Rva00172600Calls *)pathfinder)->*setPathStateCall.asMember)(0);
	}
	else if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
	{
		((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: AIInternalMoveToState::onEnter() NOT adjustingDestination!!!");
	}

	Rva00172600Coord3D *position = owner->getPosition();
	Rva00172600Coord3D delta(*position);
	delta.Sub2D(m_goalPosition);
	Real lengthEstimate = delta.GetLengthEstimate2D();

	Bool startSound;
	if (lengthEstimate > 2.5f)
	{
		startSound = 1;
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() getLengthEstimate2D succeeds. m_goalPosition=%g,%g,%g", m_goalPosition.x,
				m_goalPosition.y, m_goalPosition.z);
		}

		Rva00172600CallCast<Rva00172600BoolObjectCall> locomotorQueryCall;
		locomotorQueryCall.asVoid = (void *)j_00046ad3;
		Rva00172600CallCast<Rva00172600BoolIntCall> kindQueryCall;
		kindQueryCall.asVoid = (void *)j_0003251f;
		if (currentLocomotor != 0 &&
			(((Rva00172600Calls *)currentLocomotor)
				->*locomotorQueryCall.asMember)(owner) &&
			(m_waitingForPath ||
			 queryFloat > *(Real *)((unsigned char *)currentLocomotor + 0x38)))
		{
			if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
			{
				((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
					"CritterDesync: AIInternalMoveToState::onEnter() blah1. m_goalPosition=%g,%g,%g", m_goalPosition.x,
					m_goalPosition.y, m_goalPosition.z);
			}
			Rva00172600Pathfinder *pathfinder = TheAI->m_pathfinder;
			Rva00172600CallCast<Rva00172600IntNoArgsCall> getLayerCall;
			getLayerCall.asVoid = (void *)j_0003a391;
			Int layer =
				(((Rva00172600Calls *)owner)->*getLayerCall.asMember)();
			Rva00172600CallCast<Rva00172600BoolCoordIntCall> cellTypeCall;
			cellTypeCall.asVoid = (void *)j_0001c26f;
			Bool onCellTypeTwo =
				(((Rva00172600Calls *)pathfinder)->*cellTypeCall.asMember)(
					position, layer);
			UnsignedInt condition = onCellTypeTwo ? 0x66 : 0x3c;
			owner->setCondition(condition);
		}
		else if (
			(((Rva00172600Calls *)owner)->*kindQueryCall.asMember)(0xe) &&
			(((Rva00172600Calls *)owner)->*kindQueryCall.asMember)(0x10))
		{
			if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
			{
				((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
					"CritterDesync: AIInternalMoveToState::onEnter() blah2. m_goalPosition=%g,%g,%g", m_goalPosition.x,
					m_goalPosition.y, m_goalPosition.z);
			}
			owner->setCondition(0x3c);
		}
		else
		{
			if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
				((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
					"CritterDesync: AIInternalMoveToState::onEnter() blah3. m_goalPosition=%g,%g,%g", m_goalPosition.x,
					m_goalPosition.y, m_goalPosition.z);
		}
	}
	else
	{
		startSound = 0;
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() getLengthEstimate2D fails. m_goalPosition=%g,%g,%g", m_goalPosition.x,
				m_goalPosition.y, m_goalPosition.z);
		}
	}

	if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
	{
		((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: AIInternalMoveToState::onEnter() calling ComputePath1. m_goalPosition=%g,%g,%g", m_goalPosition.x,
			m_goalPosition.y, m_goalPosition.z);
	}

	Rva00172600StateVtable *stateVtable =
		*(Rva00172600StateVtable **)stateObject;
	// Match the retail EDX vtable temporary on this register-only virtual call.
	if (!stateVtable->slot17(stateObject, stateVtable))
	{
		if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
		{
			((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
				"CritterDesync: AIInternalMoveToState::onEnter() ComputePath1 failed. m_goalPosition=%g,%g,%g", m_goalPosition.x,
				m_goalPosition.y, m_goalPosition.z);
		}
		Rva00172600CallCast<Rva00172600VoidNoArgsCall> failurePathCall;
		failurePathCall.asVoid = (void *)j_00012486;
		(((Rva00172600Calls *)ai)->*failurePathCall.asMember)();
		return STATE_FAILURE;
	}

	if ((*reinterpret_cast<unsigned char *>(&Glo012F0239)) && g_012ED4FC)
	{
		((Rva00172600DebugLogCall)__identifier("bfmeRetailCritterDesyncLog"))(g_012ED4FC,
			"CritterDesync: AIInternalMoveToState::onEnter() ComputePath1 succeeded. m_goalPosition=%g,%g,%g", m_goalPosition.x,
			m_goalPosition.y, m_goalPosition.z);
	}
	Rva00172600AIVtable *aiVtable = *(Rva00172600AIVtable **)aiObject;
	aiVtable->slot117(aiObject);
	Rva00172600CallCast<Rva00172600VoidIntCall> setPathResultCall;
	setPathResultCall.asVoid = (void *)j_0000ebab;
	(((Rva00172600Calls *)ai)->*setPathResultCall.asMember)(0);
	Rva00172600CallCast<Rva00172600VoidRealCall> setSpeedCall;
	setSpeedCall.asVoid = (void *)j_00048ca7;
	(((Rva00172600Calls *)ai)->*setSpeedCall.asMember)(999999.0f);
	Rva00172600CallCast<Rva00172600VoidNoArgsCall> startMoveSoundCall;
	startMoveSoundCall.asVoid = (void *)j_0002b3f0;
	if (startSound)
		(((Rva00172600Calls *)this)->*startMoveSoundCall.asMember)();
	return STATE_CONTINUE;
}

#pragma comment(linker, "/alternatename:?notifyModelConditionChanged@Object@@QAEXXZ=?j_0002191d@@YAXXZ")

// ABI-compatible local spellings resolve to independently witnessed global pins.
#pragma comment(linker, "/alternatename:?g_012F0239@@3EA=?Glo012F0239@@3_NA")
#pragma comment(linker, "/alternatename:?g_012ED4FC@@3PAXA=?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A")
