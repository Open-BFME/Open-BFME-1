# 0x001B63B0 is ??_GLocomotor@@UAEPAXI@Z

BFME 1 target evidence:
- Vtable 0x0109DEF0 (installed by the matched Locomotor constructor
  0x001B60E0 in LocomotorConstructor.cpp) slot 0 routes through ILT 0x0003AFDF
  to this 30-byte body.
- The body calls ILT 0x000474EC, which reaches the matched complete destructor
  ??1Locomotor@@UAE@XZ at 0x001B4680 (7 bytes, LocomotorConstructor.cpp), then
  calls operator delete ??3@YAXPAX@Z at 0x0081EB0 (pool glue). This is the
  standard scalar-deleting-destructor shape: destroy, then deallocate.
- tools/ilt_oracle.py check '??_GLocomotor@@UAEPAXI@Z' 0x001B63B0 returns
  CONFIRMED p_false=3.78e-03 (exact): the public spelling is correct and the
  protected spelling is contradicted.
- The virtual destructor ??1Locomotor@@UAE@XZ is already matched as public
  (UAE), consistent with the public deleting destructor.

Donor evidence: none. Zero Hour's Locomotor uses a different layout (two
vptrs); BFME's Locomotor has a single Snapshot base (one vptr), witnessed by
the matched constructor and copy assignment.
