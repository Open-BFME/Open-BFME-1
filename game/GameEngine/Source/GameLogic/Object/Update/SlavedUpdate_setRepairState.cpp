// Retail 0x002A4F90: 679 code bytes plus alignment and six-entry switch table (704 total).
// Identity: matched SlavedUpdate::doRepairLogic calls ILT 0x00004F5C with
// RepairStates 6/3; the ZH setter has the same state transitions.
// Native StringBase::str is inlined at the bone-name use; keep canonical header.
// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME repair-state setter reconstructed from the ZH twin and retail offsets.

#include "ascii_string.h"

#include "../../../../Include/Common/ScalarTypes.h"




struct Coord3D
{
	Real x;
	Real y;
	Real z;

	void add(const Coord3D *other)
	{
		x += other->x;
		y += other->y;
		z += other->z;
	}

	void set(const Coord3D *other)
	{
		x = other->x;
		y = other->y;
		z = other->z;
	}
};

class Matrix3D;
class ParticleSystemTemplate;

extern "C" void __identifier("?getPristineBonePositions@BFMEDrawableBoneQuery@@QBEHPBDHPAUCoord3D@@PAVMatrix3D@@HH@Z")() throw(...);
class Drawable
{
public:
	__forceinline Int getPristineBonePositions(const char *boneNamePrefix, Int startIndex, Coord3D *positions, Matrix3D *transforms, Int maxBones, Int extra) const
	{
		union { void (*symbol)(); Int (Drawable::*member)(const char *, Int, Coord3D *, Matrix3D *, Int, Int) const; } call;
		call.symbol = &__identifier("?getPristineBonePositions@BFMEDrawableBoneQuery@@QBEHPBDHPAUCoord3D@@PAVMatrix3D@@HH@Z");
		return (this->*call.member)(boneNamePrefix, startIndex, positions, transforms, maxBones, extra);
	}
};

class Object
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual Drawable *getDrawable() const;

	const Coord3D *getPosition() const { return &m_position; }

private:
	unsigned char m_unmodelled[0x34];
	Coord3D m_position;
};

// Preserve the established callee identity. Retail's 0x0002423F ILT goes to
// 0x005BE2C0: a two-word ret8 wrapper around RandomVariable::setRange at +0x14.
// ZH identifies its two words as float lifetime bounds; the legacy pin spells
// them as pointers. The member-pointer adapter preserves those float bits.
class BfmeThingBJF { public: void bfmeGoBJF(void *,void *); };

