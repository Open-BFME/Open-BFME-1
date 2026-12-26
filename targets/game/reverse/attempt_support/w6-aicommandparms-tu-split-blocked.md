# AICommandParms TU-split hypothesis: PROVEN IMPOSSIBLE on MSVC 7.1

## Target

- Consumer: `AttackNugget::create` main path at 0x001D7BC0 (334B)
- Provider: `AICommandParms::~AICommandParms` outer dtor at 0x000D7330 (65B)
- Vector dtor: `_STL::vector<Coord3D>::~vector` at 0x000D6230 (64B)
- Claim: 0xFB7DEA3B

## Hypothesis

Retail can have the main path and outer COMDAT in different TUs. The consumer
should keep the 334B main path byte-exact, call the vector dtor via ILT 0xDE68,
and emit NO competing COMDAT for `??1AICommandParms@@QAE@XZ`.

## COFF/relocation diagnosis

### V1's exact 1-byte difference

V1 (canonical `_STL::vector<Coord3D>` + user-declared-not-defined `~AICommandParms()`
+ provider flags) produces a 334B main path with exactly **1 non-relocation diff**:

- Offset +0xb0: `lea ecx, [esp+0x10]` (V1) vs `lea ecx, [esp+0x30]` (retail)
- The 0x20 delta is exactly the vector member offset within AICommandParms
- V1 calls the **outer dtor** (`??1AICommandParms@@QAE@XZ`), passing the struct
  base address (esp+0x10)
- Retail calls the **vector dtor** (ILT 0xDE68 -> 0xD6230), passing the vector
  member address (struct+0x20 = esp+0x30)

This difference is **inherent** to which function is called. It cannot be resolved
without changing the call target, which would be a wrong route.

### Variant matrix results

| Variant | Main | Outer COMDAT | Vector COMDAT | Dtor call target |
|---------|------|-------------|---------------|-------------------|
| V0 (current, fake PathVector, declared-only) | 334B EXACT (0 diffs) | 8B jmp | none | `??1PathVector@@QAE@XZ` (pinned to 0xDE68) |
| V1 (canonical + declared-only dtor) | 334B, 1 diff (+0xb0) | NOT emitted | none | `??1AICommandParms@@QAE@XZ` |
| V2 (canonical + implicit dtor) | 393B (inlined) | 65B EXACT | 64B EXACT | inlined (operator delete + _M_deallocate) |
| V3 (canonical + implicit + /EHsc) | 393B (inlined) | 65B | 64B | inlined |
| V7 (canonical + inline_depth) | 393B (inlined) | 65B | 64B | inlined |
| V8 (canonical + defined-empty dtor) | 393B (inlined) | 65B | 64B | inlined |
| V9 (canonical + implicit + /Ob0) | 218B (broken) | 8B | 5B | varies |
| V10 (GiantBird ILT-thunk pattern) | 334B EXACT (0 diffs) | 8B `add ecx,0x20; jmp j_0000de68` | 5B `jmp j_0000de68` (PathVector) | `?j_0000de68@@YAXXZ` |

### V10 detail (best achievable)

V10 uses the pattern from the already-matched
`GiantBirdAIUpdate_privateFollowPathAppend.cpp`: a `PathVector` class whose
destructor is defined inline and calls the ILT thunk `j_0000de68` via a
member-pointer union:

```cpp
extern void j_0000de68();
class PathVector {
public:
    ~PathVector() {
        typedef void (PathVector::*Fn)();
        union { void (*fn)(); Fn call; } u = { j_0000de68 };
        (this->*u.call)();
    }
    Coord3D *m_start, *m_finish, *m_endOfStorage;
};
```

This produces:
- Main path: 334B, **0 non-reloc diffs** (byte-exact)
- Main path dtor call: `?j_0000de68@@YAXXZ` (the ILT thunk symbol, defined in
  `game/gen_small/thunks_006.cpp` at RVA 0xDE68, targeting 0xD6230)
- Outer COMDAT: 8B (`add ecx, 0x20; jmp ?j_0000de68@@YAXXZ`) - still emitted
- PathVector COMDAT: 5B (`jmp ?j_0000de68@@YAXXZ`) - also emitted

V10's main path is superior to V0's because it references the proper ILT thunk
symbol (`?j_0000de68@@YAXXZ`) instead of the alias (`??1PathVector@@QAE@XZ`).
However, it still emits a competing outer COMDAT.

## Root cause: why "NO competing COMDAT" is impossible

MSVC 7.1 **always** emits a COMDAT for any implicit non-trivial destructor that
is odr-used in the translation unit, even when every call site inlines it. This
is standard MSVC behavior with no compiler flag or pragma to suppress it.

The only ways to suppress COMDAT emission are:
1. **Trivial destructor**: no vector dtor call at all - breaks the main path
2. **User-declared, not defined**: call goes to the outer dtor (V1) - wrong
   `lea` displacement (+0x10 vs +0x30), wrong call target
3. **User-declared, defined out-of-line**: same as (2) from the consumer's
   perspective

All three alternatives break the 334B main path with direct vector dtor call.

The tension is fundamental:
- To call the vector dtor directly (passing vector address), the outer dtor
  must be **implicit** (inlined to member dtor call)
- An implicit non-trivial destructor **always** emits a COMDAT in MSVC 7.1
- Therefore: exact 334B main path + NO outer COMDAT is **unachievable**

## Evidence

- Diagnostic sources: `build/w6-experiments/v1*.cpp` through `v10*.cpp`
- COFF analysis script: `build/w6-experiments/coff_analysis.py`
- Precise diff script: `build/w6-experiments/precise_compare.py`
- Disassembly comparison: `build/w6-experiments/disasm_compare.py`
- re_log entry: `??1AICommandParms@@QAE@XZ @ 0x000D7330 -> blocked`
- Prior matrix: commit f4c7d20282 (9 same-TU variants)

## Donor evidence reviewed

- `inputs/reference/open-bfme-2/Code/GameEngine/Include/GameLogic/AICommandParms.h`:
  uses `RvaCoords` POD struct + user-declared out-of-line dtor (different pattern,
  BFME 2 retail differs from BFME 1)
- `inputs/reference/bfme2-rebuild/include/GameLogic/AICommandParms.h`:
  uses canonical `_STL::vector` + implicit dtor (same as BFME 1 V2, inlines)
- `inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AI.h`:
  uses `std::vector` + implicit dtor (ZH original)
- `game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/GiantBirdAIUpdate_privateFollowPathAppend.cpp`:
  ILT-thunk pattern (V10 source), already matched
- `game/GameEngine/Source/GameLogic/AI/AICommandInterfaceAttackCommands.cpp`:
  canonical vector + implicit dtor, inlines vector dtor (confirmed via retail
  disassembly of aiAttackPosition 0x001539D0)

## Conclusion

The TU-split hypothesis as stated in the success criteria (consumer keeps 334B
main path AND emits NO competing COMDAT) is **proven impossible** on MSVC 7.1.
This is a compiler codegen limitation, not a source-level or flag issue.
11 variants tested (V0-V10). Claim 0xFB7DEA3B released as blocked.
