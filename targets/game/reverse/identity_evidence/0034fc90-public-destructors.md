# `0x0034FC90` and four more destructors are public

Four classes had their deleting destructor filed as protected, and the fifth
sat under the invented name `OrConditionAllocation`. `tools/ilt_oracle.py`
contradicts those spellings and confirms the public ones, for the destructor
and for the deleting destructor alike.

| Class | Destructor | Deleting destructor | Thunks |
|---|---|---|---|
| `OrCondition` | `0x0034FC90` | `0x00350DD0` | `0x00030959`, `0x0002A1DF` |
| `WorkerStateMachine` | `0x002C8120` | `0x002C8760` | `0x0003EC0C` |
| `AIPickUpCrateState` | `0x0015B730` | `0x0015CDD0` | `0x0004B213`, `0x00044599` |
| `AITNGuardIdleState` | `0x0018AF60` | `0x0018AF30` | `0x00022FB1`, `0x00041D62` |
| `ManTheWallsSpecialPower` | `0x00260B50` | `0x00260B20` | `0x0002147C` |

- `OrCondition`: the constructor `0x0034F890` is also confirmed as
  `??0OrCondition@@QAE@XZ`, and the table it stores, `0x010E84D8`, was already
  recorded as `??_7OrCondition@@6B@`. The destructor deletes the member at `+8`
  and then the chain at `+4`.
- The last three destructors are five-byte jumps to the base destructor with no
  table store. VC7.1 emits exactly that for an implicit virtual destructor,
  which is always public. They were filed as link thunks.

`0x0061E3E0` was pinned as `??1BfmeNamedBaseBG`. It is the matched row
`??1Rva01117624Owner@@QAE@XZ`, so `BfmeNamedBG` now derives from that class.
