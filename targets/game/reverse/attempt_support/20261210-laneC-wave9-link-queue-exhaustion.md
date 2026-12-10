# Wave 9 lane C (linking): what is left in the unowned link queue

Third round of wave 9. This lane worked the unowned slice of
`targets/game/reverse/link_queue.csv` (380 rows with no family plus `globals`,
which belongs to another lane) against census `e646f34103`. Four linking
repairs landed; the rest of the slice is stale, blocked on identity, or need
work the census cannot verify from a cold worktree. Read this before spending
a slot on a link row.

## Get the fresh census index first

`build/link_census/link_index.pkl` copied from the parent checkout was the
2026-11-10 census (`90c15cdeca`) and every verdict from it was a month stale:

    mkdir -p build/link_census
    python3 tools/link_check.py fetch-index    # 2026-12-09 at e646f34103

That is the census the queue was published from, so `--census-only` verdicts
match the CSV again. Do this before anything else; without it half the served
rows look broken when they are not.

## The three staleness filters that save the most time

1. `next` does not know a row was already banked. It served `??0Matrix3D`
   (blocked, handoff `000c8dd0-matrix3d-comdat-odr-20261210.md`) again even
   after the row was written up and the claim released.
2. Rows repaired by *today's* commits still look open, because the census is
   from yesterday evening. Cheap filter used here:

        git log --since='2026-12-09 19:08' --name-only --pretty=format: | sort -u

   then drop any row whose file, or whose ledger home for the name, appears
   there. Whole families of rows fall away this way (`?hideWindows`,
   `??0OverallStats`, `?becomingLocalPlayer`, `?setNextOptimized`,
   `?transition@Rva0049E5A0View`, `?PopulateReplayFileListbox`, ...).
3. Most `unresolved` rows in the slice already carry the
   `/alternatename` repair, and the queue still lists them. Check the file
   before reading the row's fault as open:

        grep -c 'alternatename:<name>' <file>

   About 60 of the 71 remaining "unbound" hits are `game/gen_asm/*.asm`,
   which is not editable.

## A live check is useless in a cold worktree

`python3 tools/link_check.py <file>` (no `--census-only`) answers
`LINKED PREVIEW UNKNOWN — selection census stale for [...]` for essentially
every file here, because a cold worktree cannot prove selection. `--refresh`
is the only live verdict and needs the whole tree compiled. So on a fresh
worktree: judge with `--census-only`, and only trust repairs **inside the
judged unit**. Definer-side repairs are unverifiable in this setup.

## Finding an in-unit repair instead of reading 380 rows

For a row name, the census index answers who defines it and what each copy
looks like:

    python3 - <<'PY'
    import pickle
    idx = pickle.load(open('build/link_census/link_index.pkl','rb'))
    n, objs = '??1AICommandParms@@QAE@XZ', idx['objects']
    print([(i, objs[i], d, v) for i, d, v in sorted(idx['comdat'].get(n, []))])
    print([(i, objs[i]) for i in idx['strong'].get(n, [])])
    PY

Object names encode the path (uppercase as `^x`, `/` as `_`, `.obj`), so the
winner can be mapped back to a TU. `verdict` is `retail`, `wrong` or
`unknown`. A row is only fixable from its own file when that file is among
the copies; when the winner is elsewhere the repair is definer-side.

## What landed this round

- `5fba94c298` call the 0x002B2080 base xfer by its ledger name (2 TUs):
  SiegeDockingBehaviorXfer.cpp and BoneFXUpdateXfer.cpp now call
  `?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z` (the body
  `tools/callees.py` names for the 0x000044C1 ILT) instead of
  `UpdateModule::xfer`, so the link stops needing UpdateModule.cpp's
  present-unmatched Zero Hour body. Both files LINK. The same swap does not
  close HijackerUpdate.cpp (its xfer is `present-unmatched`, so there is no
  byte match to protect) or StealthUpdate_xfer.cpp (see below).
- `ad23cace23` bind the BfmeD1081 pathfinder view to its 0x0004A327 ILT.
- `6f5fd596a9` bind the bfmeSinVNB/bfmeCosVNB trig views to Trig.cpp's
  `?Sin@@YAMM@Z` (0x00873910) and `?Cos@@YAMM@Z` (0x00873920).
