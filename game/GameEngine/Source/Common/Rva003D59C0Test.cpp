// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// ILT 0x00044B6B jumps here. Both exits pop four stack slots. Only the
// second argument is read. The owning type and unused arguments are unknown.
struct Rva003D59C0Obj
{
	char pad[0xC];
	unsigned int bits;
};

unsigned int __stdcall rva003D59C0(int, const Rva003D59C0Obj *obj, int, int)
{
	unsigned int kind = obj->bits & 7;
	if (kind == 0 || kind == 1)
	{
		// Widen before testing to retain the retail movzx eax,cl at +0x1E.
		unsigned __int64 flag = (unsigned char)(obj->bits >> 18);
		return (flag & 1) != 0;
	}
	return 1;
}
