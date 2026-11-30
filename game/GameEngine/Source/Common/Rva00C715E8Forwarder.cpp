// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00C715E8 (10 B) is a singleton forwarder with the same two instructions as
// the matched bfmeForward_00C70C00: it loads TheBfmeObject_00C70C00 (VA 0x0130A45C)
// into ECX and tail-jumps through ILT 0x0000EAFC.

class Gen_00C70C00Target
{
public:
	void bfmeForward(void);
// Nothing defines this name; its pin is the five-byte ILT ?j_0000eafc@@YAXXZ
// (game/gen_small/thunks_006.cpp, matched gen-thunk, target 0x00be8600), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeForward@Gen_00C70C00Target@@QAEXXZ=?j_0000eafc@@YAXXZ")

};

extern Gen_00C70C00Target TheBfmeObject_00C70C00;

void bfmeForward_00C715E8(void)
{
	TheBfmeObject_00C70C00.bfmeForward();
}
