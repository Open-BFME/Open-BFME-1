# ?g_Va012F7734@@3HA: the LAN serialized-info reparse counter at VA 0x012F7734

Facts from the BFME 1 target image, not from donor source.

## Address and value

`inputs/baselines/bfme1/retail-1.03-unpacked/files/lotrbfme.exe`, section table
shows `.data` RVA 0x00EA5000, virtual size 0x000B3000, raw size 0x00049000, so
everything past RVA 0x00EEE000 is the loader-zeroed tail of `.data`. VA
0x012F7734 (RVA 0x00EF7734) lies in that tail: retail holds four zero bytes
there, and the neighbouring dwords 0x012F7718/0x012F771C/0x012F7724/0x012F7728
that the matched Network timing code reads are zero as well.

## Use

The matched 480-byte body `?_bfme_onSerializedGameInfo_00689170@LANAPI@@UAE_NPAUTransportAddress@@HPADI@Z`
(RVA 0x00689170, `game/GameEngine/Source/GameNetwork/LANAPIBfmeSerializedGameInfo.cpp`,
LANAPI vtable slot 39) does exactly three things with the datum:

    ++g_Va012F7734;
    ParseGameOptionsString(m_currentGame, oldOptions, 0, 0);
    if (g_Va012F7734 > 0x10) { ...; g_Va012F7734 = 0; }

so it is a reparse counter that resets after sixteen rejected serialized
game-info messages. The body already byte-matches with the datum referenced as
an external, which is how the address-derived name `g_Va012F7734` (VA
0x012F7734) was verified in the first place; nothing in `game/` defined it, so
the unit could not link.

## Repair

Declare the datum with its retail value in the one TU that reads it
(`Int g_Va012F7734 = 0;`) and record the row here: four bytes at VA 0x012F7734,
`.data`, zero. The name stays address-derived because the original symbol name
does not survive in the image.
