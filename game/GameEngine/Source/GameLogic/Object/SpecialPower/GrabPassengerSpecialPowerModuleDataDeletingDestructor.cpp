// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GrabPassengerSpecialPowerModuleData scalar deleting destructor.
// Its matched constructor installs vtable 0x010B5848, whose slot zero reaches
// this wrapper through ILT 0x0000FC09.  The empty derived destructor is folded
// with SpecialPowerModuleData::~SpecialPowerModuleData in the retail image.

// Selects the constructors that only make this unit emit the vftable. A copy
// constructor would emit a non-retail body under a name other units share.
struct SpecialPowerViewTag {};

class __declspec(novtable) SpecialPowerModuleData
{
public:
	virtual ~SpecialPowerModuleData();
	__forceinline SpecialPowerModuleData(SpecialPowerViewTag) {}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033c12@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1GrabPassengerSpecialPowerModuleData@@UAE@XZ=?j_00033c12@@YAXXZ")
};

class GrabPassengerSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	__forceinline GrabPassengerSpecialPowerModuleData(SpecialPowerViewTag tag) : SpecialPowerModuleData(tag) {}
	friend void forceGrabPassengerSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag);
public:
	__declspec(noinline) virtual ~GrabPassengerSpecialPowerModuleData();
};

// ~GrabPassengerSpecialPowerModuleData is matched out of line (SpecialPowerModuleDataDestructorThunk.cpp). The tag constructor emits the vftable and with it ??_G without a second destructor body.
void forceGrabPassengerSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag)
{
	GrabPassengerSpecialPowerModuleData value(tag);
}
