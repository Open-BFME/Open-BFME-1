// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for GrantUpgradeCreateModuleData.
// The exact constructor at 0x0024FA80 installs dedicated vtable 0x010B17B8;
// slot zero routes through ILT 0x00040291 to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x0003DEF1.

// Declared only: the constructor source defines these slots.
class __declspec(novtable) CreateModuleData
{
public:
	virtual ~CreateModuleData();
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

class GrantUpgradeCreateModuleData : public CreateModuleData
{
public:
	virtual ~GrantUpgradeCreateModuleData();
};

void forceGrantUpgradeCreateModuleDataDeletingDestructor(const GrantUpgradeCreateModuleData &that)
{
	GrantUpgradeCreateModuleData value(that);
}
