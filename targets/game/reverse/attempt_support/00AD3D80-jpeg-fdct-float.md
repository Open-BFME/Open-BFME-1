# Floating-point forward JPEG transform at 00AD3D80

The BFME 1 v1.03 ledger names the 550-byte Summer 2003 D3DX9
jfdctflt.obj routine. It ends in RET 4. The BFME 2 references at
e2e99959 and d4b755ce do not supply the scalar implementation.
The archive provider remains in use.

The bank in targets/game/reverse/attempts/0x00ad3d80.cpp builds
with VC 7.1 /O2 /MD to 542 bytes with ten relocations. The two
passes share function-scope locals and use unsigned countdown
loops. Pass-local expressions and a signed 7-through-0 countdown
led to fully expanded loops. /Os /Oy yielded 523 bytes with a
different frame. /G6 kept the 542-byte layout and /G7 gave 544.

The first difference at +57h is inside the x87 FST at +56h.
Retail encodes [esp] with an explicit disp8 of zero. VC 7.1
uses the shorter encoding for the same operand. FSUB at +61h,
FSTP at +BBh, FADD at +EFh and FSUB at +FEh repeat the difference.
The first loop branch displacement and alignment before the
column pass consequently differ as well. Check for an established
VC 7.1 stack-slot layout producing the longer form before trying
more changes to the transform arithmetic.
