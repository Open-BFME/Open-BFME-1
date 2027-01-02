// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for
// DevastateSpecialPowerModuleData. The exact constructor at 0x0025AC10
// installs dedicated vtable 0x010B47C8; slot zero routes through ILT
// 0x00034897 to this 30-byte wrapper. The wrapper calls the complete
// destructor through ILT 0x00032E25.

// The destructor is implicit: retail ~DevastateSpecialPowerModuleData at 0x0025AC80 (own ILT 0x00032E25) is a
// bare tail jump to SpecialPowerModuleData::~SpecialPowerModuleData (ILT 0x0001D7B4) with no vptr reset, the
// shape VC7.1 gives an implicit virtual destructor; both ILTs are
// ilt_oracle CONFIRMED exact.

// Selects the constructors that only make this unit emit the vftable. A copy
// constructor would emit a non-retail body under a name other units share.
struct SpecialPowerViewTag {};

class __declspec(novtable) SpecialPowerModuleData
{
public:
	virtual ~SpecialPowerModuleData();
	__forceinline SpecialPowerModuleData(SpecialPowerViewTag) {}
};

class DevastateSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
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
	__forceinline DevastateSpecialPowerModuleData(SpecialPowerViewTag tag) : SpecialPowerModuleData(tag) {}
};

// The tag constructor emits the vftable and with it ??_G.
void forceDevastateSpecialPowerModuleDataDeletingDestructor(SpecialPowerViewTag tag)
{
	DevastateSpecialPowerModuleData value(tag);
}
