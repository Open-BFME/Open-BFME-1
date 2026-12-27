// cl: /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?isAcceptingExperiencePoints@ExperienceTracker@@: game/GameEngine/Source/GameLogic/Object/ExperienceTracker.cpp
// Byte-matched BFME ExperienceTracker transfer implementation.

#include "../../../Include/Common/ScalarTypes/Int.h"

#include "../../../Include/Common/ScalarTypes/Real.h"
#include "../../../Include/Common/ScalarTypes/UnsignedByte.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	unsigned char m_unreconstructed[0xC8 - sizeof(Overridable)];
	char m_kindof;
	unsigned char m_unreconstructed2[0x487 - 0xC8 - 1];
	bool m_isTrainable;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	bool isLivingWorld();
};

extern GameLogic *TheGameLogic;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	const ThingTemplate *getTemplate() const { return m_template; }
	ThingTemplate *m_template;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameMemory.h
class MemoryPoolObject
{
public:
	void *m_mp;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public MemoryPoolObject, public Thing
{
public:
	unsigned char m_pad[0x94 - 8];
	unsigned int m_status;
};



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "ascii_string.h"

class XferVersion
{
public:
	XferVersion(UnsignedByte major, UnsignedByte minor) :
		m_major(major), m_minor(minor) {}

	UnsignedByte m_major;
	UnsignedByte m_minor;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Xfer.h
class Xfer
{
public:
	virtual ~Xfer();
	virtual bool isLoading();
	virtual void slot02();
	virtual bool isDoingCRC();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void xferVersion(XferVersion &value);
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void xferAsciiString(AsciiString &value);
	virtual void xferReal(Real &value);
	virtual void slot28();
	virtual void slot29();
	virtual void xferInt(Int &value);
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void xferBool(bool &value);
};

#include "../../../Include/Common/ObjectID.h"




 class MidVirtualSlot90Receiver; Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *value);

class BfmeThingEFE
{
public:
	virtual ~BfmeThingEFE();
	virtual void crc(Xfer *xfer);
	virtual void xfer(Xfer *xfer);

	void *m_tracker;
	Real m_scalar;
};

extern "C" void __identifier("?bfmeEraseKey@Bfme5KeyListA@@QAEXPAUBfme5KeyRecord@@@Z")() throw(...);
class ExperienceLevelSystem
{
public:
	__forceinline void postLoad(Object *object)
	{
		union { void (*symbol)(); void (ExperienceLevelSystem::*member)(Object *); } call;
		call.symbol = &__identifier("?bfmeEraseKey@Bfme5KeyListA@@QAEXPAUBfme5KeyRecord@@@Z");
		(this->*call.member)(object);
	}
};

extern ExperienceLevelSystem *TheExperienceLevelSystem;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot();
	virtual void crc(Xfer *xfer) = 0;
	virtual void xfer(Xfer *xfer) = 0;
	virtual const char *getSnapshotName() const = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ExperienceTracker.h
class ExperienceTracker : public Snapshot
{
public:
	virtual ~ExperienceTracker();
	virtual void crc(Xfer *xfer);
	virtual void xfer(Xfer *xfer);
	virtual const char *getSnapshotName() const;
	bool isTrainable() const;
	bool isAcceptingExperiencePoints() const;

private:
	Object *m_parent;
	AsciiString m_levelName;
	Real m_currentExperience;
	Int m_currentLevel;
	Int m_unknown14;
	ObjectID m_experienceSink;
	Real m_experienceScalar;
	Int m_unknown20;
	bool m_unknown24;
	unsigned char m_padding25[3];
	Int m_scalarIndex;
	BfmeThingEFE *m_scalarTable;
};

void ExperienceTracker::xfer(Xfer *xfer)
{
	XferVersion version(1, 2);
	xfer->xferVersion(version);

	if (version.m_minor >= 2)
	{
		xfer->xferReal(m_currentExperience);
	}
	else if (xfer->isLoading())
	{
		Int oldExperience = 0;
		xfer->xferInt(oldExperience);
		m_currentExperience = static_cast<Real>(oldExperience);
	}

	xfer->xferAsciiString(m_levelName);
	Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &m_experienceSink);
	xfer->xferReal(m_experienceScalar);
	xfer->xferInt(m_currentLevel);
	xfer->xferInt(m_unknown20);
	xfer->xferInt(m_scalarIndex);
	xfer->xferInt(m_unknown14);
	xfer->xferBool(m_unknown24);

	if (!xfer->isDoingCRC() && xfer->isLoading())
		TheExperienceLevelSystem->postLoad(m_parent);

	if (version.m_minor >= 2)
		m_scalarTable->xfer(xfer);
}

// Spelled as ExperienceTrackerProgression.cpp's retail body 0x001B2380 (the
// volatile template slot keeps its add/load pair) so this visible copy's
// COMDAT is byte-identical to it.
inline const ThingTemplate *bfmeFinalTemplate(ThingTemplate *const volatile *templateSlot)
{
	const ThingTemplate *t = *templateSlot;
	if (t == 0)
		return 0;
	if (t->m_nextOverride)
		t = static_cast<const ThingTemplate *>(t->m_nextOverride->getFinalOverride());
	return t;
}

inline bool ExperienceTracker::isTrainable() const
{
	return bfmeFinalTemplate(&m_parent->m_template)->m_isTrainable;
}

bool ExperienceTracker::isAcceptingExperiencePoints() const
{
	if (m_parent->m_status & 0x20000000)
		return false;

	return isTrainable() || (m_experienceSink != 0);
}
