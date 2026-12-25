# isForcedIntoWantingState 0x002C5B30 and isForcedIntoBusyState 0x002C5B70

Both rows were matched under the stand-in names `?bfme5OwnerIsA@@YADPAVBfme5Owner@@@Z`
(0x002C5B30, 48 B) and `?bfme5OwnerIsB@@YADPAVBfme5Owner@@@Z` (0x002C5B70, 48 B).

Retail 1.03 facts:

- `ilt_oracle.py check` CONFIRMS both names exactly:
  `?isForcedIntoWantingState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` at
  0x002C5B30 (p_false 3.26e-04) and
  `?isForcedIntoBusyState@SupplyTruckStateMachine@@SA_NPAVState@@PAX@Z` at
  0x002C5B70 (p_false 1.04e-03).
- The matched constructor `??0SupplyTruckStateMachine` 0x002C6430 stores thunks
  0x0041C445 -> 0x002C5B70 (state 1, busy) and 0x00431C87 -> 0x002C5B30 (state 2,
  wanting) in its condition tables, the entries Zero Hour's table gives these two
  predicates.
- Bodies: state +0x1C (machine), +0x10 (owner), +0x204 (AI), AI slot +0x144
  (getSupplyTruckAIInterface, the slot the matched siblings 0x002C6CC0 and
  0x002C6DD0 use), then interface slot +0x30 or +0x38. The matched
  0x002C57E0 (privateIdle) calls setForceBusyState at +0x34, so the order is
  isForcedIntoWantingState, setForceBusyState, isForcedIntoBusyState, as in
  Zero Hour's SupplyTruckAIInterface.
- `ea_evidence.csv` and `tu_map.csv` place both bodies in SupplyTruckAIUpdate.cpp.
