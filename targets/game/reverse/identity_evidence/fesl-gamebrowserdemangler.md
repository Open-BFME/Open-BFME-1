# fesl/gamebrowser/gamebrowserdemangler.cpp

Established from BFME 1: the asserts in 0x00800A40 and 0x00800B30 pass the path
\views\feslbuild_main\jabba\fesl\source\gamebrowser\gamebrowserdemangler.cpp, and BFME 1's and BFME 2's WorldBuilder
hold the same path. The folder game/Libraries/Source/fesl stands for EA's fesl\source; that mapping is ours.

The assert texts give AddressInternet, GetType, mNumProbes and, in 0x008006C0, mGameBrowser.

- 0x00800A40 takes an address: it asserts addr->GetType() == AddressInternet, and both callers pass the object that
  0x007E86D0 (?parse@Rva007E8760Addr@@QAEXPBDH@Z) fills. The parameter was void *.
- 0x00800B30 takes the slot type of the constructor, Rva00800920Slot (Rva00800920FeslCtor.cpp): same offsets, 0x24 bytes.

The slot search and the clearing of a slot, which retail also has out of line at 0x00800880 and 0x008008C0, are inline
in the two functions. Written that way both compile to retail's bytes.

Donor reviewed: open-bfme-2 e2e999599, Code/Libraries/Source/Fesl/gamebrowser/gamebrowserdemangler.cpp, for the
placement. Its two bodies are this repo's former ones.
