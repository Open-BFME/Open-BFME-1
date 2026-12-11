# Rva000E5450Record destructor: 0x000E49E0

The 8-byte row at 0x000E49E0 is `?invoke@Rva000E49E0@@QAEXXZ`, an address-derived
stand-in from the member-offset tail-thunk family. Its real identity is
`??1Rva000E5450Record@@QAE@XZ`, the destructor the vector-erase unit already
declares and calls.

## Target evidence (BFME 1 retail 1.03)

1. The body is `add ecx,8 / jmp 0x00C87940` (8 bytes), and 0x00C87940 is
   `?releaseBuffer@?$StringBase@D@@AAEXXZ` — the string this release reaches.
   `add ecx,8` selects the member at +8 of the object.
2. `game/GameEngine/Source/Common/Containers/Rva000E5450VectorErase.cpp`
   independently lays the record out as `{ unsigned word0; unsigned word4;
   AsciiString name; }`: the AsciiString it destroys is exactly at +8, which is
   what the body's `ecx+8` names. So the object whose string at +8 is released
   is a `Rva000E5450Record`, and the releasing function is its destructor.
3. That unit declares `~Rva000E5450Record();` out of line and calls it through
   `_STL::vector<Rva000E5450Record>::erase`, which is the sole caller. It carried
   an `/alternatename` because nothing defined the dtor; `link_queue.csv` rank 346
   charges the unresolved spelling.
4. `symbols.csv` already pins the name at this address (`??1Rva000E5450Record@@QAE@XZ,0x000E49E0`,
   "BODY; independent complete caller and callee ABI"), with
   `identity_evidence/000e5450-vector-record.md` as the record.
5. `TailCallByPointerThunks.cpp` declares 0x000E49E0 as a callee only
   (`BFME_TAIL_CALL_CALLEE( 000E49E0 )`), so no other unit claims to define it.

## Body and boundary

The stand-in already reproduced the 8 bytes; the only change is the function's
name — the family entry became the class's destructor, which reaches the same
member through the same tail jump. Extent 8 bytes, ending where the compiler's
`int3` padding starts.

## Verification

`add_match.py '??1Rva000E5450Record@@QAE@XZ' 0x000E49E0 8
game/GameEngine/Source/Common/MemberOffsetTailThunks.cpp --replace-rva 0x000E49E0
--correct-identity '?invoke@Rva000E49E0@@QAEXXZ' --identity-evidence <this file>`
re-ran `./build.sh` on the family TU: 212 of 212 rows matched (the other 211
unchanged by the edit, measured before the repoint), scoped byte verification OK.
`Rva000E5450VectorErase.cpp` then verifies with the `/alternatename` deleted, and
rank 346's `unresolved` line is gone.
