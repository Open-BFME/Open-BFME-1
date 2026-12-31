# Display list deleting destructor at 008BE450

WorldBuilder identifies AptDisplayList.cpp. The existing 33-byte
deleting destructor is matched in SizedDeleteDestructors.cpp.
This note concerns moving its definition. The separate constructor
at 008BD6B0 and destructor at 008BE480 also remain in Common.

Combining the three with the default flags and with MSVC 7.1
/O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc reproduced all three
functions. The object has 120 bytes, a 24-byte base, two reference
counted strings at +18h and +1Ch and the flag word at +74h.
A sized operator delete on the derived class calls TheBfmeFree
with 120. That class can emit the deleting destructor directly.

The independent table check failed. The old virtual destructor
declarations place a deleting destructor at slot zero. At both VA
01136854 and VA 01136E00 retail actually uses 008AB8D0 there.
Slot 1 is 008AB930 in the base and 008BE450 in the derived class.
Slot 2 is 008A2C60. Moving the 008AB8D0 forwarding method before
the virtual destructor and dropping the explicit slot-1 forwarders
gave the correct order. The derived deleting destructor was exact,
but the generated base deleting destructor did not reproduce the
retail relocation. Its other 59-byte-body instructions matched.

| Caller | CALL opcode offset | Retail target | Combined target |
| --- | --- | --- | --- |
| 008AB930 | 13h | 008976E0 | 0089CC70 |
| 008BE480 | FDh | 0089CC70 | 0089CC70 |

The first target jumps to the second, which jumps to 0089C900.
The different references are observable in the retail bytes.
Gen_008AB930_Deleting.cpp retains the proven base provider.
A future trial needs to preserve both call routes and the three
table entries without introducing competing COMDAT definitions.

Reviewed the display-list units in Open-BFME-2 e2e99959 and
BFME2-Rebuild d4b755ce under Code/Libraries/Source/Apt and
src/Code/Libraries/Source/Apt. Neither established a BFME 1
call route. Evidence here comes from the retail tables, the
two call instructions and the private compiler trials.

## Resolved by using the existing base table

Gen_008AB930_Deleting.cpp already emits the complete table at VA
01136854. Its three slots resolve to 008AB8D0, 008AB930 and
008A2C60. The two other consumers at 008AB8B0 and 008BEDC0 now
reference this same table at offsets +6 and +56h. The 008BE480
store at +E8h does so as well. The gate's existing DIR32 record
for ??_7Gen_008AB930@@6B@ was sufficient.

AptDisplayList.cpp suppresses the extra base table and explicitly
restores the verified table before releasing the child. The derived
table at VA 01136E00 contains 008AB8D0, 008BE450 and 008A2C60.
The COFF weak external for MSVC's vector deleting destructor
resolves to the emitted 33-byte scalar deleting destructor. The
59-byte base still calls 008976E0 at +13h and the 288-byte derived
body calls 0089CC70 at +FDh. The 162-byte constructor and 008BE760
also match with the shared 120-byte layout. The earlier failed
attempt above documents why comparing the three bodies alone
would have missed the table error.
