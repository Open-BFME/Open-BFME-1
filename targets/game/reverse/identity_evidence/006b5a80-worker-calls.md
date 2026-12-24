# Worker calls in the slot refill at RVA 0x006B5A80

The attempt file called two dumps through their ILT entries under invented
descriptive names. Both bodies have been matched since, and the converted file
uses the names the ledger records for them. Neither invented name came from the
retail binary.

| attempt name | ILT | body | recorded name |
| --- | --- | --- | --- |
| openForEvent | 0x0003AA6C | 0x00694130 | Rva00694710AudioWorker::rva00694130(const AudioEventRef &, int) |
| openForName | 0x0003214B | 0x00693B90 | Rva00694710AudioWorker::rva00693B90(const AsciiString &, int) |

The call sites are +0x10E and +0x209 (0x00694130) and +0x1C3 and +0x254
(0x00693B90). The matched attach body at 0x006B5900 calls 0x00694130 under the
same recorded name.
