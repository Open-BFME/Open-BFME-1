# 0x0062CCE0 `populateBuddyGames`: the preferred bank is not this body

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x0062cce0.cpp`.

Measured this session: ours 463 / retail 551 (**88 bytes short**), 22 relocs,
313 non-relocation bytes from +0x17, frame `sub esp,0x38` against retail's `0x3C`,
and the zero register is EBX where retail uses EBP.

That is not a colouring residue. The bank's own header records the older archive
reproducing 549/551 with 108 diffs, so the current preferred stash is the *worse*
artefact and the archive at
`attempt_history/0x0062cce0/9cf30c27...` is the body to resume from, not this
file. Recorded so the next seat does not spend a session on the 463-byte form.
