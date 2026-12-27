# LivingWorldLogic, LivingWorldManager and RecorderClass tables

Each row is the function the named slot reaches through one thunk.
tools/ilt_oracle.py CONFIRMS every new name exactly.

| RVA | New name | Old name | Slot |
|---|---|---|---|
| 0x003C1930 | ?init@LivingWorldLogic@@UAEXXZ | ?reset@LivingWorldLogic@@QAEXXZ | slot 1 of the LivingWorldLogic table 0x010EDBDC |
| 0x003BC990 | ?reset@LivingWorldLogic@@UAEXXZ | ?Rva003BC990Noop@@YAXXZ | slot 4 of the LivingWorldLogic table 0x010EDBDC |
| 0x0060D340 | ?init@LivingWorldManager@@UAEXXZ | ?apply@Rva0060D340@@QAEXXZ | slot 1 of the LivingWorldManager table 0x01116BFC |
| 0x0060D350 | ?reset@LivingWorldManager@@UAEXXZ | ?apply@Rva0060D350@@QAEXXZ | slot 4 of the LivingWorldManager table 0x01116BFC |
| 0x006174A0 | ?LoadPostProcess@LivingWorldManager@@UAEXXZ | ?Rva006174A0Noop@@YAXXZ | slot 1 of the LivingWorldManager Snapshot table 0x01116BE8 |
| 0x006174B0 | ?GetSnapshotName@LivingWorldManager@@UAEPBDXZ | ?name@Rva006174B0Named@@QBEPBDXZ | slot 2 of the LivingWorldManager Snapshot table 0x01116BE8 |
| 0x00616E80 | ?DoXfer@LivingWorldManager@@UAEXAAVXfer@@@Z | ?bfmeOnXB@BfmeHolderXB@@QAEXPAVBfmeItemXB@@@Z | slot 3 of the LivingWorldManager Snapshot table 0x01116BE8 |
| 0x00098050 | ?init@RecorderClass@@UAEXXZ | ?bfmeInit@RecorderClass@@AAEXXZ | slot 1 of the RecorderClass table 0x0107FEF4 |
| 0x00098130 | ?reset@RecorderClass@@UAEXXZ | ?bfmeGoUXB@BfmeThingUXB@@QAEXXZ | slot 4 of the RecorderClass table 0x0107FEF4 |

LivingWorldLogic::reset at 0x003C1930 was filed under the wrong slot name: slot 1
is init, and reset is the empty body slot 4 reaches.

The two update bodies, 0x006174D0 and 0x003C2530, sit in slot 5, where
SubsystemInterface has update, and the first passes the literal
"(LivingWorldManager::update)" to the CRC log. The sources define them as update.
The thunk table contradicts that spelling, so their rows keep the old names and
carry the emitted one as object-symbol.
