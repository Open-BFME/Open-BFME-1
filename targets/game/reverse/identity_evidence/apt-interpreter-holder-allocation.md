# Interpreter holder allocation at 0x00897560

The old symbol `?Rva00897560@@YAPAXI@Z` names a stand-in from
WideHeaderedAlloc.cpp. Its macro covers many independent bodies
with the same bytes. Only this instance has the following caller
chain. The replacement is the existing header specialization
`??2?$Rva0089ABC0HeaderedNew@VRva00897590HeaderedDelete@@@@SAPAXI@Z`.

* BFME 1 retail 1.03 has a 33-byte allocator ending in RET. It
  requests eight extra bytes from VA 01337828 and registers the
  advanced pointer with 00897300. The raw body cannot identify
  which class requests that allocation.
* The only direct caller found by callers_of.py is 008D1CA0.
  Opcodes at +98h and +DBh both request 1Ch bytes. Both call the
  00899CB0 holder constructor on the result. The action table at
  VA 012D5A68 selects 008D1CA0 for opcode 69h. See also
  008d1ca0-allocation-and-unwind.md for the failed constructor
  paths at 00C5A700 and 00C5A70F. Both pass 1Ch to 00897590.
* Rva89ACB0Holder.h is the existing declaration used by the
  constructor in Rva0089ABC0RegisterBuiltins.cpp. Its layout has
  flags at +4, the state at +8 and a held pointer at +18h.
  class_contract.py reports size 28. CheckHolderSize verifies it
  here too. This header inherits the allocator specialized for
  Rva00897590HeaderedDelete. Including it in the interpreter gives
  both call relocations to that specialization. Its emitted body
  matches the old provider in all 33 bytes and both relocations.
* The other two interpreter sites, 008CF030 and 008D0080, inline
  the allocation and still call the same constructor. A local
  forwarder to the generic helper changed the inlining decisions
  or emitted a different call target. No forwarder or alias is
  needed with the shared header.

WorldBuilder establishes the file of 008D1CA0. Placement of its
out-of-line allocation helper follows the emitted definition and
the two direct calls. The header spelling is the existing BFME 1
reconstruction. No EA name for this operator is asserted. The
BFME 2 donors e2e99959950e and d4b755ce6711 supplied no independent
declaration for this address-derived specialization.
