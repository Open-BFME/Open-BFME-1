// Unclaimed tiny bodies with one shape:
//
//     ret
//
// A one-byte body that returns at once and pops nothing.  Spelled as a free
// function; a __thiscall member with no arguments compiles to the same byte.
//
// Every body here sat in a .text gap no ledger row covered.  Both ends are
// proven by the retail layout: the start is 16-byte aligned directly after an
// int3 pad run, and the terminal instruction is followed by int3 padding or by
// the next matched row.  Retail was linked without identical-COMDAT folding,
// so each address is its own function even where the bytes repeat.  Most are
// unreferenced (no call, ILT stub or table slot reaches them); the notes column
// of each ledger row lists the references that do exist.  Members before an
// accessed field are spelled as a lead array because only their total size is
// witnessed.
//
// IDENTITY IS NOT RECOVERED.  Every name is derived from an address.

void Rva005A7600Noop() {}
void Rva007F0330Noop() {}
void Rva007F0340Noop() {}
void Rva00800850Noop() {}
void Rva00800860Noop() {}
void Rva00808E30Noop() {}
void Rva00808E40Noop() {}
void Rva0081C4B0Noop() {}
void Rva0081C4C0Noop() {}
void Rva0081D450Noop() {}
void Rva0081D460Noop() {}
void Rva0081D510Noop() {}
void Rva0081D5F0Noop() {}
void Rva0085C620Noop() {}
void Rva0085C670Noop() {}
void Rva0085CE20Noop() {}
void Rva0085CE80Noop() {}
void Rva0085D380Noop() {}
void Rva0085DF00Noop() {}
void Rva0087ADE0Noop() {}
void Rva00880C20Noop() {}
void Rva00883CB0Noop() {}
void Rva0088FF50Noop() {}
void Rva00891310Noop() {}
void Rva008915A0Noop() {}
void Rva00891760Noop() {}
void Rva00891770Noop() {}
void Rva008918B0Noop() {}
void Rva008918C0Noop() {}
void Rva00891C80Noop() {}
void Rva00892380Noop() {}
void Rva0089A0D0Noop() {}
void Rva0089A0E0Noop() {}
void Rva0089A1B0Noop() {}
void Rva0089A1C0Noop() {}
void Rva0089A360Noop() {}
void Rva0089A370Noop() {}
void Rva0089A490Noop() {}
void Rva0089A4A0Noop() {}
void Rva0089A5E0Noop() {}
void Rva0089A5F0Noop() {}
void Rva0089A780Noop() {}
void Rva0089A790Noop() {}
void Rva0089A920Noop() {}
void Rva0089A930Noop() {}
void Rva0089AAC0Noop() {}
void Rva0089AAD0Noop() {}
void Rva008FD480Noop() {}
void Rva008FD490Noop() {}
void Rva008FE870Noop() {}
void Rva008FE880Noop() {}
void Rva008FE8A0Noop() {}
void Rva008FE8B0Noop() {}
void Rva008FE950Noop() {}
void Rva008FE9D0Noop() {}
void Rva008FEE10Noop() {}
void Rva0090BB60Noop() {}
void Rva0090BB70Noop() {}
void Rva0090BBA0Noop() {}
void Rva0090BBB0Noop() {}
void Rva0090C3A0Noop() {}
void Rva0090C5F0Noop() {}
void Rva0090C600Noop() {}
void Rva0090C690Noop() {}
void Rva0090C6B0Noop() {}
void Rva0090C7B0Noop() {}
void Rva0090E3A0Noop() {}
void Rva0090E890Noop() {}
void Rva0090E8C0Noop() {}
void Rva00923BB0Noop() {}
void Rva00923BF0Noop() {}
void Rva00923C00Noop() {}
void Rva00923C80Noop() {}
void Rva00924260Noop() {}
void Rva009263C0Noop() {}
void Rva00926440Noop() {}
void Rva0093C970Noop() {}
void Rva0093CA00Noop() {}
void Rva0093CE40Noop() {}
void Rva0093D450Noop() {}
void Rva0094BCA0Noop() {}
void Rva0094BCD0Noop() {}
void Rva0094C0B0Noop() {}
void Rva0094C0C0Noop() {}
void Rva009558A0Noop() {}
void Rva009558B0Noop() {}
void Rva00970670Noop() {}
void Rva00970680Noop() {}
void Rva009706A0Noop() {}
void Rva009706E0Noop() {}
void Rva00970BD0Noop() {}
void Rva00970BF0Noop() {}
void Rva009710E0Noop() {}
void Rva009710F0Noop() {}
void Rva00971100Noop() {}
void Rva00971110Noop() {}
void Rva00971140Noop() {}
void Rva009714E0Noop() {}
void Rva009714F0Noop() {}
void Rva00971500Noop() {}
void Rva00971510Noop() {}
void Rva00971520Noop() {}
void Rva00971B30Noop() {}
void Rva00971B40Noop() {}
void Rva00971B60Noop() {}
void Rva00971B90Noop() {}
void Rva00972180Noop() {}
void Rva00972190Noop() {}
void Rva009721B0Noop() {}
void Rva009721E0Noop() {}
void Rva009728B0Noop() {}
void Rva009728C0Noop() {}
void Rva009728D0Noop() {}
void Rva009728E0Noop() {}
void Rva009728F0Noop() {}
void Rva00972900Noop() {}
void Rva009A1730Noop() {}
void Rva009A1780Noop() {}
void Rva009A18D0Noop() {}
void Rva009A1A20Noop() {}
void Rva009A1CF0Noop() {}
void Rva009A1D60Noop() {}
void Rva009A2D10Noop() {}
void Rva009A2DB0Noop() {}
void Rva009A2EB0Noop() {}
void Rva009A2FB0Noop() {}
void Rva009A33C0Noop() {}
void Rva009A33D0Noop() {}
void Rva009A5A90Noop() {}
void Rva009A5B70Noop() {}
void Rva009AC540Noop() {}
void Rva009C8580Noop() {}
void Rva009C8590Noop() {}
void Rva009C85A0Noop() {}
void Rva009D6F30Noop() {}
void Rva009D6F40Noop() {}
void Rva009D6F70Noop() {}
void Rva009D6FA0Noop() {}
void Rva009D71D0Noop() {}
void Rva009D7290Noop() {}
void Rva009D72A0Noop() {}
void Rva009EBA10Noop() {}
void Rva009EBA20Noop() {}
void Rva009ECA90Noop() {}
void Rva009ECAF0Noop() {}
void Rva009ECB10Noop() {}
void Rva009ECB40Noop() {}
void Rva009ECBF0Noop() {}
void Rva009ECC40Noop() {}
void Rva009ECC80Noop() {}
void Rva009ED1C0Noop() {}
void Rva009ED2E0Noop() {}
void Rva009ED300Noop() {}
void Rva009ED370Noop() {}
void Rva009ED380Noop() {}
void Rva009ED780Noop() {}
void Rva009EDB80Noop() {}
void Rva009F27E0Noop() {}
void Rva009F4440Noop() {}
void Rva009F4490Noop() {}
void Rva009F44C0Noop() {}
void Rva009F44D0Noop() {}
void Rva009F4570Noop() {}
void Rva009F4690Noop() {}
void Rva009F46A0Noop() {}
void Rva009F5360Noop() {}
void Rva009F55F0Noop() {}
void Rva00AFE920Noop() {}
void Rva00AFE930Noop() {}
void Rva00AFFB10Noop() {}
