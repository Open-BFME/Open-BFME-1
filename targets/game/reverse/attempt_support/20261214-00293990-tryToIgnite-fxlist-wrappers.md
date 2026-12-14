# 0x00293990 FlammableUpdate::tryToIgnite: 401 -> 122 diffs (2026-12-14)

Bank: targets/game/reverse/attempts/0x00293990.cpp (962/961 B, 122 non-reloc diffs, shape 0.993, 3 structural). Donor: inputs/reference/bfme2-rebuild 9bb461a5 src/Code/GameEngine/Source/GameLogic/Object/Update/FlammableUpdate.cpp:371 loop shape (byte-neutral; no flags, layouts or addresses transferred).

# 0x00293990 ?tryToIgnite@FlammableUpdate@@QAEXXZ (961 B) — wf handoff 2026-12-14

Result: NOT exact. Best 962/961 B, 122 non-reloc diffs (was 950 B / 401 diffs), shape 0.993, 3 structural.
Best source: build/wf/0x00293990/best_0x00293990.cpp (= vP2.cpp). Banked attempt targets/game/reverse/attempts/0x00293990.cpp is the starting point; the diff is only the two FXList static-wrapper bodies plus donor if/else loop.

## The lever that moved it
The two inline FXList static wrappers decide two regalloc outcomes on their own:
- named `self` local in **doFXObj** -> retail prologue/callee-saved set (no `me` spill at +0x53).
- named local of any kind in **doFXPos** (`self`, `const FXList *self`, early-return form) -> cursor enregistered in EBX at the loop head (950 B, no `jmp`/`mov eax,[esp+10h]` reload block).
- So: doFXPos plain (`if (fxList) { if (!fxList->bfmeIsBlocked()) fxList->doFXPos(...); }`, or the `const_cast` inline-expression form), doFXObj with `self` = retail's loop rotation, cursor home [esp+10h], element at 14h/18h, self spill at 1Ch. 401 -> 122 diffs.
- The landed FXListDoFXObjStatic.cpp shape with `self` is right for doFXObj only.

## Remaining residue (all of it)
1. EBX/EBP swap across the whole body. Retail: `me` is EBP; the short getObject()/fx/obj temps and the loop-bottom cursor are EBX. Ours is the other way round. Same instructions, only register numbers differ.
2. A 1-byte shift from (1): `mov edx,[ebx]` is 2 B where `[ebp]` takes 3. That changes the loop-head align pad (`lea esp,[esp]` 7 B vs retail `lea ebx,[ebx]` 6 B). Expected to fix itself once (1) is solved.
3. In the doFXObj arm, retail stores self to [esp+1Ch] BEFORE the `je`. We store it after.

## Tried and inert on the best config (122 diffs unchanged)
`Object *me = getObject()`; `Object *const me`; `register`; donor `if (m_status == 0) { ... }` wrapper; dropping the named `obj`; `++e` instead of advanceFireFXCursor(&e); `Matrix3D(true)` ctor;
`inline` instead of `__forceinline` on the wrappers; a named `FXList *fx` in the doFXPos arm; inverted if/else arms; donor if/else vs the goto form; doFXObj early-return or `const FXList *self` forms.
## Tried and worse
- `me` declared before the status check: 423 diffs.
- `data` hoisted to the top: 419 diffs.
- `applyPending` called through getObject(): 387 diffs.
- Named sleepTime: 965 B.
- doFXObj `self` declared before the `if`, or calling through fxList: 391 diffs.
- Separate fx/AsciiString locals instead of an element copy: the aligned frame is lost (shows the 8-byte loop-local class is what triggers `and esp,-8`).
- Real `_STL::vector<FireFXElement>` member + const_iterator: 683 diffs.
- Explicit inline copy ctor: inert. The default+assign version: 979 B.
- Loop forms (const cursor, while, do/while, post-inc, `*e++`, reference alias): 947-952 B.
- Forceinline body helpers taking ref/value/ptr: 952 B.

## Donor
- inputs/reference/bfme2-rebuild 9bb461a5, src/Code/GameEngine/Source/GameLogic/Object/Update/FlammableUpdate.cpp:371.
- It is an /O1 BFME2 body (781 B). Its statement structure, merged bone/drawable guard with if/else, and `++it` last are adopted and byte-neutral here.
- Its FireFXEntryVec header with inline begin()/end() was not adopted; a real vector was worse.
- Its flags, layouts and addresses were not transferred.

## Next ideas
- The EBX/EBP flip is a priority/byte-demand question (see shape_levers "One-bit bit-fields move a loop count from EBX to EBP").
- Try visible/real declarations for the callees that `me` feeds: setStatus, notifyModelConditionChanged, setDisabledUntil, setStatusBit, and the Rva001BE220Receiver dispatch.
- Try the real object.h getDrawable and getBodyModule accessors.
- Try a real BodyModuleInterface header.

## Landing notes (once exact)
- The home TU is game/GameEngine/Source/GameLogic/Object/Update/FlammableUpdate.cpp. It still carries the wrong ZH copy (census wrong_selected). Replace that copy with this body, then delete the naked lift FlammableUpdateTryToIgniteThunk.cpp.
- uw_00c11ba0 (state 0, handler 0x00C11BC1, FuncInfo 0x00E00F74) needs the real EH-bearing body to anchor it. That is why the lift must go.
- Pins already exist: StringBase copy ctor 0x00887B60; Rva001BE220Receiver; `?bfmeIsBlocked@FXList@@QBE_NXZ` ILT 0x00011F77.
- Prefer FXListRetail.h's non-const bfmeIsBlocked with const_cast; recheck bytes if you switch.
- No new data rows were identified.
