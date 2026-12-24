# BfmeB1137::Install_Materials at 0x006E2AC0

Vtable 0x0111E23C slot 2 reaches the body through ILT 0x0003B1CE. Slot 3 of the
same table is the matched `?UnInstall_Materials@BfmeB1137@@UBEXXZ` (0x006E1EB0);
the constructor 0x006E1D60 and destructor 0x006E1E00 install the table. The
statement order of Open BFME 2's `BfmeB1137::Install_Materials` reproduces all
13,048 bytes.

The mode value at VA 0x012BA938 is `Rva006E1BD0::s_value`: the matched getter in
GlobalDwordGetters.cpp returns it and TinyGlobalStores.cpp defines it. The banked
attempt called it `g_va012BA938`, a local address label for the same dword.
