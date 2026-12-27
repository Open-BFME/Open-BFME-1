# 0x001976D0 is the constructor of Rva001976F0

SidesList's constructor (0x0019EA80) builds the 32 records of 0x1C
bytes at +0x66C with the array-new helper. It passes two callbacks for one
element type:

- constructor: ILT 0x00039C2A, which jumps to 0x001976D0 (23 bytes: returns this
  and zeroes +4 to +0x18)
- destructor: the ILT of 0x001976F0, matched as `??1Rva001976F0@@QAE@XZ`

One array has one element type, so both bodies belong to the same class. The
ledger had them under two address-derived names, Rva001976D0 and Rva001976F0.
The destructor's name is kept. No real class name is known.
