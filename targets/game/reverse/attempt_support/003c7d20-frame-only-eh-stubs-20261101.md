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
