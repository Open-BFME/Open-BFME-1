// ?update@GiantBirdAIUpdate@@UAE?AW4UpdateSleepTime@@XZ
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// GiantBirdAIUpdate::update, retail 0x002C1D80 (1015 bytes: 956 of code and
// two switch tables).  It overrides the update slot of the second base, so
// `this` arrives 0x10 bytes into the object.  Evidence and the Battle for
// Middle-earth 2 relative: identity_evidence/002c1d80-giant-bird-update.md.
// fieldNNN names keep the earlier draft's offsets, which count from the second
// base (add 0x10 for the offset in the object).
#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#include <math.h>
#include "../../../command_source_type.h"

// class-gate: allow Coord3D the matched callees GetLengthEstimate and normalize are Coord3D members, absent from the canonical header
struct Coord3D
{
	float x, y, z;
	float GetLengthEstimate() const;
	void normalize();
};

enum AICommandType { AICMD_NO_COMMAND = -1 };
enum UpdateSleepTime { UPDATE_SLEEP_NONE = 1 };

struct AICommandParms
{
	AICommandParms(AICommandType cmd, CommandSourceType source);
	~AICommandParms();
	char m_bytes[0x9c];
};

class AICommandParmsStorage
{
public:
	void reconstitute(AICommandParms &parms) const;
	int m_cmd;
	char m_rest[0xa0 - 4];
};

template <int N> class BitFlags
{
public:
	enum Init { kInit };
	BitFlags(Init, int bit) { m_bits.set(bit); }
	_STL::bitset<N> m_bits;
};

class Thing
{
public:
	float getHeightAboveTerrain() const;
	__declspec(noinline) float bfmeRelativeAngleTo(const Coord3D *point) const;
	void setOrientation(float angle);
	void setPositionZ(float z);
	const Coord3D *getUnitDirectionVector2D() const;
	const Coord3D *getPosition() const { return &m_cachedPos; }
	float getOrientation() const { return m_cachedAngle; }
private:
	char m_pad00[0x38];
	Coord3D m_cachedPos;		// +0x38
	float m_cachedAngle;		// +0x44
};

class Object : public Thing
{
public:
	void setStatus(const BitFlags<86> &status, bool set);
	void notifyModelConditionChanged();
	bool isEffectivelyDead() const { return (m_privateStatus & 1) != 0; }
	void setModelCondition38()
	{
		if (!(m_modelConditionBytes[0] & 0x40))
		{
			m_modelConditionWord |= 0x40;
			notifyModelConditionChanged();
		}
	}
private:
	char m_pad48[0x11c - 0x48];
	union
	{
		unsigned m_modelConditionWord;	// +0x11C
		unsigned char m_modelConditionBytes[4];
	};
	char field120[0x344 - 0x120];
	unsigned char m_privateStatus;	// +0x344
};

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
private:
	Overridable *m_nextOverride;
};

class LocomotorTemplate : public Overridable
{
public:
	char field08[0xbc - 8];
	int fieldBC;
};

template <class T> class OVERRIDE
{
public:
	const T *get() const
	{
		if (!ptr)
			return 0;
		return (const T *)ptr->getFinalOverride();
	}
private:
	const T *ptr;
};

class Locomotor
{
public:
	const LocomotorTemplate *getTemplate() const { return m_template.get(); }
private:
	void *m_vtable;
	OVERRIDE<LocomotorTemplate> m_template;
};

class State
{
public:
	unsigned getID() const { return m_id; }
private:
	void *m_vtable;
	unsigned m_id;
};

enum { INVALID_STATE_ID = 999999 };

class StateMachine
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual int updateStateMachine();
	// The ID must be read through State::getID: with the field read written
	// here, the compiler threads the invalid ID past the switch comparisons.
	unsigned getCurrentStateID() const { return m_currentState ? m_currentState->getID() : INVALID_STATE_ID; }
private:
	char m_pad04[0x18];
	State *m_currentState;		// +0x1C
};

class Rva002C1480Owner { public: void method(); };
class Rva002BC260GoalOwner { public: void run(void *, void *, void *, unsigned char); };

extern int g_012F02D8;
extern float normalizeAngle(float angle);
extern float ACos(float);
extern const float g_rva01075350;

