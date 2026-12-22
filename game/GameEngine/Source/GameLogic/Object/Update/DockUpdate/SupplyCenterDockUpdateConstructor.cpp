// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: SupplyCenterDockUpdate module ctor.
// Out-of-line base MI, then four most-derived vtbls at +0/+0xC/+0x10/+0x20.

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
private:
	void *m_vptr;
	unsigned char m_data[8];
};

class SupplyCenterDockUpdateIface1
{
private:
	void *m_vptr;
};

class SupplyCenterDockUpdateIface2
{
private:
	void *m_vptr;
	unsigned char m_pad[0xC];
};

class SupplyCenterDockUpdateIface3
{
private:
	void *m_vptr;
};

// The base call leaves through ILT 0x00048EA5, whose jmp target is
// 0x006CD4B0 = the body the ledger owns as
// ??0DockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z (0x002CD4B0, matched in
// DockUpdateConstructorBfme.cpp).  Upstream, SupplyCenterDockUpdate derives
// from DockUpdate, so that is also the real spelling of this base.
class DockUpdate : public BehaviorModule,
	public SupplyCenterDockUpdateIface1,
	public SupplyCenterDockUpdateIface2,
	public SupplyCenterDockUpdateIface3
{
public:
	DockUpdate(Thing *thing, const ModuleData *moduleData);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyCenterDockUpdate.h
class SupplyCenterDockUpdate : public DockUpdate
{
public:
	SupplyCenterDockUpdate(Thing *thing, const ModuleData *moduleData);
};

extern "C" void * const __identifier("??_7SupplyCenterDockUpdate@@6BBehaviorModule@@@");
extern "C" void * const __identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface1@@@");
extern "C" void * const __identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface2@@@");
extern "C" void * const __identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface3@@@");

// ??0SupplyCenterDockUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
SupplyCenterDockUpdate::SupplyCenterDockUpdate(Thing *thing, const ModuleData *moduleData)
	: DockUpdate(thing, moduleData)
{
	char *base = reinterpret_cast<char *>(this);
	*reinterpret_cast<void * const **>(base + 0x00) = &__identifier("??_7SupplyCenterDockUpdate@@6BBehaviorModule@@@");
	*reinterpret_cast<void * const **>(base + 0x0C) = &__identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface1@@@");
	*reinterpret_cast<void * const **>(base + 0x10) = &__identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface2@@@");
	*reinterpret_cast<void * const **>(base + 0x20) = &__identifier("??_7SupplyCenterDockUpdate@@6BSupplyCenterDockUpdateIface3@@@");
}
