// Open-BFME5: unconditional incremental-link thunk at retail RVA 0x002C11D0.
// The retail thunk tail-jumps to the shared destructor body at 0x00172430.

void b_00172430();

void d_002c11d0()
{
	b_00172430();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?b_00172430@@YAXXZ=??1AIInternalMoveToState@@UAE@XZ")
