# Targets of five adjustor thunks in front of deleting destructors

A class with a virtual destructor and a second polymorphic base gets a thunk
`sub ecx,<offset> / jmp <deleting destructor>` in that base's vtable. MSVC names
the thunk's target `??_E`, a weak alias of the `??_G` body, so both names are
true of one address. Each thunk sits directly in front of, or 0x20 bytes before,
the deleting destructor it jumps to, and a vtable slot in .rdata points at the
first four thunks.

| thunk | offset | target | ledger name of the target |
|---|---|---|---|
| 0x00956CF0 | 8 | 0x00956D10 | `??_GBoxRenderObjClass@@UAEPAXI@Z` |
| 0x00957810 | 8 | 0x00957820 | `??_GAABoxRenderObjClass@@UAEPAXI@Z` |
| 0x00957B80 | 8 | 0x00957B90 | `??_GOBBoxRenderObjClass@@UAEPAXI@Z` |
| 0x00974ED0 | 0x18 | 0x00974EF0 | `??_GNamedPivotMapClass@@UAEPAXI@Z` |
| 0x0050DCA0 | 0x218 | 0x000105A5 -> 0x0050E1A0 | `??_GAptCampaignReview@@UAEPAXI@Z` |

The jump table order contradicts the class name AptCampaignReview at 0x000105A5,
so that thunk keeps an address-derived name. The three box thunks do too: their
classes' own file cannot be checked for freshness by the override gate.

pin-identity-override: ?handle@Rva00956CF0@@UAEXXZ 0x00956D10 caller=0x00956CF0 address-derived override behind the thunk; the compiled thunk's relocation names it
pin-identity-override: ?handle@Rva00957810@@UAEXXZ 0x00957820 caller=0x00957810 address-derived override behind the thunk; the compiled thunk's relocation names it
pin-identity-override: ?handle@Rva00957B80@@UAEXXZ 0x00957B90 caller=0x00957B80 address-derived override behind the thunk; the compiled thunk's relocation names it
pin-identity-override: ??_ENamedPivotMapClass@@UAEPAXI@Z 0x00974EF0 caller=0x00974ED0 weak alias of the ??_G body; the compiled thunk's relocation names it
pin-identity-override: ?handle@Rva0050DCA0@@UAEXXZ 0x000105A5 caller=0x0050DCA0 address-derived override behind the thunk; the compiled thunk's relocation names it
