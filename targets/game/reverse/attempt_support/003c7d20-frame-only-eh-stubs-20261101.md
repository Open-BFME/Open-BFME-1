# Frame-only EH stubs 0x003C7D20 / 0x004C6A70 / 0x0072EAA0 (session 520)

All three retail bodies are an SEH registration and restore with no other
code: `push -1; push handler; mov eax,fs:[0]; push eax; mov fs:[0],esp;
mov ecx,[esp]; mov fs:[0],ecx; add esp,0xC; ret[ 4]` (0x4C6A70 adds
`mov al,1`). FuncInfo (magic 19930520) has no try blocks; every unwind entry
has a NULL action: 0x72EAA0 one state, 0x3C7D20 and 0x4C6A70 two (1 -> 0).
No frame slot is allocated, yet the push-first registration order is used.
0x0072EAA0's matched row is still inline asm in GridDispatch006D2130.cpp.

Trial drivers: build/a1s520/vq.py (0x72EAA0 symbol) and vpp.py (0x3C7D20),
`/DNDEBUG /MD /EHsc`, probe.py. A = `{char *s; A():s(0){} ~A(){if(s)release(s);}}`.

| source shape | result |
|---|---|
| one destructible local, or any constant-false / unreachable block of them, `__noop(A())`, inline helpers with constant args | frame removed (1-9 B) |
| empty or inline-empty destructors (`~E(){}`, `~D(){nop();}`) | no EH at all |
| two locals, or one local live across a call that folds late (`A a; if (a.s) release(0);`) | 37 B (0x72EAA0 target 35): push-first form plus `push ecx` slot, 10 diffs |
| three locals, or 64-byte objects | `sub esp,N` and the fs-first form |
| 0x3C7D20 as `prepare(P item)` with by-value `P {Item *p; ~P(){if(!this)release(p);}}` plus `A a;` or an empty-class local | **37/37 B, 5 diffs: only the registration order (fs-first)** |
| same plus a late-dead call or a second local | 39 B, push-first with a slot |
| flags /O1 /Os /Ox /G5 /G6 /G7 /Og /Ot | no change (O1/Os drop the frame) |

Observation (objdump of our object): every variant that keeps the frame also
keeps a real unwind funclet (`lea ecx,[ebp-x]; jmp ~A`), and that funclet is
what holds the slot. Retail's actions are NULL, so retail's destructible
objects must have become dead (their cleanup proven unreachable, as in the
0x0013BE40 dead-loop state) before frame layout while the EH frame decision
survived. The push-first order then seems to follow a slot that was planned
and later dropped (our measurements: push ecx -> push-first, sub esp ->
fs-first, no slot -> fs-first).

Open: a source shape whose destructible locals are dead only after EH-state
numbering but before frame layout, with no surviving code. Candidates not
yet tried: a loop over a container whose zero count is known only through a
member store made by an out-of-line base ctor (the 0x13BE40 mechanism, but
that leaves the ctor call), by-value parameter whose destructor is the only
state plus a dead nested block.

## 2026-12-10 (wave 54 decoupe, claude-opus-5-5): retail census and FuncInfo decode

Facts from retail. The census decodes, with capstone, every ledger row of 20 B or more that
starts with `push -1` or `mov eax,fs:[0]` and holds the whole registration (`push -1`,
`push handler`, `mov eax,fs:[0]`, `push eax`, `mov fs:[0],esp`) in its first 16 instructions:
8,507 rows. Counts are ledger rows; one address can have several.

- Form, from where `mov eax,fs:[0]` sits: push-first, after both pushes (6,337 rows);
  fs-first, before them (1,948); hybrid, between them (`push -1; mov eax,fs:[0];
  push handler; push eax`, 222).
- Frame allocation is read over the prologue, up to the first other push, branch or call.
  It is a `push ecx` slot (the first push after the write), a `sub esp,N`, or the
  `mov eax,N` + `call` __chkstk probe.

| form | `push ecx` slot | `sub esp,N` | __chkstk probe | none |
|---|---|---|---|---|
| push-first | 4,019 | 2,311 | 4 | 3 |
| fs-first | 0 | 878 | 12 | 1,058 |
| hybrid | 0 | 216 | 5 | 1 |

- Push-first with **no** frame allocation occurs at exactly three addresses: these three
  stubs, 0x003C7D20, 0x004C6A70 and 0x0072EAA0. The other no-allocation frames are fs-first,
  except one in the hybrid form: 0x008C6C20 (`push -1; mov eax,fs:[0]; push handler;
  push eax; mov fs:[0],esp; push ebx`).