- `366e7fe688` bind `??1AIDeadState@@UAE@XZ` to its 0x00047B9F ILT.

## Open, with the exact next step

**`?xfer@UpdateModule@@MAEXPAVXfer@@@Z` (queue #13), 2 of 4 files done.** The
identity is an impasse: `re_attempts.log` line 75046 records that
`ilt_oracle` contradicts that spelling and every access variant for the
85-byte body at 0x002B2080, which the ledger carries as
`?handle@Gen002B2080@@QAEXPAVFlagPairTarget@@@Z`. The call-site swap above
sidesteps it per TU without asserting the identity, and three callers already
did it before this lane (FiringTracker, EmotionTrackerUpdate, SlavedUpdate --
their recorded commit hash does not exist in the tree, so treat that entry as
unverified). Do HijackerUpdate.cpp the same way if its body is ever matched.

**`StealthUpdate_xfer.cpp`: DIR32 fails at HEAD.** Not caused by linking
work. The `throw XferException(5, 0)` at line 155 makes the object reference
`__TI1?AVXferException@@`, and 0x011DFE5C is recorded as
`?g_guardTargetTypeThrowInfo@@3HA`, so the gate refuses. The idiom the other
four TUs use (BoneFXUpdateXfer.cpp:80 and :191, SequentialScript_xfer.cpp,
TeamInQueueXfer.cpp, PlayerListXfer.cpp) is `extern int
g_guardTargetTypeThrowInfo;` plus an explicit `_CxxThrowException(&local,
(_ThrowInfo *)&g_guardTargetTypeThrowInfo)`. Adopting it changes the emitted
EH shape, so the 419-byte body has to be re-proven; the dir32 row itself is
another lane's to settle.

**`??1BuddyMessage@@QAE@XZ` (queue #17): fix the winner, not the losers.**
Retail has one 90-byte body at 0x004EA4B0 (eager EH frame, three outlined
member-destructor calls at +0x14/+0x10/+0x08). Our copies:
`peerdefs.obj` (link order 552, `unknown`), `wOLBuddyOverlay.obj` (1262,
`wrong`), `buddy_message_destructor_thunk.obj` (13224, `unknown`),
`populate_old_buddy_messages.obj`, `rva004eded0_buddy_message_notification.obj`
and `bfme_apt_screen_in_game_chat_send.obj` (all digest `fdb47abd0058`). The
COMDAT winner is peerdefs.obj, so editing the judged TU cannot close the row:
bring `PeerDefs.cpp`'s view to the 90-byte shape first. Note that
Rva004EDED0BuddyMessageNotification.cpp's `__forceinline ~BuddyMessage() {}`
does emit an out-of-line copy, and replacing it with `~BuddyMessage() {}`
makes that copy byte-identical to retail's -- that half is done and safe, but
it does not change who wins.

**`??_7PartitionFilter@@6B@`** (queue #14, 132 files, 9,702 B) is the biggest
single lever left and is claimed by another lane; `?isHosting@PeerThreadClass`
and `?getListboxBottomEntry` are claimed too. Do not take them.

**`??1AICommandParms@@QAE@XZ`** (8,435 B, 35 files) needs the shared class
reconciled: 30 TUs emit implicit-destructor COMDATs whose digests are `wrong`
(object.obj `7c2739a64cdd`, most others `e5ff9211da53`), while
`AICommandParmsDtor.cpp` holds the retail body `bf6a933892b6` as a **strong**
definition. Giving the per-TU views the `vector<Coord3D>` at +0x20 should
make every copy retail's, and the strong definition in AICommandParmsDtor.cpp
then needs to stop colliding (make it COMDAT). Check with the index dump
above before and after; that one repair is worth more than any ten single-file
rows.

**AIAttackSquadStateChooseVictim.cpp** carries the same
`?bfmeBusyNW@BfmeCheckerNW@@QAEDXZ` reference as its two siblings and needs
the identical `alternatename` once PartitionFilter's table is settled; with it
applied the busy-check fault disappears and only the PartitionFilter vftable
copies plus `?getMoodMatrixValue@AIUpdateInterface@@QBEIXZ` remain.
