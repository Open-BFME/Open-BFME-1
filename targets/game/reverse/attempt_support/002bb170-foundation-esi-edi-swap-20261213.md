# 0x002BB170 FoundationAIUpdate move-objects-for-construction: size exact, ESI/EDI swap left

Base: the bank at `targets/game/reverse/attempts/0x002bb170.cpp`,
symbol `?rva002BB170@FoundationAIUpdate@@QAE_NPBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@@Z`,
VC7.1 with stlport, claude-opus-5-5.

Identity: the body names `F:\bfme\Code\gameengine\Source\GameLogic\Object\Update\AIUpdate\FoundationAIUpdate.cpp`
(VA 0x010C73A0) at lines 637/641/649. BFME 2 twin `rva00455C98@FoundationAIUpdate` (1180 B, unconverted) in
`inputs/reference/open-bfme-2` at e2e99959, `Code/GameEngine/Source/GameLogic/Object/Update/FoundationAIUpdate.cpp`. Cousin of the matched `BuildAssistant::moveObjectsForConstruction` (0x001012B0).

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

Inert on the bank (all 48 diffs): declaring `me` at function scope (before or after `them`),
`const Object *me`, `them = NULL` initializer, a second local for the loop result, separate
container local, `!them`, `offset` declared after `me`, `destA, destB` in one declaration,
destPos declared first, `ai` assigned in the condition, distSq through named locals or a cast local,
`self` declared after `them`. shape_search over 12 choices (rel order, variedRadius operand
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

Second round (about 110 further spellings, all measured with probe.py, none below 48 diffs):

- Lever found but unusable: defining `Object *me = self->getObject();` before the
  `isKindOf(WALK_ON_TOP_OF_WALL)` test gives `them` EDI at the loop head like retail (first diff moves
  from +0x125 to +0x235), but the `me` load is hoisted above that call (237 diffs). A declaration-only
  or NULL-initialised `me` there is folded away (48 diffs). So retail's `me` web is longer or more
  interfering, while its load stays inside the arm.
- Not only ESI/EDI: with that lever, the scratch registers in the wall arm and after the join are
  still rotated (retail ecx/edx/eax where ours is eax/ecx/edx): me-position copy +0x332, lea at
  +0x378/+0x3EA/+0x3F6/+0x448, destPos copy +0x411..+0x435. Fixing the swap alone will not reach 0;
  roughly 20-25 of the 48 bytes belong to this rotation.
- Inert (48): all replacements for `volatile self` that still keep `this` in memory (volatile struct
  member, volatile integer, pointer/reference to a volatile copy, static helpers taking it); copies,
  references, arrays, unions and member-function pointers of a non-volatile `this` fold to the
  1259-byte non-volatile layout. Also inert: parameter copies, rel spellings without extra branches,
  ai accessors and scopes, iterator direct-init or named copy, the skip tests as one `||` chain,
  containedBy helpers, Zero Hour nested-if shape, alias copies of them/me, wall-arm block/flag/chain
  spellings, `register`, `const Thing *me`.
- Different global layout (pos=ESI or EDI, them=EDI or ESI, 1241-1248 B, ~920-950 diffs):
  `them->m_team`, a `BfmeWideForwardC *` local, a `const Coord3D *` for me's position, a split
  `obj`/`them` loop variable, `this` kept in a struct whose address escapes. The escaping-struct
  layout loads the me-position copy in retail's ecx/edx/eax order, the only place that order
  appeared.
- flag_sweep (90 variants incl. /O2 /Ox /Ob1 /Ob2 /G5 /G6 /GB): all 48. Permuter: 1206 trials, no gain.

Next: the scratch rotation suggests retail allocates one more temporary before the wall arm than
we do (or materialises values in a different order there); try an extra live temporary in the
random-direction arm or an earlier materialisation of `variedRadius + radius`.
