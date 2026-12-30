# Fast integer IDCT at 00AD1050, second row of each pair

Rechecked the 2639-byte extent in BFME 1 v1.03 against the Summer 2003
jidctfst.obj. There is no relocation in the body. The final alignment
NOP is outside it. Keep the archive provider until the entire body
matches. The two BFME 2 trees at e2e99959 and d4b755ce have no source
for this scalar implementation.

The prior bank had 119 differences. With VC 7.1 /O2 /MD /Oa, stage
work[4] through tmp4 in both rows. In the second row form z13 before
loading work[1] into z12 and work[7] into tmp7. Form z10 after the
loads, then z11 and z12. The bank at attempts/0x00ad1050.cpp now has
80 differences. Its first 1307 bytes match. Output rows must still
be disjoint from the inputs and decoder tables.

The remaining differences are 40 bytes each in the instruction ranges
[+51Ah,+554h) and [+8EDh,+927h). VC 7.1 stores EBX to [esp+24h] before
EDI to [esp+28h]. The original order is reversed. Extending the signed
difference promoted a longer prefix but disturbed later register use.
A new trial should preserve both the column pass and the row tail.
The standalone probe confirmed the result outside the batched search.
