# 0x002BB170 FoundationAIUpdate move-objects-for-construction: size exact, ESI/EDI swap left

Base: the bank at `targets/game/reverse/attempts/0x002bb170.cpp` (this session's N1_vol),
symbol `?rva002BB170@FoundationAIUpdate@@QAE_NPBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@@Z`,
VC7.1 with stlport, s1213 (claude-opus-5-5).

Identity: the body names `F:\bfme\Code\gameengine\Source\GameLogic\Object\Update\AIUpdate\FoundationAIUpdate.cpp`
(VA 0x010C73A0) at lines 637/641/649. BFME 2 twin `rva00455C98@FoundationAIUpdate` (1180 B,
unconverted). Cousin of the matched `BuildAssistant::moveObjectsForConstruction` (0x001012B0).

Measured (tools/probe.py, size 1261):

- first draft: 1234 B, 990 diffs, shape 0.969.
- `Object *me = getObject()` in the WALK_ON_TOP_OF_WALL arm, `getTeam()` inline: 1247 B, 921 diffs, shape 0.989.
- iterator `next()` as `return (m_mpo->m_cursor++)->m_object;`: 1259 B, 842 diffs (pos goes to EBP,
  loop-alignment pad appears, but `this` takes EDI and is spilled late).
- plus `FoundationAIUpdate * volatile self = this;` as first statement, `self->` on the
  isRemovable call and on getObject: **1261 B, 48 diffs from +0x125, shape 0.997, 2 structural**.

Left: retail keeps `them` in EDI and `me` (getObject result) in ESI; ours swaps them. The swap
cascades into the scratch registers of the destPos copy and moves one `fstp [esp+0x20]` before the
second `lea` of the distSq compare (+0x3F6). Without the swap the rest is identical.

Inert on the N1_vol base (all 48 diffs): declaring `me` at function scope (before or after `them`),
`const Object *me`, `them = NULL` initializer, a second local for the loop result, separate
container local, `!them`, `offset` declared after `me`, `destA, destB` in one declaration,
destPos declared first, `ai` assigned in the condition, distSq through named locals or a cast local,
`self` declared after `them`. shape_search over 12 choices (choices3: rel order, variedRadius operand
order, Vector3 literals, offset scaling spellings, me casts, `if (!blocks) cmd`) found nothing in 121
trials. Worse: `self->getObject()` twice (reloads, 1243 B), `for (Object *them = ...)` (1291 B),
ternary destPos (1251 B), dropping volatile (842+ diffs), `self` declared after `radius` (222 diffs).

Pins needed before landing:

- `isRemovableForConstruction` call: ILT 0x0000BB9F -> 0x002BA9C0. That body is ledgered as
  `?dup_002ba9c0@@YAXXZ`, a gen-alias of `BuildAssistant::isRemovableForConstruction`, although it sits
  in the FoundationAIUpdate address range and retail calls it with the FoundationAIUpdate `this`.
  A placeholder spelling its own address (`rva002BA9C0@FoundationAIUpdate`) passes pin_consistency.
- `Coord3D::Sub`: 0x000C3D40 is matched as `?Sub@Coord3D@@QAEAAV1@ABUCoord3DBase@@@Z` (class);
  declare Coord3D as a class in this TU (then the symbol reads `PBVCoord3D`) instead of adding a
  struct spelling.

Next: find what makes retail hand ESI to the short-lived `me` (maybe the twin's statement order in
the WALK_ON_TOP_OF_WALL arm, or a helper that returns the offset) without touching the rest.
