# 0x00741360 W3DView::moveCameraOrLocatorAlongSplinePath (545 B): donor structure and field map

Lane C, 2026-12-07. Bank: `targets/game/reverse/attempts/0x00741360.cpp` (the
494-byte / 0.72-shape draft). Not landed: no byte progress in this session; the
value of the session is that the BFME 2 donor body has been read for the first
time for this row (no earlier attempt record mentions the donor) and every retail
field is now mapped.

## Identity and boundary

- Row `?d_00741360@@YAXXZ`, gen dump, 545 B, ends `ret 8` at +0x21E followed by
  int3. Two stack arguments, so `(Int milliseconds, Bool locator)`: retail reads
  the flag as a byte at `[esp+0x1c]` after `push ebx`.
- Identity is already argued in the log: `updateCameraMovements` callers reach it
  twice, and the donor below reproduces the same two call sites (`slot28`).

## Donor body

`inputs/reference/bfme2-rebuild` @ `910e3752`,
`src/Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DView.cpp:1911`,
`?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` (529 B) — a *printed*
body, one of only nine in the anonymous pool:

```
W3DViewMotionState *info = locator ? &m_motionStateB : &m_motionStateA;
if (!info->enabled) return;
Real oldTime = (Real)info->elapsedTimeMilliseconds;
info->elapsedTimeMilliseconds += milliseconds;
if (TheWritableGlobalData->m_disableCameraMovements) {
    if (info->elapsedTimeMilliseconds > info->totalTimeMilliseconds)
        m_freezeTimeForCameraMovement = false;
    return;
}
if (info->elapsedTimeMilliseconds > info->totalTimeMilliseconds) {
    if (!locator && !info->m_finished)
        slot28(info->m_nodes[info->m_nodes.size() - 2].waypoint.id);
    m_freezeTimeForCameraMovement = false;
    Coord3D pos = info->m_nodes[info->m_nodes.size() - 2].waypoint.position;
    if (locator) m_unk0x244C = pos;
    else { m_pos = pos;
           expandConstraint(m_cameraConstraint.lo.x, m_cameraConstraint.hi.x, pos.x);
           expandConstraint(m_cameraConstraint.lo.y, m_cameraConstraint.hi.y, pos.y); }
    if (!info->m_finished) info->m_finished = true;
    info->elapsedTimeMilliseconds -= milliseconds;
    oldTime = (Real)info->elapsedTimeMilliseconds;
}
const Real invTotalTime = 1.0f / info->totalTimeMilliseconds;
Real deltaTime = info->ease(info->elapsedTimeMilliseconds * invTotalTime)
               - info->ease(oldTime * invTotalTime);
info->distance += deltaTime * info->m_totalDistance;
if (info->m_waiting) {
    info->distance = 0.0f;
    if (info->elapsedTimeMilliseconds > info->waitMilliseconds) {
        info->m_waiting = false; info->elapsedTimeMilliseconds = 0; }
}
if (!info->m_finished) TheSplineService->rva00311974(info, !locator, 0);
if (locator) m_unk0x244C = info->m_position;
else m_pos = info->m_position;
```

## Retail field map (BFME 1, measured from the 545 bytes)

`W3DView` (`this` in EDI; vtable at +0):

| offset | field |
| --- | --- |
| +0x0C | `m_pos` (Coord3D, written as three dwords) |
| +0x22F4 | `m_motionStateA` |
| +0x2358 | `m_motionStateB` (0x64 after A, so the state is 0x64 bytes here) |
| +0x23C0 | `m_freezeTimeForCameraMovement` (byte, set to 0 twice) |
| +0x23FC / +0x2400 | camera constraint `lo.x` / `hi.x` (expandConstraint args) |
| +0x2404 / +0x2408 | `lo.y` / `hi.y` |
| +0x243C | `m_unk0x244C` (Coord3D, the locator path) |
| vtable +0x6C | slot 27, called with one stack argument (donor `slot28`) |

`W3DViewMotionState`:

| offset | field |
| --- | --- |
| +0x04 | `totalTimeMilliseconds` (int) |
| +0x08 | `elapsedTimeMilliseconds` (int) |
| +0x0C | `waitMilliseconds` (int) |
| +0x10 | `ease` (object; `ecx = &info->ease`, called twice, returns Real) |
| +0x18 | `distance` (Real, `+= delta * totalDistance`, zeroed on wait) |
| +0x24 | `enabled` (byte, the early-out) |
| +0x2C / +0x30 | `m_nodes` vector begin / end; element stride 0xB8 (`imul eax,0xB8`; the size divide is the signed `/0xb8` magic `0xB21642C9` + `sar 7` + sign fold) |
| +0x38 | `m_totalDistance` (Real) |
| +0x45 | `m_finished` (byte) |
| +0x46 | `m_waiting` (byte) |
| +0x48 | `m_position` (Coord3D; the tail copies it to `this+0x243C` or `this+0x0C`) |

Node indexing is the awkward part of the retail shape: the last node is reached
as `count - 1` (`imul 0xB8`, then `[eax + begin - 0xBC]`, i.e. element `count-2`
plus 0x... ), and a second expression builds `[eax + begin - 0xCC]` for the
`waypoint.position` copy. Scalar locals live at `[esp+0x14/0x18/0x1C]`
(position copy) and `[esp+0x24/0x28/0x2c]` (reciprocal and eased times), which is
what the 0x10-byte `sub esp` frame holds alongside `ebx/esi/edi/ebp`.

## Where the previous draft stopped

The 494-byte draft is 51 bytes short with the first divergence at +0x0A (retail
saves `this` in EDI, ours in EBP). With the donor in hand the two structural
things that draft guessed are now fixed: the two `expandConstraint` calls take
`(&lo, hiValue, posComponent)` — note the *hi* member is passed **by value**,
the lo by pointer — and the final tail re-copies `info->m_position`, it does not
reuse the `pos` local. Also `Bool` is a one-byte type that must reach the
function as a 4-byte stack slot but be read as a byte.

Next step: write the body into the W3DView TU from this donor text with the
offsets above, `m_pos`/`m_unk0x244C` as `Coord3D` and `ease` as a member object
called through `ecx`, then work the two `imul/divide` node expressions.
