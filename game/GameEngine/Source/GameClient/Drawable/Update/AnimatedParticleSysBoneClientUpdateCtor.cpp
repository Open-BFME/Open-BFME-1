// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: AnimatedParticleSysBoneClientUpdate's constructor, retail 0x00602ED0.
//
// Forwards both arguments to the DrawableModule constructor at ILT 0x00002874,
// stores its own vtable at +0, and zeroes a dword at +0x0c.
//
// That store is the one thing ZH does not explain: ZH's AnimatedParticleSysBoneClientUpdate
// constructor has an empty body and initialises nothing, so BFME's carries a
// member of its own. Its offset puts DrawableModule at twelve bytes -- vtable
// plus two -- and says nothing about what the member holds, so it is left
// unnamed.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("??_GClientUpdateModule@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva006030B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@AnimatedParticleSysBoneClientUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00603070Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00602eb0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva00602F00Named@@QBEPBDXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class DrawableModule
{
public:
	DrawableModule(Thing *thing, const ModuleData *moduleData);		///< ILT 0x00002874
	virtual void moduleSlot00() = 0;

private:
	const ModuleData *m_moduleData;					///< retail this+0x04
	void *m_drawable;								///< retail this+0x08
public:
	BFME_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Module/AnimatedParticleSysBoneClientUpdate.h
class AnimatedParticleSysBoneClientUpdate : public DrawableModule
{
public:
	AnimatedParticleSysBoneClientUpdate(Thing *thing, const ModuleData *moduleData);
	virtual void clientUpdateModuleAnchor();

private:
	int m_unreconstructed_0c;						///< retail this+0x0c, zeroed here
public:
	BFME_TABLE_SLOT( moduleSlot00, DrawableModule, "??_GClientUpdateModule@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( moduleSlot01, DrawableModule, "?Rva006030B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, DrawableModule, "?name@Rva00602F00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, DrawableModule, "?invoke@Rva00603070Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, DrawableModule, "?getClassMemoryPool@AnimatedParticleSysBoneClientUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, DrawableModule, "?m@Gen_00602eb0@@QAE_NXZ" )
};

// ??0AnimatedParticleSysBoneClientUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
AnimatedParticleSysBoneClientUpdate::AnimatedParticleSysBoneClientUpdate(Thing *thing, const ModuleData *moduleData) :
	DrawableModule(thing, moduleData),
	m_unreconstructed_0c(0)
{
}
