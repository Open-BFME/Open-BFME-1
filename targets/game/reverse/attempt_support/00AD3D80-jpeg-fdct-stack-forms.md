# Floating-point JPEG stack operands at 00AD3D80

BFME 1 v1.03, D3DX9 Summer 2003 jfdctflt.obj, VC 7.1 /O2 /MD.
Read 00AD3D80-jpeg-fdct-float.md for the existing bank and extent.
The four float values account for all ten original DIR32 references.
The 542-byte candidate first differs at +57h. The 550-byte original
has five long zero-displacement x87 [esp] operands in each pass.
The bank uses the shorter form and an extra two-byte alignment MOV.
Ignoring alignment and jump displacements, the instruction and
operand streams agree.

The 734 trials of aggregates, arrays, pass locals, volatile storage,
lifetime sharing and compiler flags gave 239 distinct outputs. None
generated the required long form. A 544-byte trial with fewer positional
differences diverged after the first six bytes and changed the instruction
sequence. Retain the previous bank.

The vendor S_COMPILE2 record identifies 13.0.9176 and 13.0.9178 versus
13.10.3077 for both local passes. A linear scan of 29 other same-version
members found 380 comparable FST, FSTP, FADD or FSUB dword [esp] operands,
all short. Compiler version alone does not explain this member.
