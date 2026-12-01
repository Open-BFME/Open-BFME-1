# `?isHosting@PeerThreadClass@@QAE_NXZ`: one COMDAT name, two retail identities (banked)

Census 2026-11-30 16:46 at `0f9e00a444`. Queue row `??_7PartitionFilter@@6B@`'s neighbour
(link queue, `losers`): 1,756 B in 2 files, plus a third file on the same comdat:

    game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerQRServerKeyCallback.cpp        1,709 B
    game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadQRTeamKeyCallbackThunk.cpp   47 B
    game/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThreadQRPlayerKeyCallback.cpp  608 B
      (this one also carries an AsciiString `?set@` row: squad17's lane)

    comdat  ?isHosting@PeerThreadClass@@QAE_NXZ
            (first: differs from the first copy in link order (no retail address))

## What retail actually shipped

`python3 tools/dis_retail.py <rva> 7` on the three addresses the ledger gives this
symbol through its `?dup_` twin rows:

    0x001E1030   8a 81 ac 00 00 00  c3    mov al, byte ptr [ecx+0xac] ; ret   (7 B)
    0x00427400   8a 81 b0 00 00 00  c3    mov al, byte ptr [ecx+0xb0] ; ret   (7 B)
    0x006429E0   8a 81 ac 00 00 00  c3    mov al, byte ptr [ecx+0xac] ; ret   (7 B)

Two byte-distinct bodies, three addresses. That is the whole blocker: the census
rule for a COMDAT name with no retail address (`link_census.keep_rule`, rule
`first`) keeps the first copy in link order and charges every copy that differs
from it. Four objects emit the name (index `build/link_census/link_index.pkl`):

    peer^thread.obj                         7 B  8a81b0000000c3  digest da4fae68efbb   (kept: +0xB0)
    peer^thread^q^r^team^key^callback^thunk 7 B  8a81ac000000c3  digest ee4fea6c9184   (+0xAC)
    peer^q^r^server^key^callback.obj        7 B  8a81ac000000c3  digest ee4fea6c9184   (+0xAC)
    peer^thread^q^r^player^key^callback.obj 7 B  8a81ac000000c3  digest ee4fea6c9184   (+0xAC)

So `PeerThread.cpp`'s +0xB0 copy is the kept one and the three +0xAC copies are
charged, even though a +0xAC body is *also* retail's (twice).

## The two gate-checkable fixes both fail, measured

1. **Rename the local views** (`#define isHosting isHosting_LocalView`, the
   `hasPassword_LocalView` pattern already used in this same TU) so no second copy is
   emitted. The comdat blocker clears, but `./build.sh` then FAILs two landed rows:
   `?dup_001e1030@@YAXXZ` and `?dup_006429e0@@YAXXZ` — *"symbol not found in object:
   ?isHosting@PeerThreadClass@@QAE_NXZ"*. The Thunk TU is the only emitter of the
   +0xAC body those rows are matched to, so this trades 1,756 B for 14 B of rowed
   bodies. Refused; the edits were reverted.
2. **Pin the symbol in `symbols.csv`.** `tools/pin_consistency.py` invariant is one
   name, one byte-equal body; the +0xB0 body is not byte-equal to the +0xAC pair, so a
   pin can express one identity only — the other identity's emitter is then either
   charged (as now) or its row loses its body (as in 1).

## The fix that does work, and why it needs a decision

`link_census.RetailTruth.verdict()` returns "retail" when the copy matches **any**
address in the symbol's ledger home, and `keep_rule` never charges a proven copy. The
`?dup_` rows carry `gen-alias;object-symbol=?isHosting@PeerThreadClass@@QAE_NXZ`, and
`link_census.py:764` deliberately drops the object symbol from the ledger for a
`gen-alias` row. Drop that one token from the three rows' notes and the symbol's home
becomes all three addresses:

    now:              home []                                  PeerThread.cpp None, Thunk None, QRServerKey None, QRPlayerKey None
    3-address home:   home [0x1E1030, 0x427400, 0x6429E0]       all four copies  ->  "retail"

Reproduce with `link_census._comdat_sections(<build/match/*.obj>)` +
`RetailTruth(rows).verdict(sym, body, relocs, digest, size)`; the four objects are the
ones listed above. Under that home no copy loses, so all four files' comdat blocker
clears with **no source change**.

Why it is not landed here: it asserts one symbol at three addresses, which
`AGENTS.md` ("Retail was linked without identical-COMDAT folding, so each body has
exactly one identity") and `tools/pin_consistency.py` both forbid; three same-name
COMDATs cannot survive one link, so at most one of the three `?dup_` rows is really
this symbol and the +0xB0 one is more likely a *different* accessor of a class whose
flag sits at +0xB0. Either reading is a ledger-policy call, not a lane repair:

* if the three `?dup_` rows are accepted as one disputed symbol with three candidate
  bodies (like `symbols.csv`'s additive candidate list), the change is three note
  edits and nothing else, and it unblocks 1,709 + 47 B outright and 608 B more once
  squad17's `?set@AsciiString` row lands;
* if not, the honest repair is to re-home 0x00427400 to its real owner (it is the only
  +0xB0 variant) and let the two +0xAC rows stand, which needs an identity for
  0x00427400 that nobody has yet (`tools/name_oracle.py --class PeerThreadClass
  --offset 0xB0`, and the four emitters above are the only consumers).

Do not repeat the rename experiment: it is measured to cost two rowed bodies.
