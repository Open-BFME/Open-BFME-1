# Link queue #7: `??_7PartitionFilter@@6B@` COMDAT losers (blocked)

Retail table: VA 0x01083B5C, 12 bytes, three slots (symbols.csv row 10901):

- slot 0: ILT `?j_00043cb6` -> scalar deleting destructor 0x000C3BB0
  (`??_GRva000C3BB0Deleting@@UAEPAXI@Z`, ScalarDeletingDestructors.cpp)
- slot 1: `__purecall` (allow)
- slot 2: ILT `?j_0003b9e4` -> 4-byte getPlayerMask leaf 0x000C3BA0
  (`?get@Rva000C3BA0@@QAEHXZ`, RvaTinyOpaqueAccessors.cpp)

Census bf1a878182 (link_index.pkl, `comdat` table): 125 objects emit a
`??_7PartitionFilter@@6B@` COMDAT, in 10 distinct bodies. 23 copies have the
verdict `wrong`, 102 `unknown`, none `retail`. The link keeps the copy from
GameLogic/Object/Object.obj (digest 748ee807ebf1, `wrong`). Every copy comes from a
C++ class view whose slots name `??_GPartitionFilter` / getPlayerMask members, not
the ILT thunks retail's table holds, so no emitter's bytes and relocations can equal
retail's. The five queued files (BezierProjectileBehavior_update,
TransitionDamageFXRubbleNeighbors, PartitionFilterRejectByKindOfDestructor,
PartitionFilterFlammableDestructor, QueueProductionExitUpdateQueryRallyOverride) are
only the ones whose other blockers are already clear.

A real repair is a family sweep, not a one-file fix:

1. define the datum once (add_data_match.py, `extern "C" const void *
   __identifier("??_7PartitionFilter@@6B@")[] = { &j_00043cb6, &_purecall,
   &j_0003b9e4 }`, the AIAttackApproachTargetState pattern f89482fe76), and
2. stop all 125 emitters from emitting a COMDAT copy (a strong definition next to
   COMDAT copies does not link), e.g. by storing the table through
   `__identifier` as PartitionFilterFlammableDestructor.cpp and ece821b0f4 already
   do, re-verifying every touched TU's rows.

Not attempted here; recorded so the next agent does not rediscover the census
picture.
