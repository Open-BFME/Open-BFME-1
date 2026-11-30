// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for
// DeflectSpecialPowerModuleData. The exact constructor at 0x0025A600
// installs dedicated vtable 0x010B4520; slot zero routes through ILT
// 0x0003A70B to this 30-byte wrapper. The wrapper calls the complete
// destructor through ILT 0x00033AF0.


// ??1DeflectSpecialPowerModuleData@@UAE@XZ is pinned at 0x00033AF0, the ILT row ?j_00033af0@@YAXXZ; nothing defines the name, so bind
// it to that row (the address retail calls) instead of adding a second voice.
#pragma comment(linker, "/alternatename:??1DeflectSpecialPowerModuleData@@UAE@XZ=?j_00033af0@@YAXXZ")
class DeflectSpecialPowerModuleData
{
public:
	virtual ~DeflectSpecialPowerModuleData();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceDeflectSpecialPowerModuleDataDeletingDestructor(const DeflectSpecialPowerModuleData &that)
{
	DeflectSpecialPowerModuleData value(that);
}
