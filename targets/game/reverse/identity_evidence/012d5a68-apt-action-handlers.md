# Apt action handlers named from the opcode table and EA's labels

Target: retail 1.03 unpacked `lotrbfme.exe`. Applies to handlers reached from
the action dispatch table at VA `0x012D5A68` (186 slots, matched data row in
`game/Libraries/Source/Apt/AptOpcodeTable.cpp`).

## Two independent supports per name

1. **Slot number (BFME 1 evidence).** `AptActionInterpreter::runStream` indexes
   the table with the action byte read from the stream. Apt runs compiled
   Flash ActionScript, and the slot numbers are the public SWF action codes:
   the rows already named this way (`0x96` Push, `0x87` StoreRegister, `0x81`
   GotoFrame, `0x8C` GotoLabel, `0x4D` Swap, `0x60`..`0x64` the bit operators)
   sit at exactly the SWF codes for those actions.
2. **EA's spelling (donor evidence).** BFME 2's WorldBuilder
   (`inputs/reference/open-bfme-2`, `baselines/bfme2/workshop-vanilla-1.06/
   files/worldbuilder.exe`) carries EA's own label strings for twelve handlers
   in the form `AptActionInterpreter::_FunctionAptAction<Name>`. A label string
   proves the identifier exists and how EA spelled it; it does not by itself
   say which body it belongs to. The slot number does that.

Only names whose spelling EA's strings attest are applied here. Where EA's
spelling differs from the SWF specification's (`StartDragMovie` for
ActionStartDrag, `StopDragMovie` for ActionEndDrag) EA's is used. Handlers at
other standard codes keep their address-derived names: the action is known,
EA's spelling is not.

## The twelve

| Slot | SWF action | EA label | Retail RVA | Previous name |
| --- | --- | --- | --- | --- |
| `0x20` | SetTarget2 | `_FunctionAptActionSetTarget2` | `0x008CD210` | `resolveTopName008CD210` |
| `0x27` | StartDrag | `_FunctionAptActionStartDragMovie` | `0x008CD520` | `rva8CD520ConfigureState` |
| `0x28` | EndDrag | `_FunctionAptActionStopDragMovie` | `0x008C5780` | `bfmeResetGlobalSlot8C5780` |
| `0x3D` | CallFunction | `_FunctionAptActionCallFunction` | `0x008D0B00` | `rva8D0B00RouteAction` |
| `0x40` | NewObject | `_FunctionAptActionNewObject` | `0x008D0C60` | `rva8D0C60NewObject` |
| `0x42` | InitArray | `_FunctionAptActionInitArray` | `0x008C8240` | `ArrayFromStack008C8240` |
| `0x43` | InitObject | `_FunctionAptActionInitObject` | `0x008D0D80` | `rva8D0D80BuildObject` |
| `0x52` | CallMethod | `_FunctionAptActionCallMethod` | `0x008D0F10` | `rva008D0F10InvokeNamedMember` |
| `0x53` | NewMethod | `_FunctionAptActionNewMethod` | `0x008D1540` | `rva008D1540ConvertPairDispatch` |
| `0x8B` | SetTarget | `_FunctionAptActionSetTarget` | `0x008CE430` | `resolveOperand008CE430` |
| `0x8F` | Try | `_FunctionAptActionTry` | `0x008CF1B0` | `rva8CF1B0ProcessRecord` |
| `0x94` | With | `_FunctionAptActionWith` | `0x008CE530` | `rva8CE530PopResolve` |

Each is renamed in its own commit as it byte-verifies.

## Cross-checks

- `targets/game/reverse/ea_evidence.csv` independently labels `0x008CD520`
  `_FunctionAptActionStartDragMovie` (chain, aligned) and `0x008CF1B0`
  `_FunctionAptActionTry` (chain, strong), agreeing with slots `0x27` and
  `0x8F`.
- The same file labels `0x008CF030` `_FunctionAptActionCallMethod` (chain,
  aligned). That address is slot `0x2C`, SWF ImplementsOp, and already carries
  `_FunctionAptActionImplementsOp`; CallMethod's code is `0x52`. The slot
  decides, so that aligned label is not applied.
- Behaviour agrees where it is readable: `0x008CD520` stores a drag target
  with offsets and optional bounds and pops 3 or 7 values (StartDrag's
  operands); `0x008C5780` clears that stored target; `0x008D0C60` and
  `0x008D0D80` build objects; `0x008C8240` builds an array from stack values.

## Signature

The handlers are static members taking `(AptActionInterpreter *,
LocalContextT *)`, the signature the already-named handlers carry. The
per-handler parameter views the bodies were written against are kept as local
casts; member names and layouts are not established by this note.
`_FunctionAptActionTry` casts its parameters at each use instead: see the
"Apt action handler" entry in `docs/shape_levers.md`.
