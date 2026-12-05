# 0x00778590 fresh pass (2026-12-05) — sandbox handoff

Baseline: archived split-TU port (port.cpp) = 3971 B, 2948 diffs, shape 0.944, 80 blocks.

Findings so far:
1. Retail FuncInfo 0x0123F9F0 (22 states): state 1 unwind funclet (0xC5002B) destroys only
   the flags&1 temp; there is no state for the second getModelName temp -> the
   StringBase<char>::compare call is nothrow in retail. Defining
   StringBase<char>::compare(const StringBase&) as a visible inline noinline body in the TU
   (copy of StringBase.cpp's) reproduces that (e1) but flips zero reg ebp->ebx (3158 diffs).
2. With visible compare + str() spelled `if (m_data) return peek(); return &TheNullChr;`
   (shape_levers 2026-11-30 lever), zero returns to ebp: e3/e4 = 3954 B, 2943 diffs,
   shape 0.851, 67 blocks.
3. Draw is spilled once at +0x1BA and never re-read (retail reloads [esp+0x14] at +0x8C3):
   the port's `draw = m_drawable;` after rva00769720 is wrong; removing it is authentic
   but flips zero to ebx under the current context (e9: worse). Kept re-read for now.
4. Template read: retail is ZH inline recursive Overridable::getFinalOverride (call with
   ecx = m_nextOverride) behind `if (!m_template) return 0;` (Drawable inline accessor).
   Ported (tmpl.py) -> e26. Kind test: retail `test ah,1; jne; test ah,4` unmerged; every
   spelling tried merges (test dh,5) or emits shr/test (bitset, !=0, ?:, testMask).
5. push_back temps: implicit const char* -> string conversion in the special-model and
   time-of-day branches (explicit _STL::string(...) kept in the FXBN bone loop) reproduces
   retail's frame packing (temp at 0x3c, 3rd vector at 0x48): v_d, normalized ratio 0.917.
6. Removing the bogus `draw = m_drawable;` re-read on top of 5 keeps zero in ebp (v_e:
   1606 diffs / shape 0.960). With the ORIGINAL string_base.h (no header edit) the same
   source gives v_f (1952 / 0.871 / 38 blocks) -> header lever no longer required.
7. Shadow::isEither given its visible body (`__declspec(noinline) bool isEither() const
   { return m_state == 0x400 || m_state == 0x800; }`, m_state at Shadow+0x34, from the
   matched 0x0075AF00 body) -> retail caches m_shadow in ebp across the call (IPA no-write;
   shape_levers row on visible noinline callees). v_fi: 3971 B, 1949 diffs, shape 0.972.
8. DrawModule inline accessor `getDrawable()` for the setName receiver fixes the +0x47
   scheduling (v_h = best.cpp: 3971 B, 1940 diffs, shape 0.973, 42 blocks). Using
   getDrawable() everywhere is worse (v_j 2484).

BEST: build/wf/0x00778590/best.cpp (= v_h.cpp), symbol
?rva00778590@W3DModelDraw@@QAE_NPBURva00778590State@@_NPAURva00778590Template@@@Z,
cl line unchanged from the archived port (original headers).
Normalized-instruction ratio (ndiff.py) 0.834 (port) -> 0.940 (best).

Remaining residue (best):
- kind test: retail `mov eax,[eax+0xc8]; test ah,1; jne; test ah,4; je`; every spelling
  tried merges to `test dh,5` or uses shr (bitset / !=0 / ?: / testMask / isKindOf(bit)).
- special-model empty check: retail `cmp edx,[eax+0x88]` and computes &m_specialModel
  later (+0x301); ours hoists `add eax,0x84` before the compare.
- strcpy(info.m_name, X.str()) sites (+0xA28, +0xBF8): retail str() is `lea edx,[eax+8];
  jne` then a `mov [ebp],al; inc ebp` copy loop; ours `je; add; jmp` and indexed loop.
- `m_shadow->m_4 = m_2E && !m_2F` computed in cl (retail) vs eax (ours); ShadowInfo byte
  store at [esp+0x110] missing/moved; draw spill store scheduled later than retail +0x1BA;
  eax/edx/ecx renames around virtual calls (slot1A8 arg `mov al; movzx` in retail).
- time-of-day loop entry `jmp; lea ecx,[ecx]` alignment pad (size-driven).

Landing notes (not done): compare/isEither/getFinalOverride/getTemplateRec/getDrawable are
TU-visible inline bodies. compare specialisation = ledger
?compare@?$StringBase@D@@QBEHABV1@@Z (0x5FEB0, StringBase.cpp also inline/SELECT_ANY);
getFinalOverride = ?getFinalOverride@Overridable@@QBEPBV1@XZ (0x87A80, INIWater.cpp; the
emitted recursive COMDAT must be census-identical, cf. W3DViewRva00743CE0.cpp); isEither
is ledgered ?isEither@Rva0075AF00@@QBEHXZ (int) -- the private Shadow view's bool member
mangles differently; reconcile class/return type (call site tests AL). Shim callee names
from the archived port still need replacing with ledger names (callees.py list).
