# 0x005847F0: a BannerUI method without a recorded name

The bank draft `targets/game/reverse/attempts/0x005847f0.cpp` and the pin used
by the guarded call at 0x0050D3B0 called the body
`?handle@Gen005847F0@@QAEXXZ`. The landed row is `?rva005847F0@BannerUI@@QAEXXZ`.

- The class: 0x0050D3B0 tests the global at 0x012F4B70 and calls the body on it.
  That global is the ledgered `?TheBannerUI@@3PAVBannerUI@@A` (data_rows.csv).
  The body then calls 0x00584330 on its own `this`, which is the matched
  `?rva00584330@BannerUI@@QAEHH@Z`, and writes the field at +0x40 that the
  matched constructor `??0BannerUI@@QAE@XZ` (0x005849A0) sets to -1.
- The member: `handle` was a placeholder of the guarded-call family, shared by
  every callee in that file. `python3 tools/ilt_oracle.py check
  '?handle@Gen005847F0@@QAEXXZ' 0x005847F0` answers CONTRADICTED (p_false
  1.44e-03), and so do `init`, `reset`, `update`, `refresh` and `clear` on
  BannerUI. No export, string or matched caller names it, so the row keeps the
  address, like its neighbours 0x005841D0 and 0x00584330.
