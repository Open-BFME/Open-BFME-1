# 0x0062E8B0 is noPatchBeforeOnlineCallback

`?rva0062E8B0ResetOnlineDownload@@YAXXZ` was an address-derived name. The body
at 0x0062E8B0 (50 bytes) is Zero Hour's `?noPatchBeforeOnlineCallback@@YAXXZ`
(`GameNetwork/GameSpy/MainMenuUtils.cpp`).

- Caller: 0x0062EA60 is Zero Hour's `startOnline`. It passes 0x0062E8B0 as the
  only callback of the two `MessageBoxOk` boxes (`GUI:CannotConnectToServserv`,
  `GUI:MustHaveAdminRights`) and as the second callback of the
  `MessageBoxOkCancel` and `MessageBoxYesNo` boxes (`GUI:MustPatchForOnline`,
  `GUI:CanPatchForOnline`). Zero Hour passes `noPatchBeforeOnlineCallback` in
  exactly those four places.
- Body: it clears `queuedDownloads`, tests `mustDownloadPatch` and
  `cantConnectBeforeOnline`, and either returns to the main menu or tail-calls
  0x0062EA60. Zero Hour's body does the same, in the same order.
