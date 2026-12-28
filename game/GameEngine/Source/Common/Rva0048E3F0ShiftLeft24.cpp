// cl: /O2 /MD
// 0x0048E3F0, 4 bytes: shifts its argument into the top byte. Retail has no
// call to it and the argument arrives in EAX, the private convention MSVC 7.1
// gives a file-local function whose calls it inlined (see
// Rva0090C260InRange60To64.cpp). The owning file is not known.
static unsigned int Rva0048E3F0ShiftLeft24(unsigned int value)
{
	return value << 24;
}

// A use in the same file, inlined here; it makes the compiler keep the body.
unsigned int forceRva0048E3F0ShiftLeft24(const unsigned int *values)
{
	return Rva0048E3F0ShiftLeft24(values[1]) | 1;
}
