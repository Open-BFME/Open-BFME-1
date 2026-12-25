# W3DRadarResetSurface::clear takes bool (0x008FC830)

Established from BFME 1 target bytes:
- The caller at 0x0094D450 +0x33B passes its byte member at +0x1D with
  `xor ecx,ecx; mov cl,[esi+0x1d]; push ecx`. With a `bool` parameter the
  1111-byte caller matches; with `unsigned int` VC7.1 emits `movzx` and it
  does not.
- The 508-byte body reads only the low byte of the argument.

Carried from the donor: Open-BFME-2 20a0cb6173 names it `clear(bool)`.

The earlier `unsigned int` spelling came from callers that pass the constant 0,
which encodes identically either way.
