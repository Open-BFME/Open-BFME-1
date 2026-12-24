// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x002995E0, 309 bytes: OneRingPenaltyUpdate::update, reached through
// the UpdateModuleInterface subobject at +0x10.  A stealthed owner whose
// StealthUpdate has its +0x2D flag set counts as wearing the Ring.  Once the
// frame at +0x30 is older than the module data's +0x14 frames, it is cleared
// and the owner gets status bit 18.  Otherwise +0x28 is stamped when wearing
// begins; when wearing stops it is cleared and a spawned object (+0x24) is
// dealt with by 0x002991D0; while wearing, a spawned object is moved by
// 0x00299400, and one is spawned by 0x00299080 after the module data's +0x0C
// frames.  The order of the tests follows Open-BFME-2's
// OneRingPenaltyUpdate::update at 0x00499E98.
#include <bitset>

#include "../../../../Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit };
	BitFlags(BogusInitType, Int idx1)
	{
		m_bits.set(idx1);
	}
private:
	_STL::bitset<NUMBITS> m_bits;
};
typedef BitFlags<86> ObjectStatusMaskType;

enum NameKeyType { NAMEKEY_INVALID };

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

class Module
{
public:
	Bool getFlag2D() const { return m_flag2D; }
private:
	unsigned char m_unmodelled00[0x2D];
	Bool m_flag2D;							// +0x2D
};

class Object
{
public:
	void setStatus(const ObjectStatusMaskType &objectStatus, Bool set = true);
	Module *findModule(NameKeyType key) const;
	UnsignedInt getStatusWord() const { return m_status; }
private:
	unsigned char m_unmodelled000[0x90];
	UnsignedInt m_status;					// +0x90
};

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }
private:
	unsigned char m_unmodelled00[0x3C];
	UnsignedInt m_frame;					// +0x3C
};
extern GameLogic *TheGameLogic;

// The matched rows of the two helpers without a recorded name keep these
// owners; the receiver is the update module itself.
class BfmeC987
{
public:
	void bfmeGo987C();						// 0x002991D0
};

class OneRingTrajectory00299400
{
public:
	void update();							// 0x00299400
};

class OneRingPenaltyUpdateModuleData
{
public:
	unsigned char m_unmodelled00[0x0C];
	UnsignedInt m_spawnDelay0C;				// +0x0C
	unsigned char m_unmodelled10[0x04];
	UnsignedInt m_suppressedTime14;			// +0x14
};

enum UpdateSleepTime
{
	UPDATE_SLEEP_NONE = 1
};

class BehaviorModule
{
public:
	virtual ~BehaviorModule();
protected:
	const OneRingPenaltyUpdateModuleData *m_moduleData;	// +0x04
	Object *m_object;						// +0x08
	unsigned char m_unmodelled0C[0x04];
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
protected:
	unsigned char m_unmodelled14[0x10];
};

class OneRingPenaltyUpdate : public UpdateModule
{
public:
	virtual UpdateSleepTime update();
	void rva00299080();

private:
	void endSuppression()
	{
		m_suppressedFrame30 = 0;
		m_object->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, 18), true);
	}

	UnsignedInt m_spawnedID24;				// +0x24
	UnsignedInt m_wearingFrame28;			// +0x28
	Real m_angle2C;							// +0x2C
	UnsignedInt m_suppressedFrame30;		// +0x30
};

UpdateSleepTime OneRingPenaltyUpdate::update()
{
	const OneRingPenaltyUpdateModuleData *data = m_moduleData;
	Object *object = m_object;
	Bool wearing = false;
	if (object->getStatusWord() & 0x8000)
	{
		wearing = false;
		static NameKeyType key_StealthUpdate = TheNameKeyGenerator->nameToKey("StealthUpdate");
		Module *stealth = object->findModule(key_StealthUpdate);
		if (stealth && stealth->getFlag2D())
			wearing = true;
	}

	UnsignedInt now = TheGameLogic->getFrame();
	if (m_suppressedFrame30 != 0 && now > data->m_suppressedTime14 + m_suppressedFrame30)
		endSuppression();
	else if (m_wearingFrame28 == 0)
	{
		if (wearing)
			m_wearingFrame28 = now;
	}
	else if (!wearing)
	{
		m_wearingFrame28 = 0;
		if (m_spawnedID24)
			reinterpret_cast<BfmeC987 *>(this)->bfmeGo987C();
	}
	else if (m_spawnedID24)
		reinterpret_cast<OneRingTrajectory00299400 *>(this)->update();
	else if (now > data->m_spawnDelay0C + m_wearingFrame28)
		rva00299080();
	return (UpdateSleepTime)5;
}