- The instruction right after the write is not an allocation test. Take the 1,442 fs-first
  rows whose first four instructions are adjacent. 343 of them delay the write behind one
  instruction (306 rows) or two (37), for example 0x002EBAF0: `push eax;
  mov eax,[esp+0x10]; mov fs:[0],esp; sub esp,0xC`. fs-first and hybrid rows also often
  schedule a load between the write and `sub esp`. Counted by the instruction right after
  the write, these 1,442 rows split into 729 with `sub esp,N` and 713 without.
- Retail FuncInfo (magic 0x19930520, nTryBlocks 0, nIPMap 0): 0x003C7D20 (FuncInfo VA
  0x0120F318) and 0x004C6A70 (VA 0x01219A68) have maxState 2 with unwind entries
  {0: to -1, action NULL} and {1: to 0, action NULL}, so the states are nested. 0x0072EAA0
  (VA 0x0123CF1C) has maxState 1 {0: to -1, NULL}.

Correction to the table above: the "37/37 B, 5 diffs" variant (by-value `P` with
`if(!this)` dtor plus `A a`) emits maxState **1** with a real unwind funclet (`$L`, the
`~P` call) and the COMDATs ??0A/??1A/??1P. Its EH data therefore differs from retail, on
top of the prologue order. The fs-first 37-B variants measured this session, all with the by-value
`P` parameter (`{A a;} A b;`, `A a; a.s=0;`, `A();`, `for (A a; a.s;);`, `P copy(item);`),
have the same 1-state, 1-funclet FuncInfo.

New shapes (`?prepare@Rva003C8340@@QAEXPAVRva003C8340Item@@@Z`, `/DNDEBUG /MD /EHsc`):

| shape | result |
|---|---|
| `A a; A b;` | 39 B, push-first, `push ecx` slot, 1 funclet |
| `A a;` alone | `ret 4` |
| `try { ext(); } catch (...) {}` | 68 B; NULL actions, but toState -1/-1 and one try block |
| nested try around an inline empty call | `ret 4` |
| placement `new (item) T` with an inline empty placement delete (also inside `if (item == 0)`) | `ret 4` |
| member object `U { T t; }` with dead dtors | 26 B, 1 funclet |
| by-value `P` plus `A a; A b;`, an address-taken `A`, a dead loop, `A b(a)`, an early return | 39 B, push-first, slot |

Open: two nested states whose actions become NULL (no funclet left) while a slot is planned
long enough to pick the push-first template. No source in this table does that.

## 2026-12-10, second pass (wave 54 decoupe, claude-opus-5-5): dead-loop states

Same symbol and flags (`/DNDEBUG /MD /EHsc`); FuncInfo read from our object's `.xdata$x`.
`A` as above; `P {Item *p; ~P(){if(!this)release(p);}}` by value; `VC {int n; VC():n(0){}
virtual int count() const {return n;}}`; `VD` = the same with `virtual ~VD(){}` instead.

| source shape | result |
|---|---|
| `prepare(P item) { VC c; for (int i = 0; i < c.n; ++i) { A a; A b; } }` | **37/37 B, 5 diffs (registration order only); FuncInfo maxState 2 {0: -1, ~P funclet}, {1: 0, NULL}, nTry 0** |
| same with a plain `{int n;}` counter, or `for (int i = 0; i < 0; ++i)` | same 37 B and same two states |
| same with one local `A a;` in the loop | 37 B, one state (~P) |
| same with three locals | 37 B, three states: ~P, then {0, NULL}, {1, NULL} |
| `VD c;` local plus the dead loop, no `P` | 41 B, fs-first, `sub esp,8`; {0: -1, ~VD}, {1: 0, NULL} |
| the dead loop with no live state (any counter, one to four locals, nested or consecutive loops, `if`/`while`/`switch` forms, placement `new` inside) | `ret 4`: the frame is dropped |
| a dead `try { A a; } catch (...) {}` inside the loop | 12 B loop residue, no EH |
| `try` with a call inside the loop | the loop stays (119-134 B, `ebp` frame) |

