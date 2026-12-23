// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// A module destructor landed as a relocation-blind twin of
// game/GameEngine/Source/Common/AutoAbilityBehaviorDestructorThunk.cpp
// (0x001ED6E0).  Every differing slot is a per-class symbol -- its own EH
// table and its own three vtables -- so giving the class a distinct name is
// the whole conversion.  The class is named after its address: nothing in
// these bytes says which module it is.

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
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
	unsigned int m_14;
	int m_18;
	int m_1c;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "ascii_string.h"


class Open2Module28AC90 : public UpdateModuleView
{
public:
	virtual ~Open2Module28AC90();

private:
	AsciiString m_20;
};

// @??1Open2Module28AC90@@UAE@XZ 0x0028AC90
Open2Module28AC90::~Open2Module28AC90()
{
}
