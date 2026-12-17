// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BEC00 installs vtable 0x010C7968.
// Its first slot reaches the scalar deleting destructor at 0x002C1B10;
// that wrapper calls the class destructor through ILT 0x0003EFC2.

class AIGiantBirdFollowThruState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdFollowThruState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdFollowThruState(int) {}
	virtual ~AIGiantBirdFollowThruState();
};

// symbols.csv pins this name at ILT 0x0003EFC2, the matched thunk
// ?j_0003efc2@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdFollowThruState@@UAE@XZ=?j_0003efc2@@YAXXZ")

void Force_AIGiantBirdFollowThruState_Deleting_Destructor(
	AIGiantBirdFollowThruState *state)
{
	delete state;
	AIGiantBirdFollowThruState value(0);
}
