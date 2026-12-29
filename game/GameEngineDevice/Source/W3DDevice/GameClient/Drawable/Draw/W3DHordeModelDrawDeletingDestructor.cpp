// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DHordeModelDraw scalar-deleting destructor at retail RVA
// 0x00752FC0 (30 bytes). The exact constructor at 0x00751CF0 installs vtable
// 0x01122470, whose slot zero routes through ILT 0x000370B0 to this wrapper.
// The named draw-module factory at 0x006BFBE0 corroborates identity; the
// wrapper calls the complete destructor through ILT 0x000305F3.

class W3DHordeModelDraw
{
protected:
	// Protected: retail mangles this class's scalar deleting destructor
	// ??_GW3DHordeModelDraw@@MAEPAXI@Z and its complete destructor
	// ??1W3DHordeModelDraw@@MAE@XZ (ILT slots 14626 and 0x000305F3 both
	// CONTRADICT the @@UAE spellings). The forcing function below has to reach
	// the destructor to emit it, and a subclass would add COMDATs this TU does
	// not own, so it is a friend.
	virtual ~W3DHordeModelDraw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000305f3@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1W3DHordeModelDraw@@MAE@XZ=?bfmeGoQB@BfmeThingQB@@QAEXXZ")
	friend void forceW3DHordeModelDrawDeletingDestructor();
};

void forceW3DHordeModelDrawDeletingDestructor()
{
	W3DHordeModelDraw value;
}