class ParticleSystem
{
public:
	void setPosition(const Coord3D *position);
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline ParticleSystem * Make00001B18()
{
    typedef ParticleSystem * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class BfmeParticleSystemHandle : public TrackingPtr<FXParticleSystem::ParticleSystem>
{
public:

	operator Bool() const { return m_obj != 0; }
	ParticleSystem *operator->() const
	{
		if (!m_obj)
			return Make00001B18();
		return (ParticleSystem *)m_obj;
	}

};

namespace FXParticleSystem
{
class ParticleSystemTemplate;

class ParticleSystemManager
{
public:
	TrackingPtr<ParticleSystem> createParticleSystem( ParticleSystemTemplate *sysTemplate, bool createSlaves ) throw();
};
}

class ParticleSystemManager
{
public:
	ParticleSystemTemplate *findTemplate(const AsciiString &name) const;
};

class AudioEventRTS
{
public:
	AudioEventRTS(const AudioEventRTS &other);
	~AudioEventRTS();
	void setPosition(const Coord3D *position);

private:
	unsigned char m_storage[0x70];
};

struct MiscAudio;

class AudioManager
{
public:
#define AUDIO_SLOT(n) virtual void audioSlot##n();
	AUDIO_SLOT(00) AUDIO_SLOT(01) AUDIO_SLOT(02) AUDIO_SLOT(03)
	AUDIO_SLOT(04) AUDIO_SLOT(05) AUDIO_SLOT(06) AUDIO_SLOT(07)
	AUDIO_SLOT(08) AUDIO_SLOT(09) AUDIO_SLOT(10) AUDIO_SLOT(11)
	AUDIO_SLOT(12) AUDIO_SLOT(13) AUDIO_SLOT(14) AUDIO_SLOT(15)
	AUDIO_SLOT(16)
	virtual UnsignedInt addAudioEvent(const AudioEventRTS *event);
	AUDIO_SLOT(18) AUDIO_SLOT(19) AUDIO_SLOT(20) AUDIO_SLOT(21)
	AUDIO_SLOT(22) AUDIO_SLOT(23) AUDIO_SLOT(24) AUDIO_SLOT(25)
	AUDIO_SLOT(26) AUDIO_SLOT(27) AUDIO_SLOT(28) AUDIO_SLOT(29)
	AUDIO_SLOT(30) AUDIO_SLOT(31) AUDIO_SLOT(32) AUDIO_SLOT(33)
	AUDIO_SLOT(34) AUDIO_SLOT(35) AUDIO_SLOT(36) AUDIO_SLOT(37)
	AUDIO_SLOT(38) AUDIO_SLOT(39) AUDIO_SLOT(40) AUDIO_SLOT(41)
	AUDIO_SLOT(42) AUDIO_SLOT(43) AUDIO_SLOT(44) AUDIO_SLOT(45)
	AUDIO_SLOT(46) AUDIO_SLOT(47) AUDIO_SLOT(48) AUDIO_SLOT(49)
	AUDIO_SLOT(50) AUDIO_SLOT(51) AUDIO_SLOT(52) AUDIO_SLOT(53)
	AUDIO_SLOT(54) AUDIO_SLOT(55) AUDIO_SLOT(56) AUDIO_SLOT(57)
	AUDIO_SLOT(58) AUDIO_SLOT(59) AUDIO_SLOT(60) AUDIO_SLOT(61)
	AUDIO_SLOT(62) AUDIO_SLOT(63) AUDIO_SLOT(64) AUDIO_SLOT(65)
	AUDIO_SLOT(66) AUDIO_SLOT(67) AUDIO_SLOT(68) AUDIO_SLOT(69)
	AUDIO_SLOT(70) AUDIO_SLOT(71) AUDIO_SLOT(72)
	virtual MiscAudio *getMiscAudio();
#undef AUDIO_SLOT
};

struct MiscAudio
{
	unsigned char m_unmodelled[0xaf0];
	AudioEventRTS m_repairSparks;
};

extern ParticleSystemManager *TheParticleSystemManager;
extern AudioManager *TheAudio;
extern int GetGameLogicRandomValue(int lo, int hi, char *file, int line);

#include "../../../../Include/Common/Enums/RepairStates.h"










enum ModelConditionFlagType
{
	MODELCONDITION_FIRING_B = 46,
	MODELCONDITION_FIRING_C = 52,
	MODELCONDITION_PACKING = 93,
	MODELCONDITION_UNPACKING = 95
};

class SlavedUpdateModuleData
{
private:
	unsigned char m_unmodelled[0x38];

public:
	Int m_minReadyFrames;
	Int m_maxReadyFrames;
	Int m_minWeldFrames;
	Int m_maxWeldFrames;
	AsciiString m_weldingSysName;
	AsciiString m_weldingFXBone;
};

class SlavedUpdate
{
public:
	void setRepairModelConditionStates(ModelConditionFlagType flag);
	void moveToNewRepairSpot();
	void setRepairState(RepairStates repairState);

	SlavedUpdateModuleData *getSlavedUpdateModuleData() const
	{
		return *(SlavedUpdateModuleData **)((unsigned char *)this + 4);
	}
	Object *getObject() const
	{
		return m_object;
	}

private:
	unsigned char m_unmodelled_00[8];
	Object *m_object;
	unsigned char m_unmodelled_0c[0x28];
	Int m_framesToWait;
	RepairStates m_repairState;
	Bool m_repairing;
};

#pragma comment(linker, "/alternatename:?setRepairModelConditionStates@SlavedUpdate@@QAEXW4ModelConditionFlagType@@@Z=?j_0001d084@@YAXXZ")
#pragma comment(linker, "/alternatename:?moveToNewRepairSpot@SlavedUpdate@@QAEXXZ=?j_00020e5f@@YAXXZ")
#pragma comment(linker, "/alternatename:?isEmpty@?$StringBase@D@@QBE_NXZ=?j_0000c752@@YAXXZ")
#pragma comment(linker, "/alternatename:?findTemplate@ParticleSystemManager@@QBEPAVParticleSystemTemplate@@ABVAsciiString@@@Z=?j_00015267@@YAXXZ")
#pragma comment(linker, "/alternatename:?setPosition@ParticleSystem@@QAEXPBUCoord3D@@@Z=?j_00021832@@YAXXZ")
#pragma comment(linker, "/alternatename:??1BfmeParticleSystemHandle@@QAE@XZ=?j_00013994@@YAXXZ")
#pragma comment(linker, "/alternatename:??0AudioEventRTS@@QAE@ABV0@@Z=??0AudioEventRTS@@QAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:??1AudioEventRTS@@QAE@XZ=?j_00026f35@@YAXXZ")
#pragma comment(linker, "/alternatename:?setPosition@AudioEventRTS@@QAEXPBUCoord3D@@@Z=?j_00001e88@@YAXXZ")

void SlavedUpdate::setRepairState(RepairStates repairState)
{
	const SlavedUpdateModuleData *data;
	Object *obj = *(Object **)((unsigned char *)this + 8);
	Drawable *draw = obj->getDrawable();
	data = getSlavedUpdateModuleData();

	if (repairState == m_repairState)
		return;

	switch (repairState)
	{
	case REPAIRSTATE_UNPACKING:
		setRepairModelConditionStates(MODELCONDITION_UNPACKING);
		m_framesToWait = 15;
		break;
	case REPAIRSTATE_PACKING:
		setRepairModelConditionStates(MODELCONDITION_PACKING);
		m_framesToWait = 15;
		break;
	case REPAIRSTATE_READY:
	{
		switch (m_repairState)
		{
		case REPAIRSTATE_NONE:
			setRepairModelConditionStates(MODELCONDITION_UNPACKING);
			m_repairState = REPAIRSTATE_UNPACKING;
			m_framesToWait = 15;
			break;
		case REPAIRSTATE_WELDING:
			m_repairState = REPAIRSTATE_RETRACTING;
			m_framesToWait = 5;
			setRepairModelConditionStates(MODELCONDITION_FIRING_C);
			moveToNewRepairSpot();
			break;
		default:
			m_repairState = REPAIRSTATE_READY;
			m_framesToWait = GetGameLogicRandomValue(
				data->m_minReadyFrames, data->m_maxReadyFrames,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\SlavedUpdate.cpp",
				0x26a);
			break;
		}
		break;
	}
	case REPAIRSTATE_WELDING:
	{
		if (m_repairState == REPAIRSTATE_READY)
		{
			m_repairState = REPAIRSTATE_EXTENDING;
			m_framesToWait = 5;
			setRepairModelConditionStates(MODELCONDITION_FIRING_B);
			break;
		}
		else
		{
		m_repairState = REPAIRSTATE_WELDING;
		m_framesToWait = GetGameLogicRandomValue(
			data->m_minWeldFrames, data->m_maxWeldFrames,
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\SlavedUpdate.cpp",
			0x27b);

		if (!data->m_weldingSysName.StringBase<char>::isEmpty())
		{
			const ParticleSystemTemplate *tmp =
				TheParticleSystemManager->findTemplate(data->m_weldingSysName);
			if (tmp)
			{
				TrackingPtr<FXParticleSystem::ParticleSystem> created = ( (FXParticleSystem::ParticleSystemManager *)TheParticleSystemManager )->createParticleSystem( (FXParticleSystem::ParticleSystemTemplate *)tmp, true );
				BfmeParticleSystemHandle &weldingSys = (BfmeParticleSystemHandle &)created;
				if (weldingSys)
				{
					Coord3D pos;
					if (draw->getPristineBonePositions(data->m_weldingFXBone.str(), 0,
						&pos, 0, 1, 0))
						pos.add(obj->getPosition());
					else
						pos.set(obj->getPosition());

					weldingSys->setPosition(&pos);
					Real time = (Real)(m_framesToWait * 5);
					typedef void (ParticleSystem::*LifetimeCall)(Real,Real);
					LifetimeCall call = reinterpret_cast<LifetimeCall>(&BfmeThingBJF::bfmeGoBJF);
					(weldingSys.operator->()->*call)(time,time);
					AudioEventRTS soundToPlay =
						TheAudio->getMiscAudio()->m_repairSparks;
					soundToPlay.setPosition(&pos);
					TheAudio->addAudioEvent(&soundToPlay);
				}
			}
		}

		if (!m_repairing)
		{
			m_repairing = true;
		}
		break;
		}
	}
	}
}
