// cl: /DNDEBUG /MD
//
// SpecialPowerModule::doSpecialPowerAtLocation, retail RVA 0x0026A620.
//
// The SpecialPowerModule base implementation, shared by every concrete special
// power that does not override it: slot 13 of the SpecialPowerModuleInterface
// vftable, which each constructor stores at object offset +0x10, and of
// SpecialPowerModule's own table 0x010B7B00 (constructor 0x002693E0). `this` is
// the interface sub-object; -0x10 reaches the Module base, where +4 is the
// module data and +8 the object.
// Evidence: targets/game/reverse/identity_evidence/specialpower-slot13-14-locations.md
//
// The shape is upstream's SpecialPowerModule::doSpecialPowerAtLocation
// (inputs/reference/CnC_Generals_Zero_Hour/Generals/Code/GameEngine/Source/GameLogic/
// Object/SpecialPower/SpecialPowerModule.cpp): bail while m_pausedCount is
// positive or the object is disabled, tell the update modules the intent, and
// trigger immediately unless the module data says the update module starts the
// attack. Generals has no angle parameter; Zero Hour added it.

#include "../../../../Include/Common/ScalarTypes.h"

class Object;
class Coord3D;

class SpecialPowerModuleInterface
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
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void doSpecialPowerAtLocation(const Coord3D *loc, UnsignedInt commandOptions) = 0;
};

// The Module part ahead of the interface sub-object: vptr, module data at
// +4, Object at +8.
class SpecialPowerModuleBaseView
{
public:
	virtual void baseSlot00();

	unsigned char *m_moduleData;
	void **m_object;
	char m_pad0C[4];
};

class SpecialPowerModule : public SpecialPowerModuleBaseView, public SpecialPowerModuleInterface
{
public:
	virtual void doSpecialPowerAtLocation(const Coord3D *loc, UnsignedInt commandOptions);

protected:
	void triggerSpecialPower(const Coord3D *location);

private:
	char m_pad14[4];
	Int m_pausedCount;
};

extern "C" void __cdecl __identifier("?j_000361ab@@YAXXZ")();

/**
 * @ai-edited
 * Calls the protected initiateIntentToDoSpecialPower through its ILT thunk, as
 * the sibling SpecialPowerModule TUs do.
 */
void SpecialPowerModule::doSpecialPowerAtLocation(const Coord3D *loc, UnsignedInt commandOptions)
{
	if ((commandOptions & 0x40000) == 0)
	{
		if (m_pausedCount > 0)
			return;
		if (m_object[0x1a4 / 4] != 0)
			return;
	}
	SpecialPowerModule *mod = this;
	union { void (*raw)(); void (SpecialPowerModuleBaseView::*member)(
		const Object *, const Coord3D *, UnsignedInt, UnsignedInt); }
		intent = { __identifier("?j_000361ab@@YAXXZ") };
	(mod->*intent.member)(0, loc, commandOptions, 0);
	if (m_moduleData[0xc] == 0)
		mod->triggerSpecialPower(loc);
}
