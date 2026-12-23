// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// RVA 0x003D59C0, stdcall with four arguments: tests bit 18 of the word at
// +0x0C when its low three bits are 0 or 1, and answers 1 for any other kind.
struct Rva003D59C0Obj { char pad[0xc]; unsigned int bits; };
unsigned int __stdcall rva003D59C0(int a, const Rva003D59C0Obj *obj, int c, int d)
{
	unsigned int kind = obj->bits & 7;
	if (kind == 0 || kind == 1)
	{
		// Binding the byte to a reference keeps retail's movzx eax,cl; a plain
		// byte or int local folds it into the shift.
		const int &flags = (unsigned char)(obj->bits >> 18);
		return flags & 1;
	}
	return 1;
}
