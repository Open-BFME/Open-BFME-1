# NameKeyGenerator: vtable 0x0107F984, destructor and key index

The matched constructor `??0NameKeyGenerator@@QAE@XZ` (0x00090380) stores table
0x0107F984. That table was recorded for the opaque `Rva0008FE00Owner`, the class
of the destructor at 0x0008FE00 that stores the same table. They are one class.

## Measured in BFME 1

`tools/ilt_oracle.py check` (retail incremental-link thunk order):

| Name | RVA | Verdict |
|---|---|---|
| `??1NameKeyGenerator@@UAE@XZ` | 0x0008FE00 | CONFIRMED, p 8.5e-4 |
| `??_GNameKeyGenerator@@UAEPAXI@Z` | 0x0008FF90 | CONFIRMED, p 1.6e-3 |
| `?init@NameKeyGenerator@@UAEXXZ` | 0x0008FE90 | CONFIRMED, p 4.6e-4 |
| `?reset@NameKeyGenerator@@UAEXXZ` | 0x0008FEB0 | CONFIRMED, p 2.0e-4 |
| `?update@NameKeyGenerator@@UAEXXZ` | 0x0008FE80 | CONFIRMED, p 5.9e-4 |

Table slot 0 reaches 0x0008FF90, which calls 0x0008FE00 through its thunk. The
destructor calls `freeSockets` (0x0008FCE0), the index's destructor
(0x0008FA10) at member offset 0x2BF48, then `SubsystemInterface`'s destructor.

The older note that ruled this name out compared a different body, 0x00168710,
which belongs to AISkirmishPlayer. It says nothing about 0x0008FE00.

## The index is keyed by unsigned int

With `T` = `hashtable<pair<const unsigned int, Bucket *>, unsigned int, ...>` and
STLport's default hasher and comparator, four members confirm:

| Member of T | RVA | Verdict |
|---|---|---|
| `clear` | 0x0008F880 | CONFIRMED, p 1.5e-3 |
| `_M_initialize_buckets` | 0x0008FF00 | CONFIRMED, p 9.8e-4 |
| `resize` | 0x0008FB70 | CONFIRMED, p 4.6e-4 |
| destructor | 0x0008FA10 | CONFIRMED, p 6.5e-4 |

The `NameKeyType` key with the `rts::` functors, as the namekeygenerator shim
spells it, is CONTRADICTED at all four addresses.

## Not established

The name of table slot 6 (0x00067940, returns false, takes one word) is unknown;
`draw` and the other spellings tried are contradicted, so it stays
`unidentifiedSlot06`. The shim header still spells the `NameKeyType` key.

The two `NameKeyType` pins at 0x0008F880 and 0x0008FF00 are removed: the thunk
order contradicts them, and `freeSockets` now clears the index through its
unsigned-keyed type. Their unsigned-keyed names are
pinned; the two bodies keep their generated rows.
