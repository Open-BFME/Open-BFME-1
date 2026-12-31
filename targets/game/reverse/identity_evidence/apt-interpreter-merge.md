# Apt interpreter dispatch consolidation

## Source ownership

[The BFME 1 dispatch comparison](apt-interpreter-placement.md) identifies
the original file from WorldBuilder VA 0x0127FD88 and the instruction
that references it. Compare the table at retail VA 0x012D5A68 with
WorldBuilder VA 0x013F8978. All 131 populated slots agree on the opcode
index and all 54 unused slots correspond. The retail runner at RVA
0x008CCED0 and the handlers at 0x008CAAE0 and 0x008CF030 have direct
file evidence. The other handler placements are inferred from the two
tables, these anchors and the common operand stack. These signals do
not establish additional EA method names.

BFME2-Rebuild d4b755ce groups the corresponding handlers in
`src/Code/Libraries/Source/Apt/AptActionInterpreter.cpp`. Its End and
ToggleQuality assertions retain the same source filename. Open-BFME-2
e2e99959 also splits handlers into separate sources, including
`Code/Libraries/Source/Apt/AptActionInterpreterBitwise.cpp`. Only the
organization informed this change. All bodies, sizes, slot indices and
compiler settings come from BFME 1.

## Layout and checks

The shared operand stack uses count, capacity and data at +0, +4 and +8.
StoreRegister reads +0x54 and +0x58. Push reads +0x58 and +0x60.
Comparing 0x008CA3A0 and 0x008CAAE0 with the original objects rules
out +0x1C for the indirect string pointer. Both read +0x20. The value
flags are at +4 and the direct string payload starts at +8.

The 80 removed fragments supplied 106 dispatch functions and five
cleanup rows. The merged file owns 113 dispatch functions in total.
Every live entry in the compiled AptOpcodeTable points at its ledger
symbol with one definition among the Apt objects. Before and after the
merge, the affected dispatch sources verify 173 functions and four data
rows. Use `tools/eh_state_pins.py --source game/Libraries/Source/Apt/AptActionInterpreter.cpp`
to check all 21 unwind pins against their parent states.

## Name comparison

The checker compares each removed file with the whole destination.
These are the distinct declaration pairs in those comparisons. The
existing field names on the +0 and +4 header words and the property
key array spelling are preserved.

- `m_data` and `m_field8` — Rva008C3B60Node still holds the string data pointer m_data at +8. The m_field8 field belongs to Rva8CE530Context and receives a resolved value.

- `m_next` and `m_fieldC` — Rva008C3B60Node still links through m_next at +0x0C. The m_fieldC field belongs to Rva8CE530Context and holds the operand read from the instruction stream.

- `AptInteger` and `Rva8D0D80Result` — Bitwise handlers still call AptInteger::Create. Rva8D0D80Result is the result type on the separate object creation path.

- `AptValue` and `Rva008B2EA0Node` — The push handler still reads AptValue pointers, including the register and constant arrays. Rva008B2EA0Node is the distinct node with an append method.

- `toInteger` and `bfmeIsKind` — bfmeGo1231 still calls AptValue::toInteger on the top operand. Gen_008C5E80::bfmeIsKind is a separate predicate in the pre-existing object creation path.

- `Rva8CD130String` and `Rva008CCED0BytecodeRunnerValue` — The handler still uses Rva8CD130String for its string value. Rva008CCED0BytecodeRunnerValue is the pre-existing stack value view of the bytecode runner.

- `EAStringC` and `BfmeF1034` — The parent path resolver still calls EAStringC::TrimRight. BfmeF1034 is the label lookup table in the GoToLabel timeline.

- `Rva8CD130String` and `Rva008CAAE0String` — resolveTopName008CD210 still requests the name into Rva8CD130String. Rva008CAAE0String serves the separate CallFrame action.

- `Rva8CD130StringBlock` and `Rva008CAAE0StringBlock` — The short string header view in 0x008CD210 is covered by BfmeStringData3AF0. The length test still reads +2 through Rva8CD130String::m_data. Rva008CAAE0StringBlock is the existing separate CallFrame header.

- `toInteger` and `bfmeTest1220` — The unused declaration of AptValue::toInteger in the string handler is now shared with the numeric handlers. BfmeNode1220::bfmeTest1220 performs a separate two-argument lookup.

- `AptActionInterpreter` and `Rva8CCED0IdleHook` — The handler at 0x008D1540 still calls AptActionInterpreter::_createObject. Rva8CCED0IdleHook handles the registry drain on a different path.

- `Rva8CEE00Handler` and `Rva008CEDA0Value` — The constant table at +0x60 in Rva8CEE00State still contains Rva8CEE00Handler pointers. Rva008CEDA0Value belongs to the handler at 0x008CEDA0.

- `Rva8CEE00State` and `Rva008CEDA0Value` — The 0x008CEE00 cursor dispatch still takes Rva8CEE00State and passes it to rva8CDE50Continue. Rva008CEDA0Value is a stack element in a different handler.

- `m_gap` and `m_pad0C` — Rva8CEE00State retains m_gap from +0x24 to +0x60 after accounting for the scope stack at +0x18. The m_pad0C padding belongs to Rva008CEDA0State.

- `g_bfmeSlot04VB` and `Rva008C5D70Alloc` — Trace still invokes the formatted output callback g_bfmeSlot04VB. The separate allocation callback Rva008C5D70Alloc takes a byte count.
