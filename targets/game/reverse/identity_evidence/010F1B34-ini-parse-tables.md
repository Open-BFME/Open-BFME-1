# Two INI block tables their own matched bodies push

Two `FieldParse` tables that a matched body in the same TU hands to
`INI::initFromINI`. Each table VA occurs exactly once in the retail image, and
the unique occurrence is the push immediate inside the body this TU already
matches, so the table belongs to this translation unit and to no other.

| VA | size | symbol | owner TU | push site |
| --- | --- | --- | --- | --- |
| 0x010F1B34 | 48 B | `?Rva004255F0FieldParseTable@@3QBUFieldParse@@B` | `Common/INI/Rva004255F0ParseRecordIntoMap.cpp` | 0x004255F0 |
| 0x0109596C | 32 B | `?Rva0014C090FieldParseTable@@3QBUFieldParse@@B` | `Common/INI/Rva0014C090ParseNamedDefinition.cpp` | 0x0014C090 |

Entry layout read straight out of `.rdata` (keyword pointer, decorated parser,
userData, field offset), each table closed by the all-zero 16-byte terminator:

```
0x010F1B34  Side       ?parseAsciiString@INI@@  u=0  +0x0
            Sound      ?j_00018e7b@@YAXXZ       u=0  +0x4
0x0109596C  Structure  ?j_00018525@@YAXXZ       u=0  +0x0
```

The `?j_` spellings are the ILT stubs the slots actually store; the resolver
follows an `E9` stub to the named target, so the spelling is accepted as-is.

`Structure` was a new keyword literal; it occurs exactly once standalone in the
image at VA 0x01095960, which is what the slot stores, so it got one pin at RVA
0x00C95960.

Both rows are byte-equal to retail under `add_data_match.py` (2 and 4
relocations on target) and `./build.sh` is green on both TUs (Functions 1/1,
DIR32 addresses OK).

## Banked, not landed: the two spline sibling tables

`?Rva003BB730RecordFieldParseTable@@3QBUFieldParse@@B` 0x010ED888 (64 B) and
`?Rva003BA660FieldParseTable@@3QBUFieldParse@@B` 0x010ED4C0 (64 B) parse
correctly and are byte-equal to retail, but their `ControlPoint` entry stores a
non-zero `userData` that is a *code* address: 0x00403B4D and 0x00441C13. Both
are 5-byte `E9` stubs into real bodies (0x7B7140 and 0x7B70F0), which is what
retail's `ControlPoint` parser is handed. No ledger row names either address
(`functions.csv` has nothing at 0x403B4D / 0x441C13, and the header says the
region is partially rowed), so there is no honest extern to take the address of,
and a bare literal is refused by `tools/link_debt.py`. Naming some other function
instead would make the DIR32 check pass while storing a value retail never
stores -- a false identity. The pair needs a thunk row at 0x00403B4D and
0x00441C13 (functions.csv, another lane) before these two tables can land; the
rest of each table is measured above and reproducible in one edit.
