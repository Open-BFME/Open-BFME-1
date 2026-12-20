# Link queue #30: ??_7?$DynamicVectorClass@PAVVertexMaterialClass@@@@6B@

Census bf1a878182. Two COMDAT emitters, same digest b91e8deb677b, both `wrong`: WW3D2/matinfo.cpp (kept) and WW3D2/MeshLoadContextLifecycle.cpp. Queue files: MaterialInfoClassCtor.cpp and MaterialInfoCopyCtor.cpp (they store the vptr).

Retail table at VA 0x0113C614 (dir32_addresses.csv), slots read from the retail image (RVA = VA - 0x400000):

| slot | retail target | ledger row at that address |
| --- | --- | --- |
| 0 | 0x009305B0 | ??_G?$VectorClass@VShaderClass@@@@UAEPAXI@Z (VectorShaderDeletingDestructor.cpp) |
| 1 | 0x0092F6B0 | ??8?$VectorClass@PAVRenderObjClass@@@@UBE_NABV0@@Z (agg_def.cpp) |
| 2 | 0x00930290 | ?Resize@?$DynamicVectorClass@PAVPrototypeLoaderClass@@@@... (assetmgr.cpp) |
| 3 | 0x00930240 | ?Clear@?$DynamicVectorClass@PAVPrototypeClass@@@@UAEXXZ (assetmgr.cpp) |
| 4 | 0x00930210 | ?ID@?$DynamicVectorClass@PAVPrototypeLoaderClass@@@@... (assetmgr.cpp) |
| 5 | 0x00930270 | ?dup_00930270 (object-symbol ?ID@?$VectorClass@PAVRender2DClass@@@@...) |

Every slot points at another instantiation's body: retail folded byte-identical template bodies. Our table's slots name the VertexMaterialClass* instantiation, whose ledger rows sit elsewhere (Clear 0x0094E4F0 and ID 0x0093D7E0 in matinfo.cpp, Resize 0x00974500 in ode.cpp), so the relocations judge `wrong`.

No source-only repair: the slot names come from the class template. Options: an identity review of the pointer-vector instantiation rows (if 0x0094E4F0 etc. are really other T's, the VertexMaterialClass* names may belong at the folded addresses), or a ledger rule for ICF-folded vftable slots. Same family as the #208/#211/#221/#222-#224 vftable-slot handoffs (2026-12-15).
