# 0x00741360 W3DView::moveCameraOrLocatorAlongSplinePath: exact, blocked by a stale pin

Wave 53, rebuild-corps lane, 2026-12-10, claude-opus-5-5.

## State

- Body EXACT modulo relocations, 545/545 B, both as a standalone bank
  (`targets/game/reverse/attempts/0x00741360.cpp`) and inside its home unit
  `game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewSetupWaypointPathBfme.cpp`,
  where `setupWaypointPath` (0x00740F60) stays exact. `add_match.py
  --replace-rva 0x00741360` verified the row (Functions OK 2/2, DIR32 OK).
- Name `?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z`:
  `tools/ilt_oracle.py check` CONFIRMED (exact). Identity, layout and the
  three compiler levers: `targets/game/reverse/identity_evidence/00741360-w3dview-spline-step.md`.
- Landing patch for both units (body + caller spelling):
  `targets/game/reverse/attempt_support/20261210-00741360-spline-step-landing.patch`.

## Blocker (pre-commit, recorded as `false-reject pin-delta`)

`symbols.csv` pins `?moveAlongWaypointPath@W3DView@@AAEXH_N@Z` at
0x00741360 (note: "address-derived BFME W3DView path helper with mode").
That Zero Hour-derived spelling is CONTRADICTED by `ilt_oracle.py`
(outside every window of slots 60598:37897-37922), and so are its QAE/IAE
forms and `?rva00741360@W3DView@@AAEXH_N@Z`.

- Committing the row under the pinned name: `ilt_guard` refuses it
  (contradicted).
- Committing it under the confirmed name: `pin_consistency.py --delta`
  refuses `row-on-other-identity` (the body already carries the pin's
  name). The machine override (`pin-identity-override:` with `caller=`)
  needs a direct E8/E9 call to 0x00741360; retail reaches it only through
  ILT 0x0004AF93, so no override can verify.
- `ilt_repair.py` would rename the pin (the oracle confirms the new name and
  contradicts the old), but it refuses pins whose words appear in sources,
  and `moveAlongWaypointPath` and `W3DView` do (the one-argument overload).

The pin is the only obstacle. Fix it through a sanctioned tool or a
maintainer decision; no source change is needed.

## Landing once the pin is renamed

1. `git apply targets/game/reverse/attempt_support/20261210-00741360-spline-step-landing.patch`
   (adds the body to W3DViewSetupWaypointPathBfme.cpp and renames the call
   in W3DViewUpdateCameraMovementsBfme.cpp; that unit's bytes do not change).
2. `python3 tools/add_match.py '?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z' 0x00741360 545 game/GameEngineDevice/Source/W3DDevice/GameClient/W3DViewSetupWaypointPathBfme.cpp --replace-rva 0x00741360 --model MODEL`
3. Measured on 2026-12-10: W3DViewSetupWaypointPathBfme.cpp keeps its
   census preview (`LINKED 598 -> 598`, no unresolved name added);
   W3DViewUpdateCameraMovementsBfme.cpp loses its unresolved
   `?moveAlongWaypointPath@W3DView@@AAEXH_N@Z` and keeps one `selected`
   finding on the one-argument overload.
