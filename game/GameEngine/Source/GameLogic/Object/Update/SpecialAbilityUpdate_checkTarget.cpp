// cl: /O2 /DNDEBUG /DWIN32 /MD /EHsc
// ?checkTarget@SpecialAbilityUpdate@@QAE_NPAVObject@@@Z

#include "../../../../Include/Common/ScalarTypes.h"


typedef Int ObjectID;

class UpgradeTemplate;

class BfmeThingND
{
public:
	void *bfmeFindND(const UnsignedInt *mask);
};

class UpgradeCenter;
extern UpgradeCenter *TheUpgradeCenter;
extern "C" void __identifier("?bfmeFindND@BfmeThingND@@QAEPAUBfmeNodeND@@PBI@Z")() throw(...);
extern "C" void __identifier("?affectedByUpgrade@Object@@QBE_NPBVUpgradeTemplate@@@Z")() throw(...);

static void *bfmeFindUpgrade(const UnsignedInt *mask)
{
	typedef void *(BfmeThingND::*Function)(const UnsignedInt *);
	union { void (*raw)(void); Function member; } fn;
	fn.raw = __identifier("?bfmeFindND@BfmeThingND@@QAEPAUBfmeNodeND@@PBI@Z");
	return (reinterpret_cast<BfmeThingND *>(TheUpgradeCenter)->*fn.member)(mask);
}

class HordeContainInterface
{
public:
	virtual Bool slot00() = 0; virtual Bool slot01() = 0;
	virtual Bool slot02() = 0; virtual Bool slot03() = 0;
	virtual Bool slot04() = 0; virtual Bool slot05() = 0;
	virtual Bool slot06() = 0; virtual Bool slot07() = 0;
	virtual Bool slot08() = 0; virtual Bool slot09() = 0;
	virtual Bool slot10() = 0; virtual Bool slot11() = 0;
	virtual Bool slot12() = 0; virtual Bool slot13() = 0;
	virtual Bool slot14() = 0; virtual Bool slot15() = 0;
	virtual Bool slot16() = 0; virtual Bool slot17() = 0;
	virtual Bool slot18() = 0; virtual Bool slot19() = 0;
	virtual Bool slot20() = 0; virtual Bool slot21() = 0;
	virtual Bool slot22() = 0; virtual Bool slot23() = 0;
	virtual Bool slot24() = 0; virtual Bool slot25() = 0;
	virtual Bool slot26() = 0; virtual Bool slot27() = 0;
	virtual Bool slot28() = 0; virtual Bool slot29() = 0;
	virtual Bool slot30() = 0; virtual Bool slot31() = 0;
	virtual Bool slot32() = 0; virtual Bool slot33() = 0;
	virtual Bool slot34() = 0; virtual Bool slot35() = 0;
	virtual Bool slot36() = 0; virtual Bool slot37() = 0;
	virtual Bool slot38() = 0; virtual Bool slot39() = 0;
	virtual Bool slot40() = 0; virtual Bool canReceive(void *upgrade) = 0;
};

class ContainModuleInterface
{
public:
	virtual Bool slot00() = 0; virtual Bool slot01() = 0;
	virtual Bool slot02() = 0; virtual Bool slot03() = 0;
	virtual Bool slot04() = 0; virtual Bool slot05() = 0;
	virtual Bool slot06() = 0; virtual Bool slot07() = 0;
	virtual Bool slot08() = 0; virtual Bool slot09() = 0;
	virtual Bool slot10() = 0; virtual Bool slot11() = 0;
	virtual Bool slot12() = 0; virtual Bool slot13() = 0;
	virtual Bool slot14() = 0; virtual Bool slot15() = 0;
	virtual Bool slot16() = 0; virtual Bool slot17() = 0;
	virtual Bool slot18() = 0; virtual Bool slot19() = 0;
	virtual Bool slot20() = 0; virtual Bool slot21() = 0;
	virtual Bool slot22() = 0; virtual Bool slot23() = 0;
	virtual Bool slot24() = 0; virtual Bool slot25() = 0;
	virtual HordeContainInterface *getHordeContainInterface() = 0;
};

#define BFME_HAVE_OBJECTID
#include "../object.h"

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};

extern GameLogic *TheGameLogic;

class SpecialAbilityUpdate
{
public:
	Bool checkTarget(Object *target);
};

// ?checkTarget@SpecialAbilityUpdate@@QAE_NPAVObject@@@Z
Bool SpecialAbilityUpdate::checkTarget(Object *target)
{
	Object *source = *reinterpret_cast<Object **>(
		reinterpret_cast<char *>(this) + 8);
	void *upgrade = bfmeFindUpgrade(reinterpret_cast<const UnsignedInt *>(
		reinterpret_cast<const char *>(source) + 0x224));

	if (upgrade == 0)
		return false;

	if (target->m_containedBy != 0)
	{
		Object *producer = TheGameLogic->findObjectByID(target->m_producerID);
		if (producer == 0)
			goto fail;

		ContainModuleInterface *contain = producer->m_contain;
		if (contain == 0)
			goto fail;

		HordeContainInterface *horde = contain->getHordeContainInterface();
		if (horde == 0)
			goto fail;

		if (horde->canReceive(upgrade))
			return true;
		goto fail;
	}

	typedef Bool (Object::*AffectedByUpgrade)(const UpgradeTemplate *) const;
	union { void (*fn)(); AffectedByUpgrade call; } u = { __identifier("?affectedByUpgrade@Object@@QBE_NPBVUpgradeTemplate@@@Z") };
	if ((target->*u.call)(
		reinterpret_cast<const UpgradeTemplate *>(upgrade)))
		return true;

fail:
	return false;
}
