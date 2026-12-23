# 0x002666A0: SiegeDeploySpecialPower's approach point

Row: `?rva002666A0@SiegeDeploySpecialPower@@QAE?AVCoord3D@@PAVObject@@PAV2@PA_N@Z`,
725 bytes, in place of the byte dump. 002666a0-storage-lifetime-retry.md holds the
earlier ABI and callee evidence.

- The class is proven by both callers, SiegeDeploySpecialPower::update
  (0x00266F40) and rva002672B0, which pass their own `this`.
- BFME 2 names its version computeApproachPoint. `tools/ilt_oracle.py check`
  contradicts that name here for every access and class-key variant, so the
  method keeps its address. The draft's `method` was a stand-in, not a name.
