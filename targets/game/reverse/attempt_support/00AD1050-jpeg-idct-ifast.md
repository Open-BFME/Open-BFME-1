# Fast inverse JPEG transform at 00AD1050

The Summer 2003 D3DX9 jidctfst.obj member contains only this stdcall
function, with a 2640-byte code section including the trailing NOP.
Its 2639-byte body agrees with BFME 1 v1.03. Neither BFME 2 tree
(e2e99959 and d4b755ce) provides this scalar transform. The existing
archive provider remains in the ledger.

VC 7.1 /O2 /MD /Oa, using two pairs of rows per iteration, gives
the correct extent without relocations. As in the slow decoder,
output storage must not overlap the coefficient, multiplier or range
tables. The 16-bit intermediates and the 32-bit workspace have
different widths. In particular the AC-zero tests read full words
of the workspace, not the narrowed butterfly inputs.

The bank in targets/game/reverse/attempts/0x00ad1050.cpp has 119
differing bytes. Staging work[4] through tmp4 on the second row
fixed the LEA operand order at +4D8h. Staging work[5] and work[3]
before z10 and z13 reduced the difference by one more byte.
The first 1307 bytes match. At +51Ah retail spills EDI to [esp+28h],
then EBX to [esp+24h] at +524h. The candidate saves EBX first.
This changes register use around the odd part of the second and
fourth rows. Swapping the even sums, odd differences, short casts
and staging points did not resolve the remaining difference.
Look for a different way to end the live range of tmp1 before the
work[3] load. Recheck both row pairs and the unchanged column pass.
