// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BE400 installs vtable 0x010C78D8.
// Its first slot reaches the scalar deleting destructor at 0x002C1AD0;
// that wrapper calls the class destructor through ILT 0x00002EA0.

class AIGiantBirdAttackState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0AIGiantBirdAttackState@@QAE@H@Z absent-from-retail
	explicit AIGiantBirdAttackState(int) {}
	virtual ~AIGiantBirdAttackState();
};

// symbols.csv pins this name at ILT 0x00002EA0, the matched thunk
// ?j_00002ea0@@YAXXZ; an empty stand-in defined here was a non-retail
// strong copy, so bind the name to the thunk instead.
#pragma comment(linker, "/alternatename:??1AIGiantBirdAttackState@@UAE@XZ=?j_00002ea0@@YAXXZ")

void Force_AIGiantBirdAttackState_Deleting_Destructor(
	AIGiantBirdAttackState *state)
{
	delete state;
	AIGiantBirdAttackState value(0);
}
