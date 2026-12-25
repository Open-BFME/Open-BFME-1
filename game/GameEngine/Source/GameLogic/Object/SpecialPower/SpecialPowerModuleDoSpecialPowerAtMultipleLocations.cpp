// cl: /DNDEBUG /MD
//
// SpecialPowerModule::doSpecialPowerAtMultipleLocations, retail RVA 0x0026A690.
//
// The SpecialPowerModule base implementation, shared by every concrete special
// power that does not override it: slot 14 of the SpecialPowerModuleInterface
// vftable, which each constructor stores at object offset +0x10, and of
// SpecialPowerModule's own table 0x010B7B00 (constructor 0x002693E0). `this` is
// the interface sub-object; -0x10 reaches the Module base, where +4 is the
// module data and +8 the object.
// Evidence: targets/game/reverse/identity_evidence/specialpower-slot13-14-locations.md
//
// The shape is SpecialPowerModule::doSpecialPowerAtMultipleLocations of the first
// Generals (inputs/reference/CnC_Generals_Zero_Hour/Generals/Code/GameEngine/Source/
// GameLogic/Object/SpecialPower/SpecialPowerModule.cpp:598), which Zero Hour
// replaced by doSpecialPowerUsingWaypoints. It is the only caller that gives
// initiateIntentToDoSpecialPower a count. finish is upstream's triggerSpecialPower.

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
	virtual void slot13();
	virtual void doSpecialPowerAtMultipleLocations(const Coord3D *locations, Int locCount, UnsignedInt commandOptions) = 0;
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
	virtual void doSpecialPowerAtMultipleLocations(const Coord3D *locations, Int locCount, UnsignedInt commandOptions);

private:
	char m_pad14[4];
	Int m_pausedCount;
};

extern "C" void __cdecl __identifier("?j_000361ab@@YAXXZ")();
extern "C" void __cdecl __identifier("?j_000251ad@@YAXXZ")();

void SpecialPowerModule::doSpecialPowerAtMultipleLocations(const Coord3D *locations, Int locCount, UnsignedInt commandOptions)
{
	union { void (*raw)(); void (SpecialPowerModuleBaseView::*member)(
		const Object *, const Coord3D *, UnsignedInt, Int); }
		intent = { __identifier("?j_000361ab@@YAXXZ") };
	union { void (*raw)(); void (SpecialPowerModuleBaseView::*member)(const Coord3D *); }
		finish = { __identifier("?j_000251ad@@YAXXZ") };
	if ((commandOptions & 0x40000) == 0)
	{
		if (m_pausedCount > 0)
			return;
		if (m_object[0x1a4 / 4] != 0)
			return;
	}
	SpecialPowerModuleBaseView *mod = this;
	(mod->*intent.member)(0, locations, commandOptions, locCount);
	if (m_moduleData[0xc] == 0)
		(mod->*finish.member)(0);
}
