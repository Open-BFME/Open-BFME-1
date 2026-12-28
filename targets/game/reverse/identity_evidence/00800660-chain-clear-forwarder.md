# 0x00800660: a jump to `Rva00800550Chain::clear`

0x00800660 is five bytes, `E9 EB FE FF FF`, a jump to 0x00800550. The body at
0x00800550 is `Rva00800550Chain::clear` and keeps that name.

`~Rva007F9C50` (0x007F9C50) releases its chain at +0x6AC with a call to
0x00800660, not to 0x00800550. It is the only caller. The call therefore cannot
name `clear`; it names the jump, `Rva00800550Chain::rva00800660`. The jump may be
the chain's own destructor, but nothing in the bytes proves that, so the name
stays address-derived.
