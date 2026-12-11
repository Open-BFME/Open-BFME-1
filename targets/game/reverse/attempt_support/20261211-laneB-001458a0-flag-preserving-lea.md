# 0x001458A0 `ThingTemplate::parseModuleName`: 10 bytes of flag-preserving `lea`

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Re-probed: ours 782 / retail 772 (10 over), 43 relocs, 29 non-relocation bytes,
first at +0x208 (`lea ecx,[eax+8] / jne` against `je / add eax,8`).

That is the inline `AsciiString::str()` fold. When the destination register
differs from the source, MSVC emits the flag-preserving `lea ecx,[eax+8] / jne`
(3+2 bytes, retail at +0x208); when it reuses the source it must branch first and
emit `je / add eax,8 / jmp` (2+3+2) -- which retail also does at +0x1A9 for a
different member. Retail puts the three varargs destinations in ECX/ESI/EAX, our
bank in EAX/EDX/ECX, so at least one ternary per body lands the expensive way and
pays the two bytes: the 10-byte excess is that sum, not a merged parent+catch.
The lever that remains is the destination-register choice at those three sites.
