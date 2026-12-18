# 0x0024C530: address-derived owner replaces the `?dup_` placeholder (2026-12-18)

The row `?dup_0024c530@@YAXXZ` (820 B) was a naked `__emit` lift whose object
symbol, `??1HordeTransportContain@@UAE@XZ`, is contradicted by ilt_oracle. See
`pin-candidates-op1-batch4-oracle.md`, cited in the row's
identity-correction note. `?dup_` means the identity is unknown or disputed.

Target evidence for the replacement:
- Extent: the 820 B body ends at its RET followed by INT3. The clean C++
  reproduces all 820 B, with 26 relocations aligned.
- Callers: the die callback 0x0024CEE0 (BfmeConv933.cpp) reaches it through
  ILT 0x0000A862.
- The body walks a bone-transform table and applies a randomized force to
  contained objects at each bone position.

The landed name `?rva0024C530@Rva0024C530Owner@@QAEXXZ` keeps the address and
claims no class or method identity beyond those facts. It replaces a disputed
placeholder; it is not a guessed real name. Donor shape: bfme2-rebuild
`src/Code/GameEngine/Source/GameLogic/Object/Contain/HordeContain/HordeTransportContain.cpp`
(rva0047727E), whose bone position is built with a three-float Coord3D
constructor. That is a lead only; the identity is not carried over.
