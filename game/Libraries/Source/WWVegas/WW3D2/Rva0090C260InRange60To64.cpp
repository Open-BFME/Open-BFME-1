// cl: /O2 /MD
// 0x0090C260, 19 bytes: returns whether its argument lies in 60..64. Retail
// has no call to it and the argument arrives in EAX. MSVC 7.1 does exactly
// that with a file-local function whose calls it inlined: it still emits the
// body and gives it a private register convention. The owning file and the
// meaning of the range are not known, so the name states only the address and
// the test.
static bool Rva0090C260InRange60To64(int value)
{
	return value >= 60 && value <= 64;
}

// A use in the same file, inlined here; it makes the compiler keep the body.
bool forceRva0090C260InRange60To64(const int *values)
{
	return Rva0090C260InRange60To64(values[1]);
}
