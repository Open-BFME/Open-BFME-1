// ?isMoving@AIUpdateInterface@@QBE_NXZ
// cl: /DNDEBUG /MD
// AIUpdateInterface::isMoving, retail 0x00278830.
//
// A rider asks its container's AI, unless the container is a horde; retail holds
// that self call as a loop. BFME2-Rebuild's AIUpdate.cpp isMoving gave the
// recursion. The name is Zero Hour's, confirmed by the thunk at 0x00044774.

#include "../../../../Include/Common/ScalarTypes.h"

// 0x6C is the kind the body tests; BFME 2's isMoving tests KINDOF_HORDE here.
enum KindOfType { KINDOF_BFME_6C = 0x6C };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride(void) const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	Bool isKindOf(KindOfType t) const
	{
		return (m_kindof[(UnsignedInt)t >> 5] & (1 << ((UnsignedInt)t & 31))) != 0;
	}

private:
	unsigned char m_unreconstructed_08[0xC8 - 0x08];
	UnsignedInt m_kindof[3];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	const ThingTemplate *getTemplate(void) const;
	Bool isKindOf(KindOfType t) const;

private:
	virtual ~Thing();

	const ThingTemplate *m_template;
};

inline const ThingTemplate *Thing::getTemplate(void) const
{
	const ThingTemplate *thingTemplate = m_template;
	if (thingTemplate == 0)
		return 0;
	if (thingTemplate->m_nextOverride)
		thingTemplate = (const ThingTemplate *)thingTemplate->m_nextOverride->getFinalOverride();
	return thingTemplate;
}

// Same select-any copy as Thing_isKindOf.cpp. isMoving matches only while this
// body and getFinalOverride are both visible: the compiler then knows the call
// writes no memory and keeps m_ai in a register across it.
inline __declspec(noinline) Bool Thing::isKindOf(KindOfType t) const
{
	return getTemplate()->isKindOf(t);
}

class AIUpdateInterface;

class Object : public Thing
{
public:
	unsigned char m_unmodelled_08[0x204 - 0x08];
	AIUpdateInterface *m_ai;
	unsigned char m_unmodelled_208[0x214 - 0x208];
	Object *m_containedBy;
};

#define BFME_AI_SLOT(n) virtual void unusedSlot##n();
class AIUpdateInterface
{
public:
	BFME_AI_SLOT(0) BFME_AI_SLOT(1) BFME_AI_SLOT(2) BFME_AI_SLOT(3) BFME_AI_SLOT(4) BFME_AI_SLOT(5) BFME_AI_SLOT(6) BFME_AI_SLOT(7)
	BFME_AI_SLOT(8) BFME_AI_SLOT(9) BFME_AI_SLOT(10) BFME_AI_SLOT(11) BFME_AI_SLOT(12) BFME_AI_SLOT(13) BFME_AI_SLOT(14) BFME_AI_SLOT(15)
	BFME_AI_SLOT(16) BFME_AI_SLOT(17) BFME_AI_SLOT(18) BFME_AI_SLOT(19) BFME_AI_SLOT(20) BFME_AI_SLOT(21) BFME_AI_SLOT(22) BFME_AI_SLOT(23)
	BFME_AI_SLOT(24) BFME_AI_SLOT(25) BFME_AI_SLOT(26) BFME_AI_SLOT(27) BFME_AI_SLOT(28) BFME_AI_SLOT(29) BFME_AI_SLOT(30) BFME_AI_SLOT(31)
	BFME_AI_SLOT(32) BFME_AI_SLOT(33) BFME_AI_SLOT(34) BFME_AI_SLOT(35) BFME_AI_SLOT(36) BFME_AI_SLOT(37) BFME_AI_SLOT(38) BFME_AI_SLOT(39)
	BFME_AI_SLOT(40) BFME_AI_SLOT(41) BFME_AI_SLOT(42) BFME_AI_SLOT(43) BFME_AI_SLOT(44) BFME_AI_SLOT(45) BFME_AI_SLOT(46) BFME_AI_SLOT(47)
	BFME_AI_SLOT(48) BFME_AI_SLOT(49) BFME_AI_SLOT(50) BFME_AI_SLOT(51) BFME_AI_SLOT(52) BFME_AI_SLOT(53) BFME_AI_SLOT(54) BFME_AI_SLOT(55)
	BFME_AI_SLOT(56) BFME_AI_SLOT(57) BFME_AI_SLOT(58) BFME_AI_SLOT(59) BFME_AI_SLOT(60) BFME_AI_SLOT(61) BFME_AI_SLOT(62) BFME_AI_SLOT(63)
	BFME_AI_SLOT(64) BFME_AI_SLOT(65) BFME_AI_SLOT(66) BFME_AI_SLOT(67) BFME_AI_SLOT(68) BFME_AI_SLOT(69) BFME_AI_SLOT(70) BFME_AI_SLOT(71)
	BFME_AI_SLOT(72) BFME_AI_SLOT(73) BFME_AI_SLOT(74) BFME_AI_SLOT(75) BFME_AI_SLOT(76) BFME_AI_SLOT(77) BFME_AI_SLOT(78) BFME_AI_SLOT(79)
	BFME_AI_SLOT(80) BFME_AI_SLOT(81) BFME_AI_SLOT(82) BFME_AI_SLOT(83) BFME_AI_SLOT(84) BFME_AI_SLOT(85) BFME_AI_SLOT(86) BFME_AI_SLOT(87)
	BFME_AI_SLOT(88) BFME_AI_SLOT(89) BFME_AI_SLOT(90) BFME_AI_SLOT(91) BFME_AI_SLOT(92) BFME_AI_SLOT(93) BFME_AI_SLOT(94) BFME_AI_SLOT(95)
	virtual Bool isIdle() const;

	Bool isMoving() const;

private:
	unsigned char m_unmodelled_04[4];
	Object *m_object;
	unsigned char m_unmodelled_0C[0x1D8 - 0x0C];
	Int m_locomotorGoalType;
	unsigned char m_unmodelled_1DC[0x324 - 0x1DC];
	Bool m_flag324;
};

Bool AIUpdateInterface::isMoving() const
{
	const Object *container = m_object->m_containedBy;
	if (container && container->m_ai && !container->isKindOf(KINDOF_BFME_6C))
		return container->m_ai->isMoving();

	if (m_flag324)
		return true;
	if (isIdle())
		return false;
	return m_locomotorGoalType != 0 ? true : false;
}