// The matched body at 0x00150510 (AIUpdateBlockedBy.cpp), visible here because
// its read-only use of the point lets the compiler reuse the local's stack slot.
inline __declspec(noinline) float Thing::bfmeRelativeAngleTo(const Coord3D *point) const
{
	struct { float x, y, z; } delta;
	delta.x = point->x - m_cachedPos.x;
	delta.y = point->y - m_cachedPos.y;
	float distance = (float)sqrt(delta.x * delta.x + delta.y * delta.y);
	if (distance == g_rva01075350)
		return g_rva01075350;

	float scale = 1.0f / distance;
	delta.x *= scale;
	delta.y *= scale;
	const Coord3D *direction = getUnitDirectionVector2D();
	float cosine = *(const volatile float *)&delta.x * direction->x + delta.y * direction->y;
	if (cosine < -1.0)
		cosine = -1.0f;
	else if (cosine > 1.0)
		cosine = 1.0f;

	float angle = ACos(cosine);
	if (direction->x * delta.y - direction->y * delta.x < g_rva01075350)
		angle = -angle;
	return angle;
}

// Primary base: the only slot used here is +0x214, the locomotor step.
class GiantBirdPrimaryView
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void slot008();
	virtual void slot00C();
	virtual void slot010();
	virtual void slot014();
	virtual void slot018();
	virtual void slot01C();
	virtual void slot020();
	virtual void slot024();
	virtual void slot028();
	virtual void slot02C();
	virtual void slot030();
	virtual void slot034();
	virtual void slot038();
	virtual void slot03C();
	virtual void slot040();
	virtual void slot044();
	virtual void slot048();
	virtual void slot04C();
	virtual void slot050();
	virtual void slot054();
	virtual void slot058();
	virtual void slot05C();
	virtual void slot060();
	virtual void slot064();
	virtual void slot068();
	virtual void slot06C();
	virtual void slot070();
	virtual void slot074();
	virtual void slot078();
	virtual void slot07C();
	virtual void slot080();
	virtual void slot084();
	virtual void slot088();
	virtual void slot08C();
	virtual void slot090();
	virtual void slot094();
	virtual void slot098();
	virtual void slot09C();
	virtual void slot0A0();
	virtual void slot0A4();
	virtual void slot0A8();
	virtual void slot0AC();
	virtual void slot0B0();
	virtual void slot0B4();
	virtual void slot0B8();
	virtual void slot0BC();
	virtual void slot0C0();
	virtual void slot0C4();
	virtual void slot0C8();
	virtual void slot0CC();
	virtual void slot0D0();
	virtual void slot0D4();
	virtual void slot0D8();
	virtual void slot0DC();
	virtual void slot0E0();
	virtual void slot0E4();
	virtual void slot0E8();
	virtual void slot0EC();
	virtual void slot0F0();
	virtual void slot0F4();
	virtual void slot0F8();
	virtual void slot0FC();
	virtual void slot100();
	virtual void slot104();
	virtual void slot108();
	virtual void slot10C();
	virtual void slot110();
	virtual void slot114();
	virtual void slot118();
	virtual void slot11C();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12C();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13C();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual void slot14C();
	virtual void slot150();
	virtual void slot154();
	virtual void slot158();
	virtual void slot15C();
	virtual void slot160();
	virtual void slot164();
	virtual void slot168();
	virtual void slot16C();
	virtual void slot170();
	virtual void slot174();
	virtual void slot178();
	virtual void slot17C();
	virtual void slot180();
	virtual void slot184();
	virtual void slot188();
	virtual void slot18C();
	virtual void slot190();
	virtual void slot194();
	virtual void slot198();
	virtual void slot19C();
	virtual void slot1A0();
	virtual void slot1A4();
	virtual void slot1A8();
	virtual void slot1AC();
	virtual void slot1B0();
	virtual void slot1B4();
	virtual void slot1B8();
	virtual void slot1BC();
	virtual void slot1C0();
	virtual void slot1C4();
	virtual void slot1C8();
	virtual void slot1CC();
	virtual void slot1D0();
	virtual void slot1D4();
	virtual void slot1D8();
	virtual void slot1DC();
	virtual void slot1E0();
	virtual void slot1E4();
	virtual void slot1E8();
	virtual void slot1EC();
	virtual void slot1F0();
	virtual void slot1F4();
	virtual void slot1F8();
	virtual void slot1FC();
	virtual void slot200();
	virtual void slot204();
	virtual void slot208();
	virtual void slot20C();
	virtual void slot210();
	virtual UpdateSleepTime doLocomotor();
	char m_pad04[4];
	Object *m_object;		// +0x08
	char m_pad0C[4];
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
	char m_pad04[0xc];
};

