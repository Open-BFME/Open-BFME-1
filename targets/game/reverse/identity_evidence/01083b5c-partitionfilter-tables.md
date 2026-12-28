# The three-slot tables of PartitionFilter and its filter classes

Retail's base table is at VA 0x01083B5C. Slot 0 is the scalar deleting
destructor (0x000C3BB0), slot 1 is __purecall and slot 2 is a four-byte body
that returns -1 (0x000C3BA0). The filter classes override slot 1, and some of
them slot 2.

Earlier work read the slots as Zero Hour's `allow(Object *)` and a
`getPlayerMask()`. BFME spells them `bool Allow(const Object &) const` and
`unsigned int AllowPlayer() const`.

BFME 1 target evidence:
- `tools/ilt_oracle.py` returns CONFIRMED (exact) for every new name in the table
  below, each checked against its own RVA. It contradicts the old spellings.
- The base table is what the matched temporary-filter destructors restore. Its
  slots route through the ILT to the bodies above.
- Access (public or protected) follows the oracle, class by class.

| RVA | was | now |
|---|---|---|
| 0x00161360 | `??_GPartitionFilterPlayer@@MAEPAXI@Z` | `??_GPartitionFilterPlayer@@UAEPAXI@Z` |
| 0x00161390 | `??_GPartitionFilterPlayerAffiliation@@MAEPAXI@Z` | `??_GPartitionFilterPlayerAffiliation@@UAEPAXI@Z` |
| 0x000C3BB0 | `??_GRva000C3BB0Deleting@@UAEPAXI@Z` | `??_GPartitionFilter@@UAEPAXI@Z` |
| 0x002925C0 | `?allow@PartitionFilterFlammable@@UAE_NPAVObject@@@Z` | `?Allow@PartitionFilterFlammable@@UBE_NABVObject@@@Z` |
| 0x001DD460 | `?allow@PartitionFilterIrregularArea@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterIrregularArea@@MBE_NABVObject@@@Z` |
| 0x001DD060 | `?allow@PartitionFilterPlayer@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterPlayer@@MBE_NABVObject@@@Z` |
| 0x001DD140 | `?allow@PartitionFilterPlayerAffiliation@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterPlayerAffiliation@@MBE_NABVObject@@@Z` |
| 0x001DD490 | `?allow@PartitionFilterPolygonTrigger@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterPolygonTrigger@@UBE_NABVObject@@@Z` |
| 0x001DD670 | `?allow@PartitionFilterRejectBehind@@UAE_NPAVObject@@@Z` | `?Allow@PartitionFilterRejectBehind@@UBE_NABVObject@@@Z` |
| 0x001DDA40 | `?allow@PartitionFilterRejectBuildings@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterRejectBuildings@@MBE_NABVObject@@@Z` |
| 0x001DCD10 | `?allow@PartitionFilterRejectByKindOf@@UAE_NPAVObject@@@Z` | `?Allow@PartitionFilterRejectByKindOf@@UBE_NABVObject@@@Z` |
| 0x001DC980 | `?allow@PartitionFilterRelationship@@UAE_NPAVObject@@@Z` | `?Allow@PartitionFilterRelationship@@UBE_NABVObject@@@Z` |
| 0x001DDB10 | `?allow@PartitionFilterRepulsor@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterRepulsor@@MBE_NABVObject@@@Z` |
| 0x001DD770 | `?allow@PartitionFilterThing@@MAE_NPAVObject@@@Z` | `?Allow@PartitionFilterThing@@MBE_NABVObject@@@Z` |
| 0x001DD890 | `?bfmeCheckBMC@BfmeThingBMC492@@QAE_NPAUBfmeOwnerBMC492@@@Z` | `?Allow@PartitionFilterRejectByObjectStatus@@UBE_NABVObject@@@Z` |
| 0x001DC8B0 | `?bfmeGoESB@BfmeThingESB@@QAE_NPAVBfmeObjESA@@@Z` | `?Allow@PartitionFilterSamePlayer@@UBE_NABVObject@@@Z` |
| 0x001DD220 | `?bfmeGoFBC@BfmeThingFBC@@QAE_NPAX@Z` | `?Allow@PartitionFilterValidCommandButtonTarget@@MBE_NABVObject@@@Z` |
| 0x001DCDE0 | `?bfmeIsClear@@YGHPAVBfmeThingBN@@@Z` | `?Allow@PartitionFilterOnMap@@MBE_NABVObject@@@Z` |
| 0x001DD040 | `?bfmeMask@Gen_001DD040@@QBEIXZ` | `?AllowPlayer@PartitionFilterPlayer@@MBEIXZ` |
| 0x001DD8C0 | `?bfmeMatches@Gen_001DD8C0@@QBEHPBVBfmeMaskCP@@@Z` | `?Allow@PartitionFilterUnmannedObject@@MBE_NABVObject@@@Z` |
| 0x001DCDB0 | `?bfmeSameBit@Gen_001DCDB0@@QBEHPBVBfmeThingCP@@@Z` | `?Allow@PartitionFilterSameMapStatus@@MBE_NABVObject@@@Z` |
| 0x001DD2E0 | `?check@Rva001DD2E0Owner@@QAE_NPAVRva001DD2E0Item@@@Z` | `?Allow@PartitionFilterWouldCollide@@UBE_NABVObject@@@Z` |
| 0x000C3BA0 | `?get@Rva000C3BA0@@QAEHXZ` | `?AllowPlayer@PartitionFilter@@UBEIXZ` |
| 0x001DC890 | `?getMask@Rva001DC890Owner@@QBEHXZ` | `?AllowPlayer@PartitionFilterSamePlayer@@UBEIXZ` |
| 0x001DC910 | `?getPlayerMask@PartitionFilterRelationship@@QAEHXZ` | `?AllowPlayer@PartitionFilterRelationship@@UBEIXZ` |
| 0x001DD1B0 | `?matches@BfmeThingD1B@@QAE_NPAUBfmeArgD1B@@@Z` | `?Allow@PartitionFilterGarrisonable@@MBE_NABVObject@@@Z` |
| 0x001DD100 | `?queryMask@Rva001DD100PlayerMaskQuery@@QBEIXZ` | `?AllowPlayer@PartitionFilterPlayerAffiliation@@MBEIXZ` |
| 0x001DCC80 | `?test@Gen_001dcc80@@QBE_NPAVThing@@@Z` | `?Allow@PartitionFilterAcceptByKindOf@@UBE_NABVObject@@@Z` |
| 0x001DD8F0 | `?allow@Rva001DD8F0LineOfSightFilter@@UAE_NPAVObject@@@Z` | `?Allow@PartitionFilterLineOfSight@@UBE_NABVObject@@@Z` |

