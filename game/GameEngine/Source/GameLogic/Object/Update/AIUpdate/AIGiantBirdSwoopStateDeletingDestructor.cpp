// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BE230 installs vtable 0x010C7868.
// Its first slot reaches the scalar deleting destructor at 0x002C1A90;
// that wrapper calls the class destructor through ILT 0x00031ACF.

class AIGiantBirdSwoopState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdSwoopState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdSwoopState(int) {}
	virtual ~AIGiantBirdSwoopState();
};

// symbols.csv pins this name at ILT 0x00031ACF, the matched thunk
// ?j_00031acf@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdSwoopState@@UAE@XZ=?j_00031acf@@YAXXZ")

void Force_AIGiantBirdSwoopState_Deleting_Destructor(
	AIGiantBirdSwoopState *state)
{
	delete state;
	AIGiantBirdSwoopState value(0);
}