class AICommandInterface
{
public:
	virtual void aiDoCommand(const AICommandParms *parms) = 0;
};

class GiantBirdAIUpdate : public GiantBirdPrimaryView, public UpdateModuleInterface, public AICommandInterface
{
public:
	virtual UpdateSleepTime update();
private:
	Object *getObject() const { return m_object; }
	StateMachine *getStateMachine() const { return m_stateMachine; }

	char field00[0x30 - 0x24];
	StateMachine *m_stateMachine;		// +0x30
	char field1C0[0x1cc - 0x34];
	Locomotor *m_curLocomotor;		// +0x1CC
	char m_pad1D0[0x34c - 0x1d0];
	AICommandParmsStorage m_storedCommand;	// +0x34C
	char field3DC[0x460 - 0x3ec];
	int field450;
	char field454[0x470 - 0x464];
	float field460;
	float field464;
	char field468[4];
	int m_bfme47C;
	char m_pad480[0x10];
	bool m_commandPending;			// +0x490
	char m_pad491[7];
	Coord3D m_lastPosition;			// +0x498
	Coord3D m_push;				// +0x4A4
	bool m_wasPushed;			// +0x4B0
};

// MSVC's windows.h spellings; the arguments are evaluated as often as retail does.
#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

UpdateSleepTime GiantBirdAIUpdate::update()
{
	if (!m_commandPending && m_storedCommand.m_cmd != -1)
	{
		AICommandParms parms(AICMD_NO_COMMAND, CMD_FROM_AI);
		m_storedCommand.reconstitute(parms);
		aiDoCommand(&parms);
		m_storedCommand.m_cmd = -1;
	}

	((Rva002C1480Owner *)this)->method();
	field464 *= 0.8f;
	field460 *= 0.9f;

	Object *obj = getObject();
	int height = m_curLocomotor->getTemplate()->fieldBC;
	if (obj->getHeightAboveTerrain() > height)
		getObject()->setStatus(BitFlags<86>(BitFlags<86>::kInit, 6), true);
	else
		getObject()->setStatus(BitFlags<86>(BitFlags<86>::kInit, 6), false);

	int sleep = 2;
	int next = getStateMachine()->updateStateMachine();
	if (next > 0)
	{
		if (next < sleep)
			sleep = next;
	}
	else
	{
		sleep = UPDATE_SLEEP_NONE;
	}

	if (getObject()->isEffectivelyDead())
		return UPDATE_SLEEP_NONE;

	Coord3D *push = &m_push;
	if (push->GetLengthEstimate() > 0.0f)
	{
		push->normalize();
		Coord3D goal;
		goal.x = m_lastPosition.x;
		goal.y = m_lastPosition.y;
		goal.z = m_lastPosition.z + 4.0f;
		getObject()->setModelCondition38();

		float orientation = getObject()->getOrientation();
		float turn = getObject()->bfmeRelativeAngleTo(&goal) - orientation;
		float angle = normalizeAngle(orientation + min(-0.2f, max(0.2f, normalizeAngle(turn))));
		getObject()->setOrientation(angle);
		getObject()->setPositionZ(goal.z);

		push->x = 0;
		push->y = 0;
		push->z = 0;
		m_lastPosition = *getObject()->getPosition();
		field460 *= 0.5f;
		m_wasPushed = true;
		return UPDATE_SLEEP_NONE;
	}

	if (m_wasPushed)
	{
		m_wasPushed = false;
		((Rva002BC260GoalOwner *)this)->run(&m_bfme47C, &g_012F02D8, 0, 0);
	}
	m_lastPosition = *getObject()->getPosition();

	switch (getStateMachine()->getCurrentStateID())
	{
		case 1001: case 1002: case 1003: case 1004: case 1006: case 1007:
		case 1009: case 1010: case 1011: case 1013: case 1014: case 1019:
			next = doLocomotor();
			if (next < sleep)
				sleep = next;
			break;

		case 16: case 17: case 23: case 31:
		case 1015: case 1016: case 1017: case 1018:
			field450 = 1;
			next = doLocomotor();
			if (next < sleep)
				sleep = next;
			break;

		case 1005: case 1012:
			sleep = UPDATE_SLEEP_NONE;
			break;

		case 0:
			field450 = 3;
			next = doLocomotor();
			if (next < sleep)
				sleep = next;
			break;
	}
	return (UpdateSleepTime)sleep;
}
