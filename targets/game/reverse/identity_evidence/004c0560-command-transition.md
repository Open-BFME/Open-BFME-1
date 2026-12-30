# ControlBarSystem mouse-enter and mouse-leave call at RVA 004C05D8

The BFME 1 v1.03 call operand at 004C0560 + 79 identifies the first
jump. Resolving signed little-endian rel32 from the end of each
instruction gives these four steps, all RVAs.

| Instruction | Bytes | Destination |
|---|---|---|
| 004C05D8 CALL | E8 10 20 B6 FF | 000225ED |
| 000225ED JMP | E9 0E A8 47 00 | 0049CE00 |
| 0049CE00 JMP | E9 ED DF B7 FF | 0001ADF2 |
| 0001ADF2 JMP | E9 29 B7 48 00 | 004A6520 |

The existing j_000225ed in game/gen_small/gthunks_037.cpp owns the
first jump. ControlBar::processCommandTransitionUI at 004A6520 is
still the matched final callee. Binding the call directly to that
member skips the intermediate targets. The name checker pairs the
compiler keyword __identifier with j_000225ed. No existing source
function is renamed. The caller still uses the same member pointer
type and thiscall receiver. Its object has the same 1459 bytes and
only the target of REL32 at +79 changes.
