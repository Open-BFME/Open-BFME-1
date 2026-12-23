// cl: /DNDEBUG /MD /EHsc
//
// GateOpenAndCloseBehavior's constructor, recovered as real C++ in place of
// the byte dump that previously held this address.
//
// Three source-shape choices carry the byte match. The module-data pointer is
// read into a local only where it is first needed, so the shared -1 stays in
// EAX across the inlined UpdateModule constructor and reaches the +0x40 field
// before EAX is reloaded with the module data. The +0x30 flag is assigned
// after the +0x28 mode, which lets MSVC keep the constant 1 in EDX for both
// the +0x44 field and that flag. The remaining fields keep the order in which
// retail stores them.
//
// Field names beyond the recovered base chain are still unknown, so they carry
// their offsets. The base chain itself is real: ObjectModule at 0x00113C60 is
// matched, and BehaviorModule and UpdateModule are inlined here.

#include "../../../../Include/Common/ScalarTypes.h"
class Thing;
class ModuleData;
class Object;

// Retail [0x012F0898] is EA's GameLogic *TheGameLogic (see
// game/GameEngine/Source/GameLogic/System/GameLogic.cpp); the canonical
// declaration is what links. GateOpenAndCloseBehavior reads the current
// simulation frame off it; only the +0x3c slot (GameLogic::getFrame's
// m_frame, inlined) is recovered here, so the view is cast at the use.
class GameLogic;
extern GameLogic *TheGameLogic; // retail [0x012F0898]

struct GameLogicFrameView
{
	unsigned char m_pad00[0x3c];
	int m_frame;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();
protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void getBehaviorModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual int update() = 0;
	virtual UnsignedInt getDisabledTypesToProcess() const = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModuleView(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModuleView, public UpdateModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModuleView(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}
	virtual ~UpdateModule() {}
protected:
	UnsignedInt m_nextCallFrameAndPhase;
	int m_indexInLogic;
	UnsignedInt m_updateState;
};

// Address-derived placeholder: a second, otherwise unidentified interface that
// GateOpenAndCloseBehavior implements ahead of UpdateModule (its vtable pointer
// sits at object offset 0, one slot before UpdateModule's own subobject).
class GateOpenAndCloseBehaviorFirstBase
{
public:
	virtual void slot();
};

struct GateOpenAndCloseBehaviorModuleDataView
{
	unsigned char m_pad00[8];
	unsigned char m_startsClosed;
	unsigned char m_pad09[3];
	UnsignedInt m_openCloseFrames;
};

class GateOpenAndCloseBehavior : public GateOpenAndCloseBehaviorFirstBase, public UpdateModule
{
public:
	GateOpenAndCloseBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~GateOpenAndCloseBehavior() {}
	virtual void slot();
	virtual void getBehaviorModuleInterface();
	virtual int update();
	virtual UnsignedInt getDisabledTypesToProcess() const;

private:
	int m_field24;
	int m_field28;
	int m_field2c;
	bool m_field30;
	float m_field34;
	float m_field38;
	int m_field3c;
	int m_field40;
	int m_field44;
	unsigned char m_field48;
};

// ??0GateOpenAndCloseBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
GateOpenAndCloseBehavior::GateOpenAndCloseBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	m_field40 = -1;
	m_field44 = 1;
	m_field48 = 0;
	const GateOpenAndCloseBehaviorModuleDataView *data =
		reinterpret_cast<const GateOpenAndCloseBehaviorModuleDataView *>(m_moduleData);
	m_field28 = (data->m_startsClosed == 0) ? 3 : 1;
	m_field30 = true;
	m_field38 = 100.0f / (float)data->m_openCloseFrames;
	m_field34 = 100.0f;
	m_field3c = ((GameLogicFrameView *)TheGameLogic)->m_frame;
	m_field2c = 0;
	m_field24 = 0;
}
