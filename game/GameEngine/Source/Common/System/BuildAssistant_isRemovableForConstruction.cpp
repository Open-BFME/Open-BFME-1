// cl: /DNDEBUG /MD /EHs-c-
// readable body of ?isRemovableForConstruction@BuildAssistant@@: game/GameEngine/Source/Common/System/BuildAssistant.cpp

// BuildAssistant::isRemovableForConstruction, retail 0x000FE5D0 (90 bytes).
//
// BFME keeps the inert kind at bit 24 of ThingTemplate::m_kindof (+0xd0),
// while the two ordinary tests remain calls through Thing::isKindOf.  The
// effectively-dead flag is the low bit of Object's private status byte at
// +0x344.  These are the BFME offsets; the vendored Zero Hour headers use a
// different Object layout and cannot be included for this leaf body.

#include "../../../Include/Common/ScalarTypes.h"


enum KindOfType
{
	KINDOF_SHRUBBERY = 6,
	KINDOF_CLEARED_BY_BUILD = 50,
	KINDOF_INERT = 24
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *_vptr;
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	__declspec(dllimport) __forceinline Bool isKindOf(KindOfType kind) const
	{
		return (m_kindof & (1U << kind)) != 0;
	}

private:
	unsigned char m_pad[0xc8];
	UnsignedInt m_kindof;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	const ThingTemplate *getTemplateLocal() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl != 0 && tmpl->m_nextOverride != 0)
			tmpl = static_cast<const ThingTemplate *>(
				tmpl->m_nextOverride->getFinalOverride());
		return tmpl;
	}

	Bool isKindOf(KindOfType kind) const;

private:
	void *_vptr;
	const ThingTemplate *m_template;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public Thing
{
public:
	Bool isInert() const
	{
		return getTemplateLocal()->isKindOf(KINDOF_INERT);
	}

	Bool isEffectivelyDead() const
	{
		return *reinterpret_cast<const unsigned char *>(
			reinterpret_cast<const char *>(this) + 0x344) & 1;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BuildAssistant.h
class BuildAssistant
{
protected:
	Bool isRemovableForConstruction(Object *obj);
};

// Pick-any like the copy that BuildAssistant_isLocationClearOfObjects.cpp compiles for its own use.
// ?isRemovableForConstruction@BuildAssistant@@IAE_NPAVObject@@@Z
inline __declspec(noinline) Bool BuildAssistant::isRemovableForConstruction(Object *obj)
{
	if (obj == 0)
		return false;

	if (obj->isInert())
	{
		((void)0);
		return false;
	}

	if (obj->isKindOf(KINDOF_SHRUBBERY))
		return true;

	if (obj->isKindOf(KINDOF_CLEARED_BY_BUILD))
		return true;

	if (obj->isEffectivelyDead())
		return true;

	return false;
}

// The member is protected, so the class that emits the pick-any body derives.
class ForceBuildAssistantIsRemovable : public BuildAssistant
{
public:
	static void *emit();
};
// ?emit@ForceBuildAssistantIsRemovable@@SAPAXXZ absent-from-retail
void *ForceBuildAssistantIsRemovable::emit()
{
	Bool (BuildAssistant::*f)(Object *) = &ForceBuildAssistantIsRemovable::isRemovableForConstruction;
	return *(void **)&f;
}
