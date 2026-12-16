// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: LevelGrantSpecialPower scalar deleting destructor.
class __declspec(novtable) SpecialAbilityUpdate
{
public:
	virtual ~SpecialAbilityUpdate();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000450ac@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1LevelGrantSpecialPower@@MAE@XZ=?j_000450ac@@YAXXZ")
};

class LevelGrantSpecialPower : public SpecialAbilityUpdate
{
	friend void forceLevelGrantSpecialPowerDeletingDestructorCopy(const LevelGrantSpecialPower &that);
protected:
	__declspec(noinline) virtual ~LevelGrantSpecialPower();
};

// ~LevelGrantSpecialPower is matched out of line (SpecialAbilityUpdateDestructor.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceLevelGrantSpecialPowerDeletingDestructorCopy(const LevelGrantSpecialPower &that)
{
	LevelGrantSpecialPower value(that);
}
