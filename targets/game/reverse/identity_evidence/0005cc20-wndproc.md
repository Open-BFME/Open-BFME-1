# WndProc at RVA 0x0005CC20

`?WndProc@@YGJPAUHWND__@@IIJ@Z` in `game/GameEngineDevice/Source/Win32Device/Common/WndProc.cpp`, 1881 bytes, byte-exact.

## Identity (BFME 1 evidence)

- The window initializer `0x0005F2B0` stores ILT `0x0003206A` in `WNDCLASSW::lpfnWndProc`; the ILT jumps here.
- `ret 0x10` with four stack arguments: `LRESULT CALLBACK (HWND, UINT, WPARAM, LPARAM)`.
- The catch handler passes the literal `Uncaught exception in Main::WndProc... probably should not happen\n`.
- `tools/ilt_oracle.py check` confirms the decorated name exactly against the retail thunk table (p_false 4.6e-4); `HWND` as `void *` is contradicted.
- The message switch, its order and the calls agree with `WndProc` in Zero Hour's `GeneralsMD/Code/Main/WinMain.cpp`.

## Extent

`0x0005CC20..0x0005D379`: body, inline `catch (...)` funclet (`0x0005D18D`), the shared return tail (`0x0005D1D2`),
then the jump and index tables of the three switches. The two gen-dump rows inside this range had no prologue and
read the parent frame; they are retired.

## Differences from Zero Hour

- An early out before the `try`: when the debug manager's slot `0x74` returns true, the message goes to the default procedure.
- `IsWindowUnicode` selects `DefWindowProcW` or `DefWindowProcA`.
- `WM_CLOSE` resets and quits the engine unless the game is multiplayer or `GameLogic+0x94` is set.
- `WM_ACTIVATEAPP` resumes the watchdog's timeouts on activation and suppresses them on deactivation.
- No `WM_QUERYENDSESSION` case.

Unproven names stay address-derived: `g_Va012ED23C` and `g_Va012ED24C` have the roles of `ApplicationIsWindowed` and
`gLoadScreenBitmap`; the debug manager's slots keep their offsets.
