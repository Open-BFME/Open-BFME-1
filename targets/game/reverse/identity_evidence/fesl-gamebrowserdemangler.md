# fesl/source/gamebrowser/gamebrowserdemangler.cpp

## Where FESL stands in this repo

Established: the asserts of 0x00800A40, 0x00800B30 and others pass the path
\views\feslbuild_main\jabba\fesl\source\gamebrowser\gamebrowserdemangler.cpp. The game and both WorldBuilders (BFME 1
workshop-vanilla-1.03, BFME 2 workshop-vanilla-1.06) hold 17 file paths under jabba\fesl\source. The game's own files
stand under LOTR\Code. So FESL was built apart from the game, and everything from fesl on is EA's path.

Not established: where FESL stood relative to LOTR\Code. No string puts it under Libraries.

Decision (2027-01-01): FESL files go to game/Libraries/Source/fesl/, followed by EA's path from fesl on, that is
game/Libraries/Source/fesl/source/... Other code built apart from the game, such as DirtySock, Lua and GameSpy, stands
in Libraries/Source as well. The donors chose differently and give no evidence of their own: open-bfme-2 e2e999599 uses
Code/Libraries/Source/Fesl/gamebrowser, bfme2-rebuild d4b755ce6 uses src/fesl/source/gamebrowser beside its src/Code.

## The class

All 21 functions in 0x008006C0..0x00801040 work on one object of 0x1F8 bytes. Their offsets agree, 0x00800920 installs
both tables, and the tables lead to five of them and to the destructor:

- 0x0112C308: 0x00800850, 0x00800860, 0x00800870, 0x00800E50, 0x00800B70
- 0x0112C304, for the base at +4: 0x00800F40

Written as one class they compile to retail's bytes. Earlier each had a stand-in class of its own.

From assert texts: AddressInternet, GetType, mGameBrowser, IsInternetConnected, mNumProbes. From the messages: ECHO with
UGID and SECRET, answered with ADDR and PORT, and PROB. All other names describe the code. Names with an address, the
class Rva00800920Owner included, are not proven.

- 0x00800A40 takes an address: both callers pass the object that 0x007E86D0 (?parse@Rva007E8760Addr@@QAEXPBDH@Z) fills.
- 0x008006C0's second text goes out as SECRET in 0x00800D60; an earlier name called it an address.
- g_feslTransactionIdKey and g_feslTypeKey, which FeslEchoNotifier.cpp defined, are defined here.
