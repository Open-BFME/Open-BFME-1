// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringinline
// stlport
// NAMED_USE_COMMANDBUTTON_ON_NEAREST_GARRISONED_BUILDING at retail RVA
// 0x002FA2D0. The action template at index 425 names this handler.

#include "StringInline.h"
#include <bitset>

#include "../../../Include/Common/ScalarTypes.h"



class Object;
class Player;
class CommandButton;

#include "../../../../Libraries/Include/Lib/Coord3D.h"

template <size_t NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	__declspec(nothrow) BitFlags(BogusInitType, Int bit);
	~BitFlags() {}

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<192> KindOfMaskType;

#define MAKE_KINDOF_MASK(bit) KindOfMaskType(KindOfMaskType::kInit, (bit))

extern const KindOfMaskType KINDOFMASK_NONE;

class ScriptEngine
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21() = 0;
	virtual void slot22() = 0;
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual void slot25() = 0;
	virtual Object *getUnitNamed(const AsciiString &name) = 0;
};

class ControlBar
{
public:
	const CommandButton *findCommandButton(const AsciiString &name);
};

class CommandButton
{
public:
	Bool isReady(const Object *sourceObj) const;
};

#include "../command_source_type.h"

class Object
{
public:
	const Coord3D *getPosition() const
	{
		return &m_position;
	}

	Player *getControllingPlayer() const;
	Bool bfmeCanUseCommandButton(const CommandButton *button) const;
	void doCommandButtonAtObject(const CommandButton *button, Object *target,
		CommandSourceType source, Bool playVoiceResponse);

private:
	unsigned char m_beforePosition[0x38];
	Coord3D m_position;
};

extern "C" void * const __identifier("??_7PartitionFilter@@6B@");
extern "C" void * const __identifier("??_7PartitionFilterSameMapStatus@@6B@");
extern "C" void * const __identifier("??_7PartitionFilterValidCommandButtonTarget@@6B@");
extern "C" void * const __identifier("??_7PartitionFilterGarrisonable@@6B@");
extern "C" void * const __identifier("??_7PartitionFilterPlayerAffiliation@@6B@");

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	inline ~PartitionFilter() { m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilter@@6B@"))); }
	PartitionFilter *link(PartitionFilter *next);

	void *m_vptr;
	PartitionFilter *m_next;
};

class PartitionFilterSameMapStatus : public PartitionFilter
{
public:
	PartitionFilterSameMapStatus(const Object *object)
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilterSameMapStatus@@6B@")));
		m_object = object;
	}

private:
	const Object *m_object;
};

class PartitionFilterValidCommandButtonTarget : public PartitionFilter
{
public:
	PartitionFilterValidCommandButtonTarget(Object *source,
		const CommandButton *button, Bool match, CommandSourceType sourceType)
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilterValidCommandButtonTarget@@6B@")));
		m_source = source;
		m_button = button;
		m_match = match;
		m_sourceType = sourceType;
	}

private:
	Object *m_source;
	const CommandButton *m_button;
	Bool m_match;
	CommandSourceType m_sourceType;
};

class PartitionFilterGarrisonable : public PartitionFilter
{
public:
	PartitionFilterGarrisonable(Bool match)
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilterGarrisonable@@6B@")));
		m_match = match;
	}

private:
	Bool m_match;
};

class PartitionFilterPlayerAffiliation : public PartitionFilter
{
public:
	PartitionFilterPlayerAffiliation(const Player *player,
		unsigned int affiliation, Bool match)
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilterPlayerAffiliation@@6B@")));
		m_player = player;
		m_match = match;
		m_affiliation = affiliation;
	}

private:
	const Player *m_player;
	Bool m_match;
	unsigned int m_affiliation;
};

struct VptrZeroBlock24
{
	unsigned int m_dword00;
	unsigned int m_dword04;
	unsigned int m_dword08;
	unsigned int m_dword0c;
	unsigned int m_dword10;
	unsigned int m_dword14;
};

class Rva000C3DD0VptrZeroBlockObject : public PartitionFilter
{
public:
	__declspec(nothrow) Rva000C3DD0VptrZeroBlockObject(
		const VptrZeroBlock24 &first, const VptrZeroBlock24 &second);

	VptrZeroBlock24 m_first;
	VptrZeroBlock24 m_second;
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *position, Real maxDistance,
		Int distanceCalculation, PartitionFilter *filters);
};

extern ScriptEngine *TheScriptEngine;
extern ControlBar *TheControlBar;
extern PartitionManager *ThePartitionManager;

#include "../../../Include/Common/Enums/AllowPlayerRelationship.h"







class ScriptActions
{
protected:
	void doNamedUseCommandButtonOnNearestGarrisonedBuilding(
		const AsciiString &unitName, const AsciiString &commandAbility);
};

// ?doNamedUseCommandButtonOnNearestGarrisonedBuilding@ScriptActions@@IAEXABVAsciiString@@0@Z
void ScriptActions::doNamedUseCommandButtonOnNearestGarrisonedBuilding(
	const AsciiString &unitName, const AsciiString &commandAbility)
{
	Object *unit = TheScriptEngine->getUnitNamed(unitName);
	if (!unit)
		return;

	const CommandButton *button =
		TheControlBar->findCommandButton(commandAbility);
	if (!button)
		return;

	if (!button->isReady(unit))
		return;

	if (!unit->bfmeCanUseCommandButton(button))
		return;

	Object *target = 0;
	{
		PartitionFilterSameMapStatus mapFilter(unit);
		PartitionFilterValidCommandButtonTarget validFilter(
			unit, button, true, CMD_FROM_SCRIPT);
		PartitionFilterGarrisonable garrisonableFilter(true);
		target = ThePartitionManager->getClosestObject(
			unit->getPosition(), 1000000.0f, 0,
			PartitionFilterPlayerAffiliation(
				unit->getControllingPlayer(), ALLOW_ENEMIES, true).link(
				Rva000C3DD0VptrZeroBlockObject(
					*(const VptrZeroBlock24 *)&MAKE_KINDOF_MASK(7),
					*(const VptrZeroBlock24 *)&KINDOFMASK_NONE).link(
					garrisonableFilter.link(
						validFilter.link(&mapFilter)))));
	}

	if (target)
		unit->doCommandButtonAtObject(button, target, CMD_FROM_SCRIPT, false);
}
