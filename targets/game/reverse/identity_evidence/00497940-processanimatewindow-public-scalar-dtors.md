# ProcessAnimateWindow*: the family's scalar deleting destructors are PUBLIC

Eight matched 30-byte rows in `functions.csv` name a scalar deleting destructor
with the protected access digit:

| RVA | row name (before) | ILT slot |
| --- | --- | --- |
| 0x00497940 | `??_GProcessAnimateWindowSlideFromBottom@@MAEPAXI@Z` | 0x0002A004 |
| 0x00496830 | `??_GProcessAnimateWindowSlideFromBottomTimed@@MAEPAXI@Z` | 0x00034798 |
| 0x004978E0 | `??_GProcessAnimateWindowSlideFromLeft@@MAEPAXI@Z` | 0x0000FE07 |
| 0x004978B0 | `??_GProcessAnimateWindowSlideFromRight@@MAEPAXI@Z` | 0x00015203 |
| 0x004979A0 | `??_GProcessAnimateWindowSlideFromRightFast@@MAEPAXI@Z` | 0x00001EA6 |
| 0x00497910 | `??_GProcessAnimateWindowSlideFromTop@@MAEPAXI@Z` | 0x00004AD9 |
| 0x00497970 | `??_GProcessAnimateWindowSlideFromTopFast@@MAEPAXI@Z` | 0x0002A6C6 |
| 0x00496A40 | `??_GProcessAnimateWindowSpiral@@MAEPAXI@Z` | 0x0003A43B |

Retail links `/INCREMENTAL`, so every external function owns a 5-byte jump thunk
whose ILT slot fixes the linker hash bucket of its decorated name.
`tools/ilt_oracle.py check` is the arbiter; measured at the eight bodies above
(`python3 build/squad11-mangle/chk.py` drives it):

| class | `??_G...@@UAEPAXI@Z` | `??_G...@@MAEPAXI@Z` |
| --- | --- | --- |
| SlideFromBottom | CONFIRMED p=1.04e-03 | CONTRADICTED |
| SlideFromBottomTimed | CONFIRMED p=2.74e-03 | CONTRADICTED |
| SlideFromLeft | CONFIRMED p=1.17e-03 | CONTRADICTED |
| SlideFromRight | CONFIRMED p=3.65e-03 | CONTRADICTED |
| SlideFromRightFast | CONFIRMED p=1.17e-03 | CONTRADICTED |
| SlideFromTop | CONFIRMED p=4.04e-04 | CONTRADICTED |
| SlideFromTopFast | CONFIRMED p=2.61e-03 | CONTRADICTED |
| Spiral | CONFIRMED p=1.96e-03 | CONTRADICTED |

The complete destructor agrees: `??1ProcessAnimateWindowSlideFromBottom@@UAE@XZ`
is CONFIRMED at 0x004963F0 (p=3.26e-04) and the `@@MAE` spelling CONTRADICTED, and
`ProcessAnimateWindow.cpp` — the TU that defines every one of these destructors
against the shared header, which declares them `public:` — already emits the
public spelling (`// ??1...@@UAE@XZ present-unmatched` markers, eight of them).

## What was wrong

Each of the eight emitting TUs carries a TU-local class view whose destructor sat
under `protected:` (the class body was spelled protected on the assumption that
`??_G` and `??1` share an access digit). The 30-byte wrapper body does not change
when the access digit changes, so the rows matched byte-for-byte while wearing the
wrong name — and every one of the eight TUs additionally emitted an
`unresolved ??1<Cls>@@MAE@XZ` reference for a complete destructor that only exists
in the public spelling.

## The repair

* Eight TU-local class views: `protected:` -> `public:` for the destructor only.
  The other members of those sections are `friend` declarations, which no access
  label affects.
* Eight `functions.csv` rows renamed `...@@MAEPAXI@Z` -> `...@@UAEPAXI@Z`.
* The eight `symbols.csv` pins those rows own (the ILT slot addresses listed
  above) renamed with them, so no pin keeps the contradicted spelling.
* No code changes: `./build.sh` reports the same 30-byte bodies.

Expected false fits if every CONFIRMED fit were wrong: their sum, 1.6e-02.

## SlideFromRight is NOT part of this landing (banked)

`??_GProcessAnimateWindowSlideFromRight@@UAEPAXI@Z` is CONFIRMED at 0x004978B0
(p=3.65e-03) and `@@MAE` contradicted, so the class belongs in the list above.
It cannot land yet, for a reason outside the eight rows: the 30-byte wrapper's
call goes to the complete destructor at ILT 0x00043FB8 -> 0x00495690, and that
7-byte body is a `gen-shim` (`?m@Gen_00495690@@QAEXXZ`) whose ILT window is wide
enough to CONFIRM BOTH `??1ProcessAnimateWindowSlideFromRight@@UAE@XZ` and
`@@MAE@XZ` (p=8.48e-04 each). `Pin delta` then refuses the renamed pin as
`pin-on-other-identity` — "ILT CONFIRMED, but the body already carries the real
name(s) `??1...@@MAE@XZ`" — because the one rival spelling the ILT cannot refute
still stands, and a diff may not retire a rival it cannot refute.

It unblocks by giving the 7-byte body its own identity: recover
`~ProcessAnimateWindowSlideFromRight() { }` at 0x00495690 as clean C++ and
repoint `?m@Gen_00495690@@QAEXXZ` with `add_match.py --replace-rva 0x00495690`
(its extent is 7 bytes, the empty destructor's `mov dword ptr [ecx],vtable;
ret` shape). With the row standing, the rival `@@MAE` pin is no longer a real
name at that address and the whole family lands in one more commit. The class
files stay untouched for now: its view keeps `protected:` and its row keeps the
spelling the pins agree on, so no row or file is left half-renamed.
