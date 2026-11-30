# Data-row lane: three traps that cost a batch an hour

Measured 2026-12-01 by squad8 while landing 98 `dir32_addresses.csv` scalar
names as data rows (10 commits, `?TheBfmeSetupGlobal007E94A0@@3HA` through
`?g_bfmeFifthEB@@3HA`). The datum work itself is mechanical; these three
workflow traps are what actually burn the time.

## 1. A dirty tree makes every push a silent non-fast-forward

`git pull --rebase origin master` refuses with

```
error: cannot pull with rebase: You have unstaged changes.
```

and the following `git push` then runs the whole pre-push verification (2-3
minutes on a heavy TU) only to be rejected as "not a fast-forward". From the
outside it looks like a race with the other nine workers; it is not. Check
`git status -sb` for `[ahead N, behind M]` before blaming the race — `ahead`
alone means the rebase never ran.

`tools/add_data_match.py` writes **two** files, not one: `data_rows.csv` and,
for any address-spelled global (`g_Va012BB1D8`), an `allow=` token in
`targets/game/reverse/hatch_baseline.tsv`. Stage both, or the next pull is
blocked.

## 2. `hatch_baseline.tsv` needs a `Verifier-Change:` trailer

Staging the baseline is a protected-path change and `commit-msg` refuses it:

```
commit-msg: this commit changes verifier code or a baseline without saying so:
add a `Verifier-Change: <what changed and why>` line to the commit message.
```

Add the line (one per commit) describing the admission, for example:
`Verifier-Change: hatch_baseline.tsv takes the address-global allowances
add_data_match admitted for the six verified SmallLeafBodies byte rows; no
line is added or removed, only their allow= tokens.`

## 3. Heavy TUs push slowly; wait for a quiet master

`dxwrapper.cpp` costs about 2:45 in the pre-push hook (123 rows, 446 DIR32
references). Master moves every 1-3 minutes under ten workers, so a push of
that commit loses most races. Three commits of small TUs push in about 1:05
and land on the first or second try. Practices that worked:

* park the expensive commit as a tag (`git tag s8-dxwrapper <sha>`,
  `git rebase --onto <sha>^ <sha>`), land the cheap batches first, then
  `git cherry-pick` the tag back and push it alone;
* before pushing, poll `git ls-remote origin master` every 10 s and start the
  pull+push only after the sha has not changed for 20-30 s.

## Levers that work on the datum itself

* Zero-filled cells: `int x = 0;` in the TU that already declares it extern.
  The tool reports `zero-filled N B` and needs nothing else.
* Non-zero literals land exactly as written: `-0.01f` (0xBC23D70A),
  `(char)0x94`, `7`/`2`/`5`, and `(NameKeyType)0` for an enum global that
  retail mangles `@@3HA` (the enum's forced 32-bit type mangles as `H`).
* An `int` and an `unsigned __int64` recorded at the *same* VA
  (`?g_bfmeT0DYB@@3HA` / `?g_bfmeStartDYB@@3_KA`, 0x012ED8A0) cannot both be
  defined; leave both extern.
* Comma-list externs (`extern int a, b, c;`) must be split by hand — a
  single-name rewrite helper reports `MISS` rather than guess.
* Trailing comments on the declaration (`extern int x;   // 'open'`) defeat a
  line-anchored rewrite; the typedef may also mismatch the mangling.

Re-check ownership immediately before each batch: 71 candidates in
`BfmeOneHundredTwentySeven.cpp` that were free at 09:30 were all owned by
another worker by 11:05.
