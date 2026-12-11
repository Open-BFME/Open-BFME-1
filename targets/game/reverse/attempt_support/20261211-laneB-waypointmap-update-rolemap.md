# 0x00454EF0 `WaypointMap::update`: the residue decoded to callee-saved roles

2026-12-11, model=deepseek-v4-1-flash-1017, lane `build/dispatch100/wave10/laneB-lifts.md`.
Bank: `targets/game/reverse/attempts/0x00454ef0.cpp`. Re-probed this session: 366/366 B,
22 relocs, 50 non-relocation bytes, shape 0.992, 2 structural, first diff +0x20.

Earlier verdicts called this "this/zero/iterator register coloring". Decoding both
images names the roles exactly, which is what the next seat needs:

| register | retail | ours |
|---|---|---|
| EBX | `this` (`mov ebx,ecx` at +0x25) | the zero constant (`xor ebx,ebx` at +0x20) |
| ESI | first-lookup iterator (`mov esi,eax` at +0x98) | `this` (`mov esi,ecx` at +0x25) |
| EDI | the zero constant, live +0x21..+0x79 | first-lookup iterator |
| EBP | first-lookup map cache (`mov ebp,[0x12f1588]` at +0x82, dead after +0x8A) | absent (the first lookup goes through the global) |

So the wall is the **entry-block allocation order**: retail claims EBX for `this`
first and only then materialises the shared zero in EDI; ours materialises the
zero first, takes EBX for it, and pushes `this` to ESI. Everything from +0x33 on
is the same instruction sequence under that permutation, and the loop is right:
retail reloads the map global twice inside it (`mov ecx,[0x12f1588]` at +0xE5 and
+0xF8), so the bank's non-caching `for` body is the correct source shape.

Measured this session (new): hoisting the map cache above the null test
(`WaypointMap *firstWaypoints = m_waypoints; if (!firstWaypoints) ...`, one local
for the whole body) is 361 B / 263 diffs from +0x0E -- it moves the global load
after the `fs:[0]` store and loses the iterator web. It is not a fix.

Still open, and the only thing that would move it: a spelling that makes the
entry block allocate `this` before the shared zero. The 0.992-shape bank stays as
the base for that experiment.
