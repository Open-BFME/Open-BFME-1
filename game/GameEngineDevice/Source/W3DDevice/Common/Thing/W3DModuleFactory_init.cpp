// cl: /Igame/GameEngine/Source/Common/System /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib

// The retail 0x006BFFE0 body is the W3DModuleFactory initializer.  Its
// registration strings identify the sixteen module owners, while the
// surrounding constructor/factory calls establish the W3DModuleFactory /
// ModuleFactory boundary.  The local six-argument ModuleFactory model is the
// ABI already used by the matched ModuleFactory::addModuleInternal body.

#include "module_factory.h"

// The earlier present-unmatched initializer remains in W3DModuleFactory.cpp:
// its inline registrations emit other held factory methods and EH funclets.
// This TU owns the sole matched ledger row for the BFME initializer.
class W3DModuleFactory : public ModuleFactory
{
public:
	virtual void init(void);
};

// Existing address-identified ILT symbols; used only as erased callback addresses.
extern "C" void __identifier("?friend_newModuleInstance@W3DDebrisDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DBuffDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DLightDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern void j_00005ba0();
extern "C" void __identifier("?friend_newModuleData@W3DSupplyDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DDefaultDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DFloorDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DRopeDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@SpectreGunshipUpdate@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?Rva00774060@@YAXPAVRva007710F0Owner@@PAX1@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DLightDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern void j_00018282();
extern "C" void __identifier("?friend_newModuleInstance@W3DScriptedModelDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?rva00751A70Insert@@YAXPAURva00751A70Holder@@PAVRva00751A70Owner@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DTruckDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern void j_0001c373();
// Gate debt ?j_0001f0fa@@YAXXZ: reference _dp007.
extern "C" void dp007();
extern "C" void __identifier("?friend_newModuleData@W3DHordeModelDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern void j_00024915();
extern "C" void __identifier("?friend_newModuleData@W3DStreakDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern void j_0002583d();
extern "C" void __identifier("?friend_newModuleData@W3DScriptedModelDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DQuadrupedDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DQuadrupedDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DTruckDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?s4newModuleData006BF930@@YAPAUS4ModuleData006BF930@@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DSupplyDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DFloorDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DBuffDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DStreakDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DLaserDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DTreeDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?collectAssets0077F570@@YAXPAURecord0077F570@@PAVAssetList@@PAX@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DHordeModelDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleInstance@W3DTankDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern void j_00041722();
extern "C" void __identifier("?friend_newModuleInstance@W3DPropDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")() throw(...);
extern "C" void __identifier("?friend_newModuleData@W3DTreeDraw@@SAPAVModuleData@@PAVINI@@@Z")() throw(...);

// W3DTankDraw's module-data factory: retail stores its ILT slot 0x00024AFA
// (jmp 0x006BF600), pinned under the real name.
class ModuleData;
class INI;
class W3DTankDraw
{
public:
	static ModuleData *friend_newModuleData( INI *ini );
};

void W3DModuleFactory::init(void)
{
	ModuleFactory::init();

	// The registration block proves callback/data roles. Use the already
	// ledgered ILT identities without assigning semantic callback names.
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DDefaultDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&dp007), 0, 1,
		AsciiString("W3DDefaultDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DDebrisDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&dp007), 0, 1,
		AsciiString("W3DDebrisDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DScriptedModelDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DScriptedModelDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?Rva00774060@@YAXPAVRva007710F0Owner@@PAX1@Z")), 1,
		AsciiString("W3DScriptedModelDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DHordeModelDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DHordeModelDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&j_00024915), 1,
		AsciiString("W3DHordeModelDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DLaserDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@SpectreGunshipUpdate@@SAPAVModuleData@@PAVINI@@@Z")), 0, 1,
		AsciiString("W3DLaserDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DQuadrupedDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DQuadrupedDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&j_00005ba0), 1,
		AsciiString("W3DQuadrupedDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DRopeDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&dp007), 0, 1,
		AsciiString("W3DRopeDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DSupplyDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DSupplyDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&j_00041722), 1,
		AsciiString("W3DSupplyDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DTruckDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DTruckDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&j_00018282), 1,
		AsciiString("W3DTruckDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DTankDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&W3DTankDraw::friend_newModuleData),
		reinterpret_cast<const void *>(&j_0001c373), 1,
		AsciiString("W3DTankDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DTreeDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DTreeDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?collectAssets0077F570@@YAXPAURecord0077F570@@PAVAssetList@@PAX@Z")), 1,
		AsciiString("W3DTreeDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DFloorDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DFloorDraw@@SAPAVModuleData@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?rva00751A70Insert@@YAXPAURva00751A70Holder@@PAVRva00751A70Owner@@@Z")), 1,
		AsciiString("W3DFloorDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DPropDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?s4newModuleData006BF930@@YAPAUS4ModuleData006BF930@@PAVINI@@@Z")),
		reinterpret_cast<const void *>(&j_0002583d), 1,
		AsciiString("W3DPropDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DLightDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DLightDraw@@SAPAVModuleData@@PAVINI@@@Z")), 0, 1,
		AsciiString("W3DLightDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DBuffDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DBuffDraw@@SAPAVModuleData@@PAVINI@@@Z")), 0, 1,
		AsciiString("W3DBuffDraw"), 0x400);
	addModuleInternal(reinterpret_cast<const void *>(&__identifier("?friend_newModuleInstance@W3DStreakDraw@@SAPAVModule@@PAVThing@@PBVModuleData@@@Z")),
		reinterpret_cast<const void *>(&__identifier("?friend_newModuleData@W3DStreakDraw@@SAPAVModuleData@@PAVINI@@@Z")), 0, 1,
		AsciiString("W3DStreakDraw"), 0x400);
}
