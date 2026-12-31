# CollisionManager implementation placement

WorldBuilder.exe VA 0x012860A0 identifies
`Libraries/Source/collisionmanager/collisionmanager_impl.cpp`.
The BFME 1 EA file evidence maps 30 of the 34 combined entries here,
including UnRegisterObject (0x009A36F0), UpdateSort (0x009A3AD0)
and Update (0x009A4A30). Only UpdateSort already uses the EA name
among these three. Keep the existing ledger identities in this move.

Four entries have structural placement evidence. The existing
0x009A2750 implementation uses the same lists as UpdateSort.
The wrappers at 0x009A2570 and 0x009A2580 pass the implementation
pointer at +0x0C to 0x009A2960 and 0x009A2980. They set the mode at
+0xC068 and request a rebuild at +0xC06C. The table constructor
0x009A2A20 initializes the 0x2B7B buckets used by 0x009A2A50.
These are inferences from the game code, separate from the file records.

BFME2-Rebuild d4b755ce groups the corresponding implementation in
`src/Code/Libraries/Source/collisionmanager/collisionmanager_impl.cpp`.
Open-BFME-2 e2e99959 has the same library path under `Code/` and
the endpoint sort reference at 0x007586F0. The donors support grouping.
Neither donor supplies BFME 1 offsets, pins or new names. GeneralsMD
has no equivalent source unit.

MSVC 7.1 /O2 /Ob1 /MD /EHsc /DNDEBUG with static STLport matches
all 34 entries and the two unrelated functions retained in mixed files.
The direct member call to UpdateSort preserves the original register
sequence. Keeping 0x009A3300 separate preserves 0x009A3630. Combining
them made the compiler hoist the table address out of the loop even
after separating the 0x2C lookup key from the two stored link words.

## Name comparisons across the moved files

The destructor at 0x009A4620 still calls Rva009A36F0Owner::apply (0x009A36F0). BfmeListZT::bfmeFreeZT is a separate definition at 0x009A2B00 from BfmeOneHundredSixtyOne.cpp.

The destructor reads m_child at +4 and passes it to apply. The unrelated list cursor m_bfmeAt at +0xADF4 is still advanced by bfmeFreeZT.

The old contact view padded the first 0xAE10 bytes. The existing BfmeConv597.cpp view has m_bfmeFirst at +0 and m_bfmeGap starting at +4. The merged view retains both and the same m_buckets offset at +0xAE10. The four-byte m_bfmeGap in BfmeListZT is unrelated.
