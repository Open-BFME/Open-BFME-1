// cl: /DNDEBUG /MD /EHsc
//
// The constructor at retail 0x002BF6D0 installs vtable 0x010C7A60.
// Its first slot reaches the scalar deleting destructor at 0x002C1B90;
// that wrapper calls the complete destructor through ILT 0x00030FD0.


class GiantBirdAttackMoveToState
{
public:
	// A unit-only ctor: constructing through it emits the vftable and ??_G.
	// ??0GiantBirdAttackMoveToState@@QAE@H@Z absent-from-retail
	explicit GiantBirdAttackMoveToState(int) {}
	virtual ~GiantBirdAttackMoveToState();
public:
	virtual void rva000A19E0StateBaseSlot01();
	virtual void rva000A19E0StateBaseSlot02();
	virtual void rva000A19E0StateBaseSlot03();
	virtual void rva000A19E0StateBaseSlot04();
	virtual void rva000A19E0StateBaseSlot05();
	virtual void rva000A19E0StateBaseSlot06();
	virtual void rva000A19E0StateBaseSlot07();
	virtual void rva000A19E0StateBaseSlot08();
	virtual void rva000A19E0StateBaseSlot09();
	virtual void rva000A19E0StateBaseSlot10();
	virtual void rva000A19E0StateBaseSlot11();
	virtual void rva000A19E0StateBaseSlot12();
	virtual void rva000A19E0StateBaseSlot13();
	virtual void rva000A19E0StateBaseSlot14();
	virtual void rva000A19E0StateBaseSlot15();
	virtual void rva000A19E0StateBaseSlot16();
};

// The complete destructor is retail's 0x002BF7D0, matched as ??1Rva002BF7D0@@UAE@XZ
// (R4OwnedPointerDestructors.cpp) and reached through ILT 0x00030FD0, where
// symbols.csv pins this name. An empty stand-in defined here was a non-retail
// strong copy; bind the name to the ILT thunk instead.
#pragma comment(linker, "/alternatename:??1GiantBirdAttackMoveToState@@UAE@XZ=?j_00030fd0@@YAXXZ")

void Force_GiantBirdAttackMoveToState_Deleting_Destructor(
	GiantBirdAttackMoveToState *state)
{
	delete state;
	GiantBirdAttackMoveToState value(0);
}
