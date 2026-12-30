# Reduced inverse JPEG transforms in jidctred.obj

Rechecked BFME 1 v1.03 and Summer 2003 D3DX9 with VC 7.1 /O2 /MD /Oa.
The combined candidate is in attempts/0x00ad3360.cpp. It compiles all
three entry points together. Both smaller transforms match without
relocations. The scalar routines have no counterpart in the BFME 2
sources at e2e99959 and d4b755ce.

The 1x1 function at 00AD3BF0 has 69 bytes before 11 alignment bytes.
The 2x2 at 00AD3A20 has 464 bytes. Two do/while loops prevented
expansion of those passes. Unsigned odd products kept the low 32 bits
and restored the independent multiply order at +90h through +B9h.
Output storage must be disjoint from inputs and tables.

Linking the pair with jinit_inverse_dct pulls in the whole vendor
member to supply 4x4. LINK reports LNK2005 for the two smaller
definitions. Keep the three archive rows together until all three
can be replaced. Emulating 135 blocks per size gave identical outputs
on the test cases. This does not establish a byte match for 4x4.

The 4x4 at 00AD3360 spans 1715 bytes plus 13 alignment NOPs. The
scalar loop gave 816 bytes. Four explicit expansions in the second
pass restored the extent. The remaining 315 differences start at +7h
with EDX and ESI exchanged for coefficients and multipliers. The AC
tests and odd products are also scheduled differently. Changing just
the product order made no improvement. Staging the AC terms early and
using unsigned z1 products helped. Test other pointer lifetimes next.
