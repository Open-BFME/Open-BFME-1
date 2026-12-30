# 00C0C07E - SlowDeathBehaviorModuleData construction, state 4

BFME 1 FuncInfo 00DFAAF8 has six states (map 00DFAAC8, predecessors
-1 through 4). State 4 destroys the four 12-byte elements at +E8
(callback 00417391). State 5 at 00C0C096 cleans up +160. The live
002093F0 source matches 404 bytes under the relocation mask but only
emits four states with VC7.1 /DNDEBUG /MD /EHsc.

The existing 0x00c0c07e.cpp attempt with typed array elements still
emits all six states. The last two actions measured 24 and 14 bytes,
matching apart from relocations. Parent DIR32 +8D targets VA 00429BFE.
That entry is already recorded as ?j_00029bfe@@YAXPAX@Z. Do not replace
that ownership with a second allocator constructor name.

* Destructor-only elements and explicit array initialization in the
  +128 member constructor gave 404 bytes with 11 differences but only
  five states. State 4 then cleans +160, not the array.
* Splitting the +128 and +150 clears into member constructors and using
  an initializer wrapper moved LEA EAX before the pushes and changed the
  zero register (38 differences). Keeping the original explicit vector
  call inside the +128 wrapper and the placement and rider stores gave
  404 bytes with 16 differences. MOV ECX,[ESP+0C] moves past the +1A5
  and +1A6 stores. /G5, /G6, /G7 and qualifier changes did not fix it.
  Two direct memset calls shortened the parent to 375 bytes.

BFME 2 e2e99959, GameLogic/Object/Behavior/SlowDeathBehaviorModuleDataCtor.cpp,
has a similar four-element group but diverges after +128. It does not
prove the BFME 1 field names. Next resolve how to reference the already
recorded callback from the typed array while retaining all six states.
Recheck the parent relocation and both cleanup actions together.
