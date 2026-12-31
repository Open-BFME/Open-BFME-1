# STLport 4.6 src/codecvt.cpp: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/codecvt.cpp` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x00843D85 .. 0x008441C0 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x00843DD0 | 18 | `?unshift@T2NoconvCodecvt@@QAEHPAHPAD1PAPAD@Z` | `?do_unshift@?$codecvt@DDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPAD1AAPAD@Z` |
| 0x00843DF0 | 28 | `?out@T2NoconvCodecvt@@QAEHPAHPBD1PAPBDPAD3PAPAD@Z` | `?do_in@?$codecvt@DDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPBD1AAPBDPAD3AAPAD@Z` |
| 0x00843E10 | 28 | `?out@T2NoconvCodecvtWide@@QAEHPAHPBD1PAPBDPAD3PAPAD@Z` | `?do_out@?$codecvt@DDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPBD1AAPBDPAD3AAPAD@Z` |
| 0x00843E40 | 18 | `?unshift@T2NoconvCodecvtWide@@QAEHPAHPAD1PAPAD@Z` | `?do_unshift@?$codecvt@GDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPAD1AAPAD@Z` |
| 0x00843E90 | 3 | `?Rva00843E90False@@YA_NXZ` | `?_Ret@?$_BothPtrType@PBGPAD@_STL@@SA?AU__true_type@2@XZ` |
| 0x00843EA0 | 3 | `?Rva00843EA0False@@YA_NXZ` | `?_Ret@?$_BothPtrType@PBDPAG@_STL@@SA?AU__true_type@2@XZ` |
| 0x00843EB0 | 3 | `?Rva00843EB0False@@YA_NXZ` | `?_Ret@?$_OKToMemCpy@GD@_STL@@SA?AU__false_type@2@XZ` |
| 0x00843EC0 | 3 | `?Rva00843EC0False@@YA_NXZ` | `?_Ret@?$_OKToMemCpy@DG@_STL@@SA?AU__false_type@2@XZ` |
| 0x00843ED0 | 3 | `?Rva00843ED0False@@YA_NXZ` | `??$_IsOKToMemCpy@GD@_STL@@YA?AU?$_OKToMemCpy@GD@0@PAGPAD@Z` |
| 0x00843EE0 | 3 | `?Rva00843EE0False@@YA_NXZ` | `??$_IsOKToMemCpy@DG@_STL@@YA?AU?$_OKToMemCpy@DG@0@PADPAG@Z` |
| 0x00843EF0 | 41 | `?dup_00843ef0@@YAHPBG0PAD@Z` | `??$__copy@PBGPADH@_STL@@YAPADPBG0PADABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x00843F50 | 33 | `?length@T2NoconvCodecvt@@QAEHPAHPBD1I@Z` | `?do_length@?$codecvt@DDH@_STL@@MBEHABHPBD1I@Z` |
| 0x00843F80 | 33 | `?length@T2NoconvCodecvtWide@@QAEHPAHPBD1I@Z` | `?do_length@?$codecvt@GDH@_STL@@MBEHABHPBD1I@Z` |
| 0x00843FB0 | 36 | `?Rva00843FB0Narrow@@YAPADPBG0PAD@Z` | `??$__copy_ptrs@PBGPAD@_STL@@YAPADPBG0PADABU__false_type@0@@Z` |
| 0x00843FE0 | 35 | `?Rva00843FE0Widen@@YAPAGPBD0PAG@Z` | `??$__copy_ptrs@PBDPAG@_STL@@YAPAGPBD0PAGABU__false_type@0@@Z` |
| 0x00844010 | 36 | `?Rva00844010Narrow@@YAPADPBG0PAD@Z` | `??$__copy_aux@PBGPAD@_STL@@YAPADPBG0PADABU__true_type@0@@Z` |
| 0x00844040 | 35 | `?Rva00844040Widen@@YAPAGPBD0PAG@Z` | `??$__copy_aux@PBDPAG@_STL@@YAPAGPBD0PAGABU__true_type@0@@Z` |
| 0x00844070 | 36 | `?Rva00844070Narrow@@YAPADPBG0PAD@Z` | `??$copy@PBGPAD@_STL@@YAPADPBG0PAD@Z` |
| 0x008440A0 | 35 | `?Rva008440A0Widen@@YAPAGPBD0PAG@Z` | `??$copy@PBDPAG@_STL@@YAPAGPBD0PAG@Z` |
| 0x008440D0 | 105 | `?do_out@codecvt_wide_char@_STL@@QBEHAAHPBG1AAPBGPAD3AAPAD@Z` | `?do_out@?$codecvt@GDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPBG1AAPBGPAD3AAPAD@Z` |
| 0x00844140 | 105 | `?do_in@codecvt_wide_char@_STL@@QBEHAAHPBD1AAPBDPAG3AAPAG@Z` | `?do_in@?$codecvt@GDH@_STL@@MBE?AW4result@codecvt_base@2@AAHPBD1AAPBDPAG3AAPAG@Z` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/codecvt.cpp`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
