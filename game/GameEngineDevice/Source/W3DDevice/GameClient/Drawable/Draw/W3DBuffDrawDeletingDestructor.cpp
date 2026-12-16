// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DBuffDraw scalar-deleting destructor at retail RVA 0x007504C0
// (30 bytes). The exact constructor at 0x00750240 installs vtable 0x01121CD8,
// whose slot zero routes through ILT 0x0002CC14 to this wrapper. The named
// module factory and methods corroborate identity; dtor ILT 0x0001FCB7.

class W3DBuffDraw
{
protected:
	virtual ~W3DBuffDraw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001fcb7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1W3DBuffDraw@@MAE@XZ=?j_0001fcb7@@YAXXZ")
private:
	// Retail's destructor is protected: ILT 0x0001FCB7 CONFIRMS the @@MAE
	// spelling and contradicts @@UAE. Only a friend can instantiate the class to
	// make MSVC emit the scalar-deleting destructor; a friend changes no code.
	friend void forceW3DBuffDrawDeletingDestructor();
};

void forceW3DBuffDrawDeletingDestructor()
{
	W3DBuffDraw value;
}
