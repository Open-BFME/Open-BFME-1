// Ported from Open BFME 2 Code/Libraries/Source/Theora/IDct1.c.
// ?Rva009C6360@@YAXPBF0PAI@Z
void __cdecl Rva009C6360(const short *first, const short *second, unsigned int *output)
{
    int loop;
    short value;

    value = (short)((int)(first[0] * second[0] + 15) >> 5);
    for (loop = 0; loop < 64; loop++)
        ((short *)output)[loop] = value;
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?Rva009C6360@@YAXPBF0PAI@Z" )();
// ?Rva009C6360@@YAXXZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?Rva009C6360@@YAXXZ" )()
{
	__identifier( "?Rva009C6360@@YAXPBF0PAI@Z" )();
}
