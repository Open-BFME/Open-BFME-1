// cl: /DNDEBUG /MD /EHsc

// DelayedLuaEventUpdate's complete and scalar-deleting destructors.
// The complete virtual destructor emits both retail bodies; the wrapper at
// 0x0028BFC0 calls it through ILT 0x0001B531. Constructor 0x0028BEF0, the
// factory, module name, and vtable 0x00CBD3B4 independently establish identity.
//
// The smallest instance of the module-destructor shape
// OpenContainDestructors.cpp works out in full: three vptr writes at 0x00,
// 0x0C and 0x10, one container member, then the inlined ~UpdateModule and
// ~BehaviorModule vptr restores (0x109CBAC at 0x10, 0x109CB5C at 0x00,
// 0x109CA98 at 0x0C) and the out-of-line base destructor at 0x00113D40.
//
// UpdateModule ends at 0x20 and the member sits at 0x24, so this class adds one
// word of its own ahead of it. The member is an _STL::list<int> reached through
// the 0x000E5E70 copy of _List_base<int>::~_List_base.


class Gen_uw_00013156
{
public:
	~Gen_uw_00013156();

private:
	void *m_p;
};

class Gen_dtor_00113d40
{
public:
	virtual ~Gen_dtor_00113d40();

private:
	const void *m_moduleData;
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
	virtual void updateModuleInterface() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Gen_dtor_00113d40
{
private:
	void *m_object;
};

extern "C" const void *__identifier("??_7BehaviorModule@@6BObjectModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
extern "C" const void *__identifier("??_7UpdateModule@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class __declspec(novtable) BehaviorModuleView : public ObjectModule, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BObjectModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(ObjectModule)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class __declspec(novtable) UpdateModuleView : public BehaviorModuleView, public UpdateModuleInterface
{
public:
	virtual ~UpdateModuleView()
	{
		*(const void ***)((unsigned char *)this + sizeof(BehaviorModuleView)) = __identifier("??_7UpdateModule@@6B@");
	}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;					///< out to sizeof() == 0x20
};

class DelayedLuaEventUpdate : public UpdateModuleView
{
protected:
	virtual ~DelayedLuaEventUpdate();

private:
	unsigned char m_unreconstructed_20[4];		///< retail this+0x20
	// The member at 0x24 is destroyed through the ILT thunk at RVA 0x13156,
	// which the ledger pins only under a synthetic name. Using that existing
	// pin rather than inventing a type -- the same convention the model file
	// already uses for Gen_dtor_00113d40.
	Gen_uw_00013156 m_member;					///< retail this+0x24
};

// ??1DelayedLuaEventUpdate@@MAE@XZ
DelayedLuaEventUpdate::~DelayedLuaEventUpdate()
{
}
