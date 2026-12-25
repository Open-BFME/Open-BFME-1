# RVA 003E9D80 claim-value temporary

## Current result

The improved body is saved in targets/game/reverse/attempts/0x003e9d80.cpp. It adopts the existing canonical Coord3D header and retains the original donor comments. At revision 945a9518f21363ad7b76cf9f3d4d5eff32a7d428 it emits the complete retail extent and improves the previous bank. This remains a partial reconstruction. It does not pass the strict byte gate and makes no new production claim. The authoritative saved-source measurement is build/updatepos-003e9d80/bank-measurement.json, and the complete offset explanations are in build/updatepos-003e9d80/best-offsets.txt. The saved bank's raw probe is build/updatepos-003e9d80/bank-probe.log. The byte-equivalent trial and its strict gate output are retained in build/updatepos-003e9d80/final-bank-candidate.cpp and build/updatepos-003e9d80/final-candidate-scoped-byte-gate.log.

The banking tool independently measures against the unchanged shorter ledger extent and penalizes the omitted epilogue as a size difference. Its automatic score therefore differs from the explicit full-extent measurement. The preflight output and score calculation are retained in build/updatepos-003e9d80/ledger-extent-preflight-probe.log and build/updatepos-003e9d80/ledger-extent-preflight.json. Neither the ledger boundary nor the banking tool was changed to alter that ranking.

The new hypothesis was that materializing a Boolean claim result concealed the actual final-loop branch structure. The prior bank inserts two SETcc/TEST sequences where retail branches directly after comparing the goal ID. Moving the conditional write into an inline helper removes those sequences. Keeping the nullable position-ID read in an explicit scalar temporary then restores the retail loop rotation and instruction lengths. The hypothesis would have been refuted if that temporary retained the extra Boolean instructions or failed to change the measured output. The saved trial improves the measurement but does not settle the remaining allocation choices.

## Extent and ABI

The complete function occupies [0x003E9D80, 0x003EA23D). Its three return instructions are at 0x003E9DFC, 0x003E9E7D and 0x003EA23A. Each is RET 8. The final return ends immediately before INT3 padding at 0x003EA23D. The ledger's shorter extent omits the final epilogue. Every decoded conditional branch remains inside the complete extent, and the body has no outgoing tail jump. Raw decoding and the checked callee inventory are in build/updatepos-003e9d80/003e9d80-decode.txt and build/updatepos-003e9d80/checked-target.log.

The Object::setLayer caller loads the Pathfinder receiver from TheAI+0x0C, pushes Object+0x38 as the coordinate pointer, pushes the Object pointer, then calls ILT 0x00013647. That thunk jumps to this body. The complete OpenContain callers repeat the same argument order at 0x0022870D and 0x00228C53. Their full decoded bodies and checked inventories are retained as build/updatepos-003e9d80/001bebb0-decode.txt, build/updatepos-003e9d80/002284d0-decode.txt and build/updatepos-003e9d80/002289f0-decode.txt, with corresponding checked logs. The target reads coordinate X and Y through x87 loads, receives its receiver in ECX, and explicitly returns zero or one in AL. There is no hidden return storage or receiver adjustment at these calls. The observed callers discard the result, so they do not independently establish its source-level return type.

The AI interface receiver comes from Object+0x204. The calls at target offsets +0xC7 and +0xD5 use vtable offsets +0x1EC and +0x1F0 with no stack arguments. The base module vtable at VA 0x010BA8A8 routes those slots through ILTs to complete bodies at 0x00273080 and 0x0026F2C0. Both return their predicate in AL and use plain RET. The second slot retains its address-derived name. The terrain call at +0x254 uses slot +0xA4 with Object and a 32-bit layer. Its existing complete implementation at 0x001A7F70 returns through RET 8 and produces AL. The raw virtual evidence is in build/updatepos-003e9d80/vtable-ai.log and the corresponding address-named decode and checked files. Derived virtual implementations were not exhaustively enumerated.

This body registers no exception handler. Its local coordinates and scalar values require no destruction, so there is no constructor unwind map or cleanup ownership to reconstruct here. No STL container type is inferred.

## Fields and helper evidence

The actual cell-info pointer is read at cell+0. Both the target and the complete setter at 0x003F7250 access the position ID at info+0x18. The occupied-cell claim path compares info+0x14 with Object+0x74. Packed cell properties come from cell+0x0C; the ground-grid stride is 16 bytes. Object's cached current-cell words are at +0xA4 and +0xA8. These are instruction-derived offsets rather than allocation-size inferences.

