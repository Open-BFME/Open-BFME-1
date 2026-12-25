// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for
// CombineHordeSpecialPowerModuleData. The exact constructor at 0x002598A0
// installs dedicated vtable 0x010B3EC8; slot zero routes through ILT
// 0x0002A072 to this 30-byte wrapper. The wrapper calls the derived complete
// destructor through ILT 0x0000B37F.

// The destructor is implicit: retail ~CombineHordeSpecialPowerModuleData at 0x00259900 (own ILT 0x0000B37F) is a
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

class CombineHordeSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	__forceinline CombineHordeSpecialPowerModuleData(SpecialPowerViewTag tag) : SpecialPowerModuleData(tag) {}
};

// The tag constructor emits the vftable and with it ??_G.
void forceCombineHordeSpecialPowerModuleDataDeletingDestructor(SpecialPowerViewTag tag)
{
	CombineHordeSpecialPowerModuleData value(tag);
}
