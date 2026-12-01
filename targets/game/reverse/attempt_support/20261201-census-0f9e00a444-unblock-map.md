# What the 2026-11-30 census (0f9e00a444) unblocks, and what it confirms dead

Evidence task, recorded 2026-12-01 by squad34 (`model=deepseek-v4-1-flash`).
Inputs: `targets/game/reverse/link_status.csv` at `befaad49dd` (2026-11-21, the
last file-level census before the fresh one) and at `67b665e029` (2026-11-30),
`link_queue.csv` at `0f9e00a444`, `re_attempts.log`, and the published index
`build/link_census/link_index.pkl` (`link_check.py fetch-index`) which now
judges per-file answers instead of answering UNKNOWN.

## Root cause of yesterday's "LINKED PREVIEW UNKNOWN" wall (not a code problem)

The 2026-11-29 census (`ee93a1fcd1`) committed **only** `link_queue.csv` and
`link_census_history.csv`: 2 files, no `link_status.csv`, no index. So every
per-file verdict that wave read was the 2026-11-21 status file — nine days
stale, and unrelated to the queue it was ranking against. The 2026-11-30 census
(`67b665e029`) refreshed 2,099 status lines **and** published an index, which is
why `link_check.py <file>` now gives real per-file answers. Future waves: check
`git show --stat <census-commit>` for `link_status.csv` before trusting a "no
verdict" as a blocked row.

## File-level delta, 11-21 → 11-30

| | 11-21 | 11-30 |
|---|---|---|
| files tracked | 22,599 | 22,586 (12 new, 25 dropped) |
| linked | 15,686 | **15,817** |
| not linked | 6,913 | 6,769 |
| no→yes (unblocked) | — | **160** |
| yes→no (regressions) | — | **10** |
| unresolved / duplicates / comdat losers / wrong-selected | 93,168 / 4,228 / 17,197 / 14,995 | 92,019 / 4,130 / 16,839 / 14,939 |
| addresses / alias_target / alias_unknown | 676 / 3 / 27 | **676 / 3 / 27 (unchanged)** |

Of the 6,769 files still blocked, 826 have *fewer* blockers than on 11-21, 42
have more, and 5,884 are unchanged. So the 160 unblocks are real repairs that
landed, not census noise — and three blocker families did not move at all in
nine days: hard-coded `addresses`, `alias_target`, `alias_unknown`. Treat those
as *confirmed dead ends for source-level repair* until the ledger changes.

The ten regressions (each is a *newly added* or newly emitted blocker, worth a
look by whoever owns the unit):

```
Bfme5FiftySix.cpp                    duplicates 0->5
Bfme5SixtyTwo.cpp                    wrong_selected 0->1
Common/System/XferKindOf.cpp         duplicates 0->1, wrong_selected 0->1
GUI/AptMainMenuExitGame.cpp          wrong_selected 0->1
AI/AIAttackAreaStateCtorThunk.cpp    comdat 0->1, wrong_selected 0->1
AI/AIAttackSquadStateCtorThunk.cpp   comdat 0->1, wrong_selected 0->1
AI/AITunnelNetworkGuardStateCtorThunk.cpp comdat 0->1, wrong_selected 0->1
ScriptEngine.cpp                     duplicates 0->1
ScriptEngine/ScriptEngineEvaluateConditions.cpp duplicates 0->1
WW3D2/Rva00933810StencilReset.cpp    duplicates 0->5
```

## Re-judged deferrals: 48 rows whose evidence cited a stale/unknown census

Method: every `re_attempts.log` row with status `blocked`/`partial`/`attempted`
whose evidence mentions a stale or unknown census, resolved to its source file
(functions.csv row, else `census-source=`), then looked up in the fresh
`link_status.csv`. Verdicts:

