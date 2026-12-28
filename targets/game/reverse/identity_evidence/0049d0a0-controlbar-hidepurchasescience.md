# 0x0049D0A0 is ControlBar::hidePurchaseScience; 0x00598F30 is a free function

The ledger gave `?hidePurchaseScience@ControlBar@@QAEXXZ` to the 47-byte body at
0x00598F30 and left 0x0049D0A0 as a generated jump. Retail
(`inputs/baselines/bfme1/retail-1.03-unpacked`, RVA = VA - 0x400000) says the
method is 0x0049D0A0.

Bytes:

- `0x0049D0A0`: `e9 ca 86 b9 ff`, `jmp 0x0003576F`, then INT3 padding. It sits
  between ControlBar bodies (0x0049D070 hideCommunicator, 0x0049D0B0
  setSquishedControlBarConfig), not in the incremental-link table.
- ILT `0x00020347` is `jmp 0x0049D0A0`; ILT `0x0003576F` is `jmp 0x00598F30`.

Calls, from a scan of every direct call and jump:

- `0x00020347` is reached from 0x0039696C (GameLogic::closeWindows), 0x004C0D89
  (HideControlBar), 0x004C48DC and 0x004C49B7 (GeneralsExpPoints). Each loads
  ecx from 0x012F33F8, TheControlBar, first. Zero Hour's versions of these
  callers call `TheControlBar->hidePurchaseScience()`.
- `0x0003576F` is reached from 0x0049D0A0, 0x0049FFA8, 0x004A2307, 0x0050E9B4
  and 0x00569A6A. The last two do not load ecx, and the body never reads it.

Name check, `tools/ilt_oracle.py check` against the order of retail's jump table:

- `?hidePurchaseScience@ControlBar@@QAEXXZ` at 0x0049D0A0: CONFIRMED,
  p_false=5.22e-04, exact.
- the same name at 0x00598F30: CONTRADICTED.
- `?hidePurchaseScience@@YAXXZ` at 0x00598F30: CONTRADICTED.

So the method's name moves to 0x0049D0A0. The body at 0x00598F30 has no proven
name and takes the address name `?rva00598F30@@YAXXZ`; the pin that called it
`?hidePurchaseScience@@YAXXZ` is removed.

pin-identity-override: ?rva00598F30@@YAXXZ 0x00598F30 caller=0x0003576F the matched ILT entry in Rva00598F30HideSpellStore.cpp jumps to the body by this name; the old ?hidePurchaseScience@@YAXXZ pin is retired as ILT-contradicted
