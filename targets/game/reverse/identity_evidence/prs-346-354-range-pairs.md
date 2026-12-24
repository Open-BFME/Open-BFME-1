# Attempt files paired with the wrong source over PRs #346-#354, #317 and #335

`tools/name_regression.py` pairs a deleted attempt file with the added source that looks most
like it. Pull request by pull request these files pass. Over the whole range the pairs below
appear, and none is a rename: `functions.csv` records each attempt's address in another file.

- 0x004E8320 was paired with `VictoryConditionsShowEndGame.cpp`. It landed as
  `?grabSinglePlayerInfo@@YAXXZ`
  in `populateSideInfo.cpp`.
