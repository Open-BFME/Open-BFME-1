# Network command ID seed, RVA 0x00682CF0

BFME 1's matched caller at 0x00666610 stores the full result of the
GameInfo virtual (+0x14) as the local slot (this+0x12028). XOR ECX,ECX /
MOV CX,AX / PUSH ECX narrows the value passed by the CALL at 0x0066664D.
The ILT JMP at 0x00031EE4 reaches 0x00682CF0. The caller pops four bytes.
The provider adds ten, multiplies by 1000, and writes AX to VA 0x012BA084.
RET at 0x00682D03 followed by INT3 bounds the 20 bytes. NetworkUtil.cpp
owns this two-byte initialized counter and its postincrement at 0x00682D10.

Open-BFME-2 147fd3e52 uses UnsignedShort in Code/GameEngine/Source/GameNetwork/
SeedNextCommandIDFromPlayerCount.cpp and ConnectionManagerParseUserList.cpp
(see a5a01f290). BFME2-Rebuild 910e37523 also uses an unsigned short
and the shared counter in src/unk/G00581194.cpp. It marks the object name
as invented. Both donor compiles yield a 20-byte provider. Neither donor
establishes the original BFME 1 spelling.

Replacing the BFME 1 provider's Int parameter with UnsignedShort under
its existing compiler settings and replacing its ledger signature with
the caller's spelling matched all 20 bytes and the DIR32 at +0x0F.
The caller's COFF DISP32 at +0x3E resolved to the definition in the
provider object. Scoped builds passed for the 597-byte caller, the
provider, and NetworkUtil.cpp (2 functions and 3 data rows). Together
link_check reported a missing seed symbol before and none after, but
LINKED PREVIEW UNKNOWN for selection, 146 -> 146 bytes across three TUs.

The normal commit hook rejected the proposed decoration. ilt_oracle check
contradicts both ?SeedNextCommandIDFromPlayerCount@@YAXG@Z and the existing
?SeedNextCommandIDFromPlayerCount@@YAXH@Z at this RVA: slot 40083, window
24251-24261. The argument width and arithmetic are reproducible; an
independent BFME 1 witness for a fitting original name remains necessary.
The experimental source and ledger edits were reverted.
