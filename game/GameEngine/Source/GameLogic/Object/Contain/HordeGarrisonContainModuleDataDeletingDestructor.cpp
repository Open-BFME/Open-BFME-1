// cl: /O2

// The constructor at 0x0024D190 identifies this 30-byte scalar-deleting
// destructor as the HordeGarrisonContainModuleData vtable slot.
// Declared only: the constructor source defines these slots.
class __declspec(novtable) HordeGarrisonContainFoldedBase
{
public:
	virtual ~HordeGarrisonContainFoldedBase();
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

class HordeGarrisonContainModuleData : public HordeGarrisonContainFoldedBase
{
public:
	virtual ~HordeGarrisonContainModuleData();
	virtual void moduleDataSlot06();
};

void forceHordeGarrisonContainModuleDataDeletingDestructor(const HordeGarrisonContainModuleData &that)
{
	HordeGarrisonContainModuleData value(that);
}
