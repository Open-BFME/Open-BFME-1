# 0x0058E390: x87 post-virtual-call schedule (2026-12-06)

Follows 20261205-0058e390-escape-slot-share.md. Bank unchanged (12 non-reloc diffs, attempts/0x0058e390.cpp).

## Session 2026-12-06 (claude-opus-5-5): no improvement, still 12 diffs
Base: best_d.cpp (12 diffs, first +0x1c5), repo HEAD d4e1ef4e. All trials in x/, results appended to results.jsonl.
Both residues are the same kind of tie: retail places an x87 op later than ours inside a block that starts right after a call
(+0x1c5: `fadd y` after the commoned/hoisted text1.m_data load; +0x216: `fstp h1` after the first getSize push).
Measured, all on best_d.cpp:
- Flags: /G5 /GB /GX /Oy /Ob1 /Ot /GS /GR /Gy /GF = 12 (identical); /G7 (+/arch:SSE) 1495; /Op 1316; /O1,/Os 1252; /Oy- 1324. /G7 keeps our site order too.
- Real WWMath Vector2 for first/second/largest/imageSize1/2 (field copies, `=`, `Set`): 185 (copy-forward regression).
- h1: `double h1` 1004; h1 reusing `x` (`x = (float)height` and `x = height`) 12; `float h1=0; h1+=height` 12;
  decl moved to arm/function top (h1 alone, h1/w4/h4) 12; volatile height read 1020; volatile h1 touch 1005.
- getSize site 2: m_drop4 hoisted to a local before/after h1 12, before drop2 call 1038; pointer locals for &width/&height 12;
  separate int w4i/h4i 139; inline text-size helper (out-params 1083, Point return 1138).
- y: `*(volatile float*)&y` read/compound 12; volatile height 1071; y+= duplicated into both arms 37 (merged back, w/h slots swap);
  y+= after data decl 12; `y = y + (float)height` 12; y decl after width/height 12, after getSize 50; `float x` hoisted with y 12.
- `data` local removed (m_memberC->at10): 14 (eax->ecx), so keep data.
- rowHeight via template max (by value / const-ref): 949-1032; keep ternary.
- Swapped at10 arms (`== 0`): 1113.
- Dummy locals +1..+16 (`float dN=0; (void)dN;`): all 12. Extra TU decls before the target (1..12 extern floats or tiny functions): all 12.
- Inlining ix/iy scoped temps into draw args: blocks 0,3 = 12; others 37-784.
- BFME 2 sweep `show` refused (stale functions.csv inputs; offline); earlier session found no donor. No ZH twin (setWordWrap users checked).
Conclusion: these two ties do not respond to local spelling, declaration placement, local count, TU numbering or flags.
Remaining untested leads: compiling inside the real home TU with canonical Display/DisplayString/UnicodeString headers
(header-level class shape), and the real isEmpty/string_base inline forms once StringBase is reconciled.
