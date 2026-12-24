# 0x008B0EE0 is the Apt object member lookup, not a list equality operator

The old pin `??8@YA_NABUGen_t_008c3e50_m12cd@@0@Z` came from a generated
`std::list` shim for the 21-byte body at 0x008C3E50. That body only pushes its
two arguments, calls 0x008B0EE0 and returns with `ret 8`. It has no list code.

- 0x008B0EE0 is 7,162 bytes long. It looks a member name up in two word tables
  and returns a pooled value or a native method object. The matched C++ source
  reproduces every byte and both switch tables.
- Its structure agrees with BFME 2's AptCharacterObjectMemberLookup.cpp.
- 0x008C3E50 is now matched as a virtual method that forwards to it, so the
  equality pin has no remaining user and is removed.

pin-identity-override: ?rva008B0EE0@@YAPAURva00899560Value@@PAURva008B0EE0Owner@@ABVBfmeStrVKI@@@Z 0x008B0EE0 caller=0x008C3E50 the matched forwarder pushes owner and key and calls the lookup directly
