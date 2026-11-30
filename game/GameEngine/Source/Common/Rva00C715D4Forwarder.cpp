// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00C715D4 (10 B) is a singleton forwarder: it loads the address of the global
// TheBfmeObject_00C70C00 (VA 0x0130A45C) into ECX and tail-jumps to the member
// bfmeForward (ILT 0x0000EAFC). It is the same body as bfmeForward_00C70C00.

class Gen_00C70C00Target
{
public:
	void bfmeForward(void);
// Nothing defines this name; its pin is the five-byte ILT ?j_0000eafc@@YAXXZ
// (game/gen_small/thunks_006.cpp, matched gen-thunk, target 0x00be8600), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeForward@Gen_00C70C00Target@@QAEXXZ=?j_0000eafc@@YAXXZ")

};

extern Gen_00C70C00Target TheBfmeObject_00C70C00;

void bfmeForward_00C715D4(void)
{
	TheBfmeObject_00C70C00.bfmeForward();
}
