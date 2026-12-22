// ?rva003D59C0@@YGIHPBURva003D59C0Obj@@HH@Z
// partial score=0.5641 date=2026-12-22
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
struct Rva003D59C0Obj { char pad[0xc]; unsigned int bits; };
unsigned int __stdcall rva003D59C0(int a, const Rva003D59C0Obj *obj, int c, int d)
{
    unsigned int kind = obj->bits & 7;
    if (kind == 0 || kind == 1)
    {
        unsigned char flag = (unsigned char)(obj->bits >> 18);
        return flag & 1;
    }
    return 1;
}
