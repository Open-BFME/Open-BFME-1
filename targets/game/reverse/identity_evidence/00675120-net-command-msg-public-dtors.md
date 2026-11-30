# NetDisconnectChatCommandMsg, NetFileAnnounceCommandMsg and NetFileCommandMsg have public destructors

Retail was linked `/INCREMENTAL`: every external function defined in a
command-line object owns a 5-byte `jmp` thunk at `0x401005 + 5*slot`, the thunk
order is the linker's external-symbol hash order, and a slot therefore fixes the
hash bucket of the decorated name to a narrow window (`window/B ~ 2.5e-4`,
measured 6.2e-4). `tools/ilt_oracle.py check NAME RVA` tests one name.

All six bodies live in one TU, `game/GameEngine/Source/GameNetwork/NetCommandMsg_text.cpp`,
and its three private class views declared each destructor `protected:`:

| body | rva | new spelling | old spelling |
| --- | --- | --- | --- |
| `??1NetDisconnectChatCommandMsg` | 0x00675120 | CONFIRMED p=7.83e-04 | CONTRADICTED (slot 42628) |
| `??_GNetDisconnectChatCommandMsg` | 0x00676120 | CONFIRMED p=2.09e-03 | CONTRADICTED (slots 14273, 42868) |
| `??1NetFileAnnounceCommandMsg` | 0x006755B0 | CONFIRMED p=3.91e-04 | CONTRADICTED (slot 13540) |
| `??_GNetFileAnnounceCommandMsg` | 0x006761B0 | CONFIRMED p=3.39e-03 | CONTRADICTED (slots 1477, 33434) |
| `??1NetFileCommandMsg` | 0x006753D0 | CONFIRMED p=3.91e-04 | CONFIRMED at the same reward 3.91e-04 |
| `??_GNetFileCommandMsg` | 0x00676180 | CONFIRMED p=1.83e-03 | CONTRADICTED (slots 29180, 41480) |

`??1NetFileCommandMsg`'s own window admits both spellings, so its slot alone
proves nothing; it follows from its class's pair, because one class declares its
destructor in one access section and the deleting destructor of the same class
CONTRADICTS `@@MAEPAXI` at 0x00676180. The two rows stay one identity per
address, as the renames are in place.

`tools/ilt_repair.py apply --kind tu-access` (per-row expected false
1.96e-03..4.57e-03, run total within bound) moved each `protected:` label to
`public:` -- the labels head nothing but the destructor declaration -- and
renamed the rows in place. `tools/build.py` on the file reports all six bodies
byte-identical: the 30-byte scalar wrappers and the 73/96-byte complete
destructors do not change size when their access digit does.