The complete acquire helper at 0x003D7DB0 copies both coordinate words, writes the cell pointer at info+0x28, clears the fields from +0x08 through +0x20 at their observed widths, masks the flags at +0x24, and updates the free links at +0x2C and +0x30. It does not retain the coordinate pointer. Its decode and checked inventory are in build/updatepos-003e9d80/003d7db0-decode.txt and build/updatepos-003e9d80/003d7db0-checked.log. The existing acquire source labels +0x14 as a path parent and places its goal and position names one word later. That naming conflicts with the target and setter views. The trials follow the decoded target offsets and do not migrate any shared declaration or change the acquire source.

The radius helper is independently exact over its complete extent, and the bank retains it with inline linkage and noinline code generation. Authentic helper visibility was also tested for worldToCell, getCell, Object::getLayer, Object::setLayer, Thing::isKindOf, setPosUnit, the acquire helper, the override walker, the layer predicate, the float floor adapter and removePos. Their final trial emissions independently match their supplied complete extents modulo relocations. Raw helper outputs are in build/updatepos-003e9d80/helper-probes.log, build/updatepos-003e9d80/native-thing-helper-probe.log, build/updatepos-003e9d80/world-and-getcell-helper-probes.log, build/updatepos-003e9d80/object-layer-helper-probe.log, build/updatepos-003e9d80/remove-pos-helper-probe.log, build/updatepos-003e9d80/native-layer-and-walker-helper-probes.log, build/updatepos-003e9d80/set-layer-and-predicate-helper-probes.log, build/updatepos-003e9d80/float-floor-helper-probe.log and build/updatepos-003e9d80/retained-helper-verification.log. The initial simplified Thing, acquire store-order, layer-comparison and iterative-walker trials were not exact; their raw failures remain retained. No helper is newly claimed in the ledger.

## Remaining differences and rejected hypotheses

The improved trial has no relocation-layout drift or unresolved strict call binding. Its non-relocation and strict comparisons report the same remaining offsets. Before +0x411, the differences are scalar stack-home displacements. Retail uses this, radius, upper-cell count and cached ID at ESP+0x10, +0x14, +0x18 and +0x1C. The candidate rotates those homes to +0x14, +0x18, +0x1C and +0x10. At +0x411 through +0x438, the candidate moves the selected cell into ECX before the null and occupancy checks; retail retains it in EAX until the setter receiver is needed at +0x437. The remaining ground-cell differences are register choices and the cached-ID displacement. The complete per-byte mapping is retained in the offset file named above.

The compiler listings make the spill distinction explicit. The previous Boolean bank has a saved this slot. The direct-comparison candidate keeps this in EBX and spills the old-cell X value instead. The improved conditional setter saves this but gives the cached ID the first scalar slot. Raw frame tables are in build/updatepos-003e9d80/baseline-frame.txt, build/updatepos-003e9d80/minimal-frame.txt and build/updatepos-003e9d80/claim-conditional-setter-frame.txt.

Rejected experiments include scalar and enum signedness, Boolean and byte result widths, helper receiver and argument forms, native coordinate getters and setters, local value copies and scopes, separate loop variables, explicit loop limits, while and guarded-do forms, merged and split success guards, conditional setters, native OVERRIDE handling, helper definition placement, independent and combined authentic helper visibility, indexed frame locals, generated declaration and pointer-copy choices, scratch-register copy probes, and translation-unit code-generation options. The exact sources and unedited probe output for every measured trial are retained under build/updatepos-003e9d80/. The chronological experiment index is build/updatepos-003e9d80/measurements.txt. Reopening requires a new explanation for the observed spill priority or the early ECX receiver lifetime, supported by a source experiment that changes those specific differences. No assembly requirement is proved.

## Identity limits

The existing bank calls this Pathfinder::updatePos, supported by the corresponding Zero Hour operation and existing named callers. That evidence does not establish the exact retail spelling. The ILT oracle contradicts both the bank's Bool-returning decoration and the older void-returning decoration when checked against the actual thunk. Raw results are in build/updatepos-003e9d80/oracle.log. EA evidence supplies a Pathfinder source-file row but no method-name row for this target. The inherited bank name is retained for continuity; a production recovery needs an address-qualified name unless stronger identity evidence resolves the contradiction.

## Landed

The complete body [0x003E9D80, 0x003EA23D), 1213 bytes, matches from
game/GameEngine/Source/GameLogic/AI/PathfinderRva003E9D80.cpp. Both residues above came from the
claim helper. The plain condition (position unit empty, or goal unit is the object's own) with
accessors that name their result (`ObjectID id = m_info ? m_info->m_posUnitID : 0; return id;`)
gives retail's four scalar homes and its EAX cell receiver together.

Identity: the callers listed above fix the Pathfinder receiver and the
(Object *, const Coord3D *) arguments. The thunk table contradicts updatePos
(00013647-updatepos-pin-retirement.md), so the method keeps its address for a name. The Bool
return is proven by a caller this note missed earlier: the matched
Object::setTriggerAreaFlagsForChangeInPosition calls thunk 0x00013647 at +0xF4 and tests AL at +0xF9.
