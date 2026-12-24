# The 34 SecuROM marker functions: VC7.1 code, encoded again afterwards

Source: `game/GameEngine/Source/Common/BigObfFallbacks.cpp`. Build step: `tools/marker_reencode.py`.

## Measured

- `55 89 E5` followed by the marker `mov eax, 0CFCECDCCh` within 64 bytes occurs at exactly 34 places in
  retail's .text (`python3 tools/marker_reencode.py --audit`).
- In those 34 functions 226 of 226 two-register instructions use the store form (`89 E5`, `31 C0`).
  In a random sample of 14,775 other matched C++ functions 118,619 use the load form VC7.1 emits
  and 327 the store form (0.3%, not checked one by one; the sample includes jump tables decoded as code).
- Plain C++ compiled by VC7.1 gives the same instructions in the same order for all 34. After two rules,
  the same for every function, all 34 match byte for byte: two-register instructions to the store form, and
  `leave` to `mov esp, ebp; pop ebp`.
- GNU `as` gives retail's encodings when fed retail's instructions, for all 34 (calls, jumps and `stosb` were
  copied as bytes in that test).
- Eight GCC versions (2.95 to 13, 1,240 runs) come nowhere near 0x00385AE0 or 0x00061720.

## Inferred, not proven

A copy protection tool took these bodies apart after compiling and wrote them back with another assembler. The
tool has not been identified. `003859b0-obf-masm-dump.md`
reached the same conclusion for one of them; its assembly dump is replaced by the C++ body.

## Not a rename: `FallbackFrame`

`FallbackFrame` was a helper type in the banked attempt `attempts/0x0054bf00.cpp`, a hand model of the stack
frame in a body written as inline assembly. The C++ body has no such type. The checker pairs it with
`Rva00061710Functor`, the empty functor at 0x00061710, which is unrelated.
