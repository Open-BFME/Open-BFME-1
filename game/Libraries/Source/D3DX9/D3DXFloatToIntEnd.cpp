// cl: /O1 /MD
// F2IEnd, the inline helper that cblt.obj, ccodec.obj and dxtn.obj of the
// Summer 2003 D3DX each keep as a file-local copy: it reloads the x87 control
// word that F2IBegin saved. Archive sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. FLDCW has no C++ spelling in
// MSVC 7.1 (_controlfp is a CRT call), so the one instruction is inline asm.

void __stdcall Rva00A2D40DF2IEnd(unsigned int controlWord)
{
	__asm fldcw word ptr controlWord
}

void __stdcall Rva00A30A37F2IEnd(unsigned int controlWord)
{
	__asm fldcw word ptr controlWord
}

void __stdcall Rva00A66794F2IEnd(unsigned int controlWord)
{
	__asm fldcw word ptr controlWord
}
