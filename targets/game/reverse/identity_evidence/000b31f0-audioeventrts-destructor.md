# 0x000B31F0: `AudioEventRTS::~AudioEventRTS` is virtual

The ledger row spells it non-virtual, `??1AudioEventRTS@@QAE@XZ`, with an
`object-symbol=` note for the name its source really emits,
`??1AudioEventRTS@@UAE@XZ`. That virtual spelling was pinned to ILT 0x0002671F.

- 0x0002671F jumps to 0x000CFA40. That 77-byte body is `??1Gen_000F9C60@@QAE@XZ`
  (`000cfa40-gen000f9c60-destructor.md`), another class.
- `tools/ilt_oracle.py check '??1AudioEventRTS@@UAE@XZ'` confirms 0x000B31F0 and
  contradicts 0x000CFA40.
- The class has a table at 0x01081D40, and slot 0 is its deleting destructor
  0x000B33C0, which calls 0x000B31F0. A destructor in a table is virtual.
- AudioEventRTSCopyAndLifetime.cpp defines the virtual destructor, and that body
  is byte-exact at 0x000B31F0.
- Fourteen units call the virtual spelling, at 20 places in matched bodies. All
  20 retail calls reach 0x000B31F0 (through ILT 0x00026F35). None reaches
  0x000CFA40.

So the virtual spelling moves to ILT 0x00026F35 as an `abi-view=` of the row.