## Constructor rows removed

Eleven constructor rows were Zero Hour filter constructors placed on bodies that
belong to other classes. 0x00087A50 is StaticNameKey's constructor and
0x0043CD10 installs table 0x010F5738, BlitTransRemapXlat's; both keep their
owners' rows. BFME's filter constructors clear the link pointer at +0x04
first, as the matched 0x000EC770 (PartitionFilterRelationship) does, so these
bodies cannot be theirs. The oracle contradicts all eleven names.

`??0PartitionFilterPossibleToAttack` (0x004C12B0) is contradicted as well, but
no other row covers that body. It stays, now verified from
PartitionFilters_allow_Thunk.cpp, and its identity remains open.

## PartitionFilterSamePlayer: table, constructor and deleting destructor

Table 0x01097144 routes to 0x0016E510, 0x001DC8B0 and 0x001DC890. The last two
are PartitionFilterSamePlayer's matched Allow and AllowPlayer, so the table is
that class's. The matched constructor 0x0016A9F0 installs it. ilt_oracle.py
returns CONFIRMED (exact) for `??0PartitionFilterSamePlayer@@QAE@PBVPlayer@@@Z`
at 0x0016A9F0 (p_false 7.83e-04) and for its scalar deleting destructor at
0x0016E510 (p_false 3.65e-03). The former address-derived class name
`Rva0016A9F0FunctorValueWrapper` is retired in all ten units that spelled it.
