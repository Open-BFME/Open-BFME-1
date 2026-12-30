# Function table slots that carried a look-alike's symbol get their own names

Established from the BFME 1 target and ledger:

- Retail was linked without identical-COMDAT folding, so each address below is a
  separate body. Each was claimed as an opaque `?dup_` row whose object symbol
  belongs to a look-alike body at another address, so no table could name it.
- Retail reaches each body only through the function table named below. The table
  entry was followed through its incremental-link jump to the address.
- The bodies are C++ under the new name and are compared byte for byte.

| RVA | Size | Retired row | New name | Where retail uses it |
|---|---|---|---|---|
| 0x0050E640 | 5 | `?dup_0050e640@@YAXXZ` | `?Rva0050E640Zero@@YGHHHH@Z` | slot 1 of the disconnect screen table 0x01104DE8 |
| 0x0059C430 | 9 | `?dup_0059c430@@YAXXZ` | `?reverse@FadeTransition@@UAEXXZ` | slot 3 of vtable 0x0110C708 between update and skip of FadeTransition |
| 0x0059CAA0 | 9 | `?dup_0059caa0@@YAXXZ` | `?reverse@FlashTransition@@UAEXXZ` | slot 3 of vtable 0x0110C744 between update and skip of FlashTransition |
| 0x0059DD70 | 9 | `?dup_0059dd70@@YAXXZ` | `?reverse@Rva0059DD70Transition@@QAEXXZ` | slot 3 of the image fade table 0x0110C920 |
| 0x0059EA10 | 9 | `?dup_0059ea10@@YAXXZ` | `?reverse@MainMenuSmallScaleDownTransition@@UAEXXZ` | slot 3 of vtable 0x0110CA7C between update and skip of MainMenuSmallScaleDownTransition |
| 0x0059EF20 | 9 | `?dup_0059ef20@@YAXXZ` | `?reverse@ReverseSoundTransition@@UAEXXZ` | slot 3 of vtable 0x0110CAB8 between update and skip of ReverseSoundTransition |
| 0x0059F120 | 9 | `?dup_0059f120@@YAXXZ` | `?reverse@ScaleUpTransition@@UAEXXZ` | slot 3 of vtable 0x0110CAF4 between update and draw of ScaleUpTransition |
| 0x0059F8D0 | 9 | `?dup_0059f8d0@@YAXXZ` | `?reverse@Rva0059F8D0Transition@@QAEXXZ` | slot 3 of the table 0x0110CB6C |
| 0x007873A0 | 6 | `?dup_007873a0@@YAXXZ` | `?Rva007873A0One@@YAHXZ` | slot 1 of the table 0x01126AFC |
| 0x007FA6B0 | 10 | `?dup_007fa6b0@@YAXXZ` | `?setField04@Rva007FA6B0Owner@@QAEXPAX@Z` | slot 1 of the table 0x0112BBE8 |

Inference: slot 3 is `reverse` because the Zero Hour `Transition` class declares
init, update, reverse, draw in this order after the destructor, and the matched
bodies in the neighbouring slots carry the same class name. The body
at 0x0059F8D0 belongs to the object the screen fade factory creates, but the
incremental-link order contradicts that class name. That one and the other four names stay
address-derived, because nothing proves the owning class.
