// cl: /O2 /Ob0

// Declared only: the constructor source defines these slots.
class __declspec(novtable) SpecialAbilityUpdateModuleData
{
public:
	SpecialAbilityUpdateModuleData();
	virtual ~SpecialAbilityUpdateModuleData();
	virtual void moduleDataSlot01();
	virtual void moduleDataSlot02();
	virtual void moduleDataSlot03();
	virtual void moduleDataSlot04();
	virtual void moduleDataSlot05();
	virtual void moduleDataSlot06();
	virtual void moduleDataSlot07();
	virtual void moduleDataSlot08();
	virtual void moduleDataSlot09();
	virtual void moduleDataSlot10();
	virtual void moduleDataSlot11();
	virtual void moduleDataSlot12();
	virtual void moduleDataSlot13();
	virtual void moduleDataSlot14();
	virtual void moduleDataSlot15();
	virtual void moduleDataSlot16();
};

class ModelConditionSpecialAbilityUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	virtual ~ModelConditionSpecialAbilityUpdateModuleData();

protected:
	// Protected stand-in constructor so the forcer can install the vftable;
	// its unreferenced IAE COMDAT never clashes with the real public
	// constructor (0x002982D0). The destructor (0x002984B0) is matched in
	// ModelConditionSpecialAbilityUpdateModuleDataDestructor.cpp.
	ModelConditionSpecialAbilityUpdateModuleData() {}
	friend void forceModelConditionSpecialAbilityUpdateModuleDataDeletingDestructor();
};

void forceModelConditionSpecialAbilityUpdateModuleDataDeletingDestructor()
{
	ModelConditionSpecialAbilityUpdateModuleData value;
}
