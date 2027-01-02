// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: WeaponChangeSpecialPowerModuleModuleData scalar-deleting
// destructor at retail RVA 0x0026CEE0 (30 bytes).  The matched constructor at
// 0x0026CE40 and complete virtual destructor at 0x0026CF10 establish the
// module-data class identity; its friend_newModuleData factory supplies the
// independent allocation/vtable ownership witness.

// Declared only: the constructor source defines these slots.
class __declspec(novtable) ElvenWoodSpecialPowerModuleDataBase
{
public:
	virtual ~ElvenWoodSpecialPowerModuleDataBase();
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

class WeaponChangeSpecialPowerModuleModuleData : public ElvenWoodSpecialPowerModuleDataBase
{
public:
	virtual ~WeaponChangeSpecialPowerModuleModuleData();
};

void forceWeaponChangeSpecialPowerModuleModuleDataDeletingDestructor(const WeaponChangeSpecialPowerModuleModuleData &that)
{
	WeaponChangeSpecialPowerModuleModuleData value(that);
}
