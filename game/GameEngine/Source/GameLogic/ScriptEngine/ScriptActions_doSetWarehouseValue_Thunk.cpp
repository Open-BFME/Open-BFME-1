// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?doSetWarehouseValue@ScriptActions@@: game/GameEngine/Source/GameLogic/ScriptEngine/ScriptActions.cpp

#include "../../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"
#include "../../../Include/Common/NameKeyType.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyWarehouseDockUpdate.h
class SupplyWarehouseDockUpdate
{
public:
	void setCashValue(Int);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Module;
class Object
{
protected:
	Module *findModule(NameKeyType key) const;
	friend class ScriptActions;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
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
	virtual void slot26() = 0;
	virtual Object *getUnitNamed(AsciiString) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
class NameKeyGenerator
{
public:
	Int nameToKey(const char *name);
};

extern ScriptEngine *TheScriptEngine;
extern NameKeyGenerator *TheNameKeyGenerator;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptActions.h
class ScriptActions
{
protected:
	void doSetWarehouseValue(const AsciiString &, Int);
};

// ?doSetWarehouseValue@ScriptActions@@IAEXABVAsciiString@@H@Z
void ScriptActions::doSetWarehouseValue(const AsciiString &warehouseName, Int cashValue)
{
	Object *object = TheScriptEngine->getUnitNamed(warehouseName);
	if (!object)
		return;

	static const Int warehouseModuleKey = TheNameKeyGenerator->nameToKey("SupplyWarehouseDockUpdate");
	SupplyWarehouseDockUpdate *warehouse = reinterpret_cast<SupplyWarehouseDockUpdate *>(
		object->findModule(static_cast<NameKeyType>(warehouseModuleKey)));
	if (warehouse)
		warehouse->setCashValue(cashValue);
}
