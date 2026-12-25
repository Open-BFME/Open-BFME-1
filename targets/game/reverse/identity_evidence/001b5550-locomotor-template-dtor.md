# 0x001B5550 is ??1LocomotorTemplate@@UAE@XZ

BFME 1 target evidence:
- The body installs vftable 0x00C9DE9C, which the matched LocomotorTemplate
  constructor at 0x001B52C0 installs too.
- The matched ??_GLocomotorTemplate at 0x001B60B0 reaches this body through
  ILT 0x0003296B, already pinned as ??1LocomotorTemplate@@UAE@XZ.
- Its base vftable 0x0107FCB0 holds a scalar deleting destructor in slot 0, so
  the destructor is virtual.

The base keeps its address-era placeholder name; no name is claimed for it.
