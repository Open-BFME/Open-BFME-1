// cl: /O2 /MD
// Retail 0x00C6B240 (22 B) is the dynamic initializer of the unit-timing state object
// (VA 0x012F08A0). It passes the address in ECX to the fastcall state initializer
// @Rva00385FB0Initialize@4 (matched in Rva00385FB0State.cpp, reached through ILT 0x00012AD5),
// then registers the cleanup bfmeForward_00C6FE70 with atexit.

// One object, not a bool: the initializer clears +0x00..+0x94, the callback
// strings sit at +0x04 and +0x08, and unitTimings (0x0038C1E0) reads it as its
// this pointer. Zero-filled in retail .data; no constructor here, because the
// initializer below is the retail one. EA's class name is not recovered.
struct Rva0038C1E0
{
	bool m_enabled;			// +0x00, read alone by the dispatch and terrain units
	int m_state04[37];		// +0x04..+0x97
};
Rva0038C1E0 g012F08A0;
extern "C" void __fastcall Rva00385FB0Initialize(void *state);
void bfmeForward_00C6FE70(void);

void rva00C6B240Initialize(void)
{
	Rva00385FB0Initialize(&g012F08A0);
	atexit((void (*)(void))bfmeForward_00C6FE70);
}