Facts measured: a destructible local in dead code keeps a numbered EH state with a NULL
action, nested under the state that is live at that point, and k such locals give k-1
states. That reproduces retail's state 1. In our compiler the frame survives only while
some state still has a funclet (state 0 here); with dead states alone the frame is
dropped. Retail's state 0 is also NULL, so retail kept the frame after its last funclet
was gone. Still open: what drops the live state's funclet late, or what keeps the frame
without one. The push-first order is still not reproduced.

## 2026-12-10, solved (wave 54 decoupe, claude-opus-5-5)

The missing piece was an object whose class has an EMPTY user-declared destructor. Measured
FuncInfo from our objects:

| source shape | result |
|---|---|
| by-value `P {Item *p; ~P(){}}` plus a dead loop holding three destructible locals | **37/37 B EXACT, push-first, maxState 2 {0: -1, NULL}, {1: 0, NULL}, nTry 0 = retail** |
| same with two dead locals | 37/37 B EXACT bytes, but one state only (retail has two) |
| same with one dead local | `ret 4`: the frame is dropped |
| plain local `R r;` (`~R(){}`) plus the same dead loop, in a `bool` method returning true | 37/37 B EXACT against 0x004C6A70, two NULL states (not landed) |

So the empty-destructor object takes state 0 with a NULL action, k dead locals (k >= 2) add
k-2 nested NULL states, and MSVC 7.1 keeps the frame in the push-first order. The byte gate
cannot see FuncInfo: the two-local form is byte-exact with the wrong state count, so check
`.xdata$x` (maxState, actions, nTryBlocks) before landing a sibling.

Landed: 0x003C7D20 as `Rva003C8340::rva003C7D20(Rva003C7D20Arg)` in
`game/GameEngine/Source/Common/Rva003C8340.cpp`. The caller `set` now passes
`Rva003C7D20Arg item = { value };` (an aggregate, so the copy is a plain `push edi` as in
retail; a converting constructor adds in-place construction code: 132 B, 49 diffs).
Siblings: 0x004C6A70 (`mov al,1; ret`, no argument, two states: the local form above) and
0x0072EAA0 (`ret`, one state; its row is still inline asm in GridDispatch006D2130.cpp).

## 2026-12-10, round 3 (wave 54 decoupe, claude-opus-5-5): the family

FuncInfo checked by hand on each landed object (`.xdata$x`), since the byte gate does not read it.

| body | form landed | retail FuncInfo reproduced |
|---|---|---|
| 0x004C6A70, 37 B, `mov al,1` | `R object;` (empty destructor) plus a dead loop of three locals, free function `rva004C6A70`, in `game/GameEngine/Source/Common/Rva004C6A40.cpp` | {0: -1}, {1: 0}, NULL, no try; push-first |
| 0x004C6AA0, 51 B, bfmeReg1033 | two blocks, `{ R; 3 dead locals }` then `{ R; 2 dead locals }`, replacing the inline-asm frame in `BfmeConv1033.cpp` | {0: -1}, {1: 0}, {2: -1}, NULL, no try; fs-first (the body calls) |
| 0x002C4910, 86 B, bfmeDoBESE | slot object with an empty destructor, its address taken in `if (0) { L local; use(&slot); }`, in `BfmeConv1969.cpp` | {0: -1}, NULL, no try; push-first with `push ecx` slot |

0x002C4910 trials (`/DNDEBUG /MD /EHsc`):

| shape | result |
|---|---|
| empty-destructor slot object plus two or three dead locals (also a volatile member, a late-dead `Counter` loop, the dead loop reading the member, the destructor defined after the function) | 71 B, fs-first, object deleted: no slot, no guarded store |
| destructor `m_p = 0` or `if (0) sink(m_p)`, with or without dead locals | 94 B, push-first with slot and store, but a `$L` funclet and the state store |
| empty destructor and `if (0) use(&slot)`, no dead local | 52 B: slot and store, no frame |
| empty destructor, `use(&slot)` in the dead code next to one or two dead locals (loop or `if (0)`, any placement) | 86 B; one NULL state, except two locals before the use (two states) |
| constructor `if (p) m_p = p;` | 4 bytes off: argument loads in ecx/edx |
| constructor `if (owner->m_04) m_p = owner->m_04;` | exact: eax/ecx as retail |

Still open in the family: 0x0072EAA0 (claimed by the lifts-petits lane this wave), 0x004DAFA0
(RankPoints constructor, a MASM TU; fs-first, one NULL state: the empty-destructor object plus
dead locals gives that prologue in a calling body, untested there), 0x001B9D00 and 0x00149470.
