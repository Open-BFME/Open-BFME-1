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
