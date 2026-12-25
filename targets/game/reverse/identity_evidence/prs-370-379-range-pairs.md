# Attempt files paired with the wrong source over PRs #370-#379

`tools/name_regression.py` pairs a deleted attempt file with the added source that looks most
like it. Pull request by pull request these files pass. Over the whole range the pairs below
appear, and none is a rename: `functions.csv` records each attempt's address in another file.

- 0x004175F0 was paired with `Rva0023CAA0MemberCheck.cpp`. It landed as
  `?rva004175F0AmbientInfo@Drawable@@QAE?AVAudioEventInfoRef@@W4BodyDamageType@@@Z`
  in `Rva0041ABE0ReplaceResource.cpp`.
- 0x006B9500 was paired with `MilesAudioManagerPlayAudioEvent.cpp`. It landed as
  `?rva006B9500@AudioManager@@QAEIPBVAudioEventRTS@@HHH@Z`
  in `Rva006B9320RequestDispatch.cpp`.

## 0x006B9500 and MilesAudioManagerRva006B9500.cpp

The deleted draft of 0x006B9500 and the new file hold the same function, but the
name pairs git derives are not renames:

- The draft's `AudioManagerMutex` is `ScopedMutex` in the new file.
  `Gen_000874E0` is the view that calls the matched body 0x000874E0.
- `Rva006B9320Owner` is the receiver of the pick-any copy of 0x006B9320, a second
  function the draft did not contain. It replaces none of `AudioManagerMutex`,
  `AudioTimeMap`, `PendingRequestHandle` or `PendingRequestRecord`.

## DrawableRva004175F0AmbientInfo.cpp and W3DTerrainBackgroundRva007282A0.cpp

Over the range with PR #381, git pairs the deleted source of 0x004175F0 with the new
source of 0x007282A0. `functions.csv` records 0x004175F0 in `Rva0041ABE0ReplaceResource.cpp`
under the name given above. The new file holds
`?rva007282A0@W3DTerrainBackground@@IAEXHHHM@Z`, an unrelated terrain function. The reported
old name is the keyword `if`.
