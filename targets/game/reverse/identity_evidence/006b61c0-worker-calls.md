# File handle calls in the slot service at RVA 0x006B61C0

The attempt file reached three functions through their ILT entries under
invented descriptive names. Their bodies are matched, and the converted file uses
the names the ledger records for them. None of the invented names came from the
retail binary.

| attempt name | call site | ILT | body | recorded name |
| --- | --- | --- | --- | --- |
| FileSource006B61C0::get | +0x117 | 0x0003AA6C | 0x00694130 | Rva00694710AudioWorker::rva00694130(const AudioEventRef &, int) |
| StreamFileRef006B61C0::operator= | +0x124 | 0x0004066F | 0x00691140 | Rva00691140Handle::operator= |
| StreamFileRef006B61C0::~StreamFileRef006B61C0 | +0x132 | 0x000298E8 | 0x00691130 | Rva006910F0Handle::~Rva006910F0Handle |

The slot refill at 0x006B5A80 calls the same three bodies under these names.

## The function's own name

The attempt called the function StreamPump006B61C0::pump. Retail's thunk table
contradicts a plain `pump` on MilesAudioManager (tools/ilt_oracle.py), and the real
name isn't known, so the converted file keeps the address in it:
MilesAudioManager::Rva006B61C0Pump. The class follows from the matched sibling
transferBytesToPlayBuffer (0x006B5A80), which is called on the same `this`.
