// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD

class Rva00249C50HordeContain
{
public:
	void resetContainState();
	void resetPair(void *first, void *second);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d0d4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?resetPair@Rva00249C50HordeContain@@QAEXPAX0@Z=?j_0001d0d4@@YAXXZ")
	void finishReset();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00004b51@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?finishReset@Rva00249C50HordeContain@@QAEXXZ=?j_00004b51@@YAXXZ")

private:
	unsigned char unused_000[0xEC];
	unsigned char m_first[0x0C];
	unsigned char m_second[0x0C];
};

// ?resetContainState@Rva00249C50HordeContain@@QAEXXZ
void Rva00249C50HordeContain::resetContainState()
{
	resetPair(m_first, m_second);
	finishReset();
}
