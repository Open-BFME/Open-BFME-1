# 0x011098B0: button-state suffix names

`_bfmeTabEAC` owns VA 0x011098B0 (28 bytes, .rdata, byte-verified data row,
defined in `BfmeConv2006.cpp`): seven string pointers `_unused`, `_disabled`,
`_cantAfford`, `_static`, `_notReady`, `_up`, `_visuallyEnabled`.

`SmallLeafBodies.cpp` read the same address in `Rva00564070Lookup`
(0x00564070) through `g_Va011098B0`, an address-derived stand-in that nothing
defined. `dir32_addresses.csv` records both names at that VA. The body now
refers to the owner; the old spelling stays in the file as a macro. Neither
spelling is EA's: retail does not name this table.