**Unblocked — 19 rows now sit in files the fresh census reports LINKED** (the
last waves' repairs did land; nothing more to do):

```
PSRequestCopyCtor, GadgetStaticTextSetText, collisionmanager_impl,
Q3UnguardedLinearInsert009CCE50, W3DBridgeLoad, ScriptConditionsCastleObjectTypes,
BigPairMemberDtors, Rva003A1080Setup, AITNGuardIdleStateOnEnter,
Rva00784A70Cleanup, GameWindowManager_winCreateLayout_Thunk, MaterialRemapper,
W3DShadowTextureDestructor, AIWanderInPlaceStateCtorThunk,
AIMoveAndEvacuateStateCtorThunk, AIMoveAndTightenStateCtorThunk,
AIGuardRetaliateStateCtorThunk, AIMoveAndDeleteStateCtorThunk, AIWaitStateCtorThunk
```

**Still blocked — 25 rows**, with the fresh blocker mix. The ones one row away
(single blocker of one kind) are the cheapest next picks:

| fresh blockers (u/d/c/s/a) | representative row | file |
|---|---|---|
| 0/1/0/1/0 | `?getCharAt@UnicodeString@@QBEGH@XZ` | string/StringBase.cpp |
| 0/1/0/1/0 | `?isEmpty@AsciiString@@QBE_NXZ` | string/StringBase.cpp |
| 0/1/0/1/0 | `?teamAboutToBeDeleted@PlayerList@@QAEXPAVTeam@@@Z` | RTS/PlayerListUpdate.cpp |
| 0/0/0/1/0 | `??_EPathfindCell@@QAEPAXI@Z` | AI/PathfindCellVectorDtor.cpp |
| 0/0/0/1/0 | `??1Rva8CB6D0Derived@@UAE@XZ` | WWLib/Rva8CB6D0DerivedDtor.cpp |
| 0/0/1/0/0 | `?findBridge@TerrainRoadCollection@@…` | Terrain/TerrainRoads_find.cpp |
| 0/0/2/2/0 | `?aiMoveToPosition@AICommandInterface@@…` | AI/AICommandInterfaceMovementOrders.cpp |
| 1/0/0/0/0 | `??0Rva008B4630@@QAE@PAVRva008B4630Callback@@@Z` | Common/Rva008B4630Ctor.cpp |
| 2/0/0/0/0 | `?bfmeMakeEVB@@YA?AUBfmeResultEVB@@PBD@Z` | BfmeConv1993.cpp |
| 3/0/0/0/0 | `?onRemoving@OpenContain@@UAEXPAVObject@@@Z` | Contain/OpenContainOnRemoving.cpp |
| 6/5/11/9/2 | `??0AIUpdateInterface@@QAE@PAVThing@@…` | AIUpdateInterfaceCtorThunk.cpp |

**Unusable records — 4**: their `rva` field is not an RVA at all
(`0xF2CF9751`, `0xFC283146`, `0xFC15D078`, `0xFFB1E56B`), so no verdict can be
attached; they should be re-recorded by `re_log.py` if the attempt matters.

## Family finding: the AI state ctor-thunk cluster is per-class, not shared

Eight `AI*StateCtorThunk.cpp` files each show `comdat` **and** `selected` on
their *own* state destructor — e.g. `AIAttackAreaStateCtorThunk.cpp`:
`comdat ??1AIAttackAreaState@@UAE@XZ (retail: not retail's body)` + `selected`.
One `--census-only` run (≈33 s) names the class, so they are **not** one shared
repair: each state dtor is emitted twice (its own `*StateDtor` TU and the
ctor-thunk TU) and the wrong copy wins. Resolution order is per class, one
commit each, and the `??1*` body already matched in the dedicated dtor TU is the
one to keep — remove or neutralise the ctor-thunk TU's emitter.

## Row 5 `??_7PartitionFilter@@6B@` is *not* unblocked

Separate bank: `attempt_support/partitionfilter-vftable-126-emitters.md`. 126
emitters, zero retail-true copies; needs a single canonical class declaration
plus two slot pins, and `selected` keys on the link-order first definer, so it
cannot be fixed from the four queue files.
