# STLport 4.6 src/c_locale.c: bodies of the unit filed under other names

## Facts from BFME 1 retail

- Compiled with BFME 1's VC7.1 from the unmodified STLport 4.6 `src/c_locale.c` (flags on the
  file's `// cl:` line), each function below places in retail with its relocation sites
  masked (`tools/place_bodies.py`): at one address, or, for instantiations that differ only
  in relocation targets, at one of a small set of sibling addresses that the
  object's emission order and the relocation targets then tell apart. A body too short
  to place alone is assigned by its emission position between verified neighbours.
- Each address lies inside the run 0x0084B39B .. 0x00850600 that the unit's own non-inline
  functions occupy, at the position the compiled object emits it relative to its
  neighbours.
- The scoped build (`tools/build.py` on the source) verifies the bytes and every relocation
  target of each body at its address.

## Corrections

| Address | Size | Retired name | STLport name |
|---|---|---|---|
| 0x0084D200 | 29 | `?dup_0084d200@@YAPAURva0084D200Rec@@XZ` | `__Locale_messages_create` |
| 0x0084D220 | 19 | `?dup_0084d220@@YAXPAX@Z` | `__Locale_ctype_destroy` |
| 0x0084D240 | 38 | `?bfmeDropJB@@YAXPAUBfmeThingJB@@@Z` | `__Locale_numeric_destroy` |
| 0x0084D2F0 | 19 | `?dup_0084d2f0@@YAXPAX@Z` | `__Locale_collate_destroy` |
| 0x0084D310 | 38 | `?bfmeDropJF@@YAXPAUBfmeThingJF@@@Z` | `__Locale_monetary_destroy` |
| 0x0084D340 | 19 | `?dup_0084d340@@YAXPAX@Z` | `__Locale_messages_destroy` |
| 0x0084D360 | 52 | `_Rva0084D360` | `__Locale_extract_messages_name` |
| 0x0084D780 | 8 | `?dup_0084d780@@YAXXZ` | `__Locale_ctype_table` |
| 0x0084D790 | 47 | `?Rva0084D790@@YAHPBXHH@Z` | `__Locale_wchar_ctype` |
| 0x0084D7C0 | 39 | `?Rva0084D7C0@@YAGPAURva0084D7C0Locale@@H@Z` | `__Locale_wchar_tolower` |
| 0x0084D7F0 | 39 | `_Rva0084D7F0` | `__Locale_wchar_toupper` |
| 0x0084D820 | 34 | `?Rva0084D820@@YAIPBURva0084D860CodePage@@@Z` | `__Locale_mb_cur_max` |
| 0x0084D850 | 6 | `?value@Rva0084D850Constant@@QBEIXZ` | `__Locale_mb_cur_min` |
| 0x0084D860 | 36 | `?Rva0084D860IsSingleByte@@YA_NPBURva0084D860CodePage@@@Z` | `__Locale_is_stateless` |
| 0x0084D890 | 50 | `_Rva0084D890ByteToWide` | `__Locale_btowc` |
| 0x0084D8D0 | 52 | `_Rva0084D8D0WideToByte` | `__Locale_wctob` |
| 0x0084DB70 | 39 | `_Rva0084DB70` | `__Locale_strwxfrm` |
| 0x0084DBA0 | 8 | `?Rva0084DBA0@@YADPBD@Z` | `__Locale_decimal_point` |
| 0x0084DBB0 | 8 | `?Rva0084DBB0@@YADPBD@Z` | `__Locale_thousands_sep` |
| 0x0084DBC0 | 17 | `?Rva0084DBC0GetText@@YAPBDPBURva0084DBText@@@Z` | `__Locale_grouping` |
| 0x0084DBE0 | 6 | `?Rva0084DBE0@@YAPAXXZ` | `__Locale_true` |
| 0x0084DBF0 | 6 | `?Rva0084DBF0Get@@YAHXZ` | `__Locale_false` |
| 0x0084DC00 | 8 | `?Rva0084DC00@@YAPADPAD@Z` | `__Locale_int_curr_symbol` |
| 0x0084DC10 | 8 | `?Rva0084DC10@@YAPADPAD@Z` | `__Locale_currency_symbol` |
| 0x0084DC20 | 8 | `?Rva0084DC20@@YADPBD@Z` | `__Locale_mon_decimal_point` |
| 0x0084DC30 | 8 | `?Rva0084DC30@@YADPBD@Z` | `__Locale_mon_thousands_sep` |
| 0x0084DC40 | 17 | `?Rva0084DC40GetText@@YAPBDPBURva0084DBText@@@Z` | `__Locale_mon_grouping` |
| 0x0084DC60 | 8 | `?Rva0084DC60@@YAPADPAD@Z` | `__Locale_positive_sign` |
| 0x0084DC70 | 8 | `?Rva0084DC70@@YAPADPAD@Z` | `__Locale_negative_sign` |
| 0x0084DC80 | 8 | `?Rva0084DC80@@YADPBD@Z` | `__Locale_int_frac_digits` |
| 0x0084DC90 | 8 | `?Rva0084DC90@@YADPBD@Z` | `__Locale_frac_digits` |
| 0x0084DCA0 | 49 | `_Rva0084DCA0Flag` | `__Locale_p_cs_precedes` |
| 0x0084DCE0 | 49 | `_Rva0084DCE0Flag` | `__Locale_p_sep_by_space` |
| 0x0084DD20 | 37 | `_Rva0084DD20Sign` | `__Locale_p_sign_posn` |
| 0x0084DD50 | 49 | `_Rva0084DD50Flag` | `__Locale_n_cs_precedes` |
| 0x0084DD90 | 49 | `_Rva0084DD90Flag` | `__Locale_n_sep_by_space` |
| 0x0084DDD0 | 37 | `_Rva0084DDD0Sign` | `__Locale_n_sign_posn` |
| 0x0084DE00 | 13 | `?Rva0084DE00@@YAPAXPAVRva0084DE00Owner@@H@Z` | `__Locale_full_monthname` |
| 0x0084DE10 | 13 | `?Rva0084DE10@@YAPAXPAVRva0084DE10Owner@@H@Z` | `__Locale_abbrev_monthname` |
| 0x0084DE20 | 13 | `?Rva0084DE20@@YAPAXPAVRva0084DE20Owner@@H@Z` | `__Locale_full_dayofweek` |
| 0x0084DE30 | 16 | `?t2_table_slot@@YAPAXPAUT2TableOwner@@H@Z` | `__Locale_abbrev_dayofweek` |
| 0x0084DE40 | 433 | `_Rva0084DE40Tail` | `___ConvertDate` |
| 0x0084E000 | 4 | `?Rva0084E000MinusOne@@YAHXZ` | `__Locale_catopen` |
| 0x0084E010 | 1 | `?Rva0084E010Noop@@YAXXZ` | `__Locale_catclose` |
| 0x0084E020 | 5 | `?Rva0084E020Fifth@@YAHHHHHH@Z` | `__Locale_catgets` |
| 0x0084E030 | 52 | `?squash@Rva0084E030Buffer@@QAEXXZ` | `___FixGrouping` |
| 0x0084E720 | 5 | `_Rva0084E720LocaleDefault` | `__Locale_ctype_default` |
| 0x0084E730 | 5 | `_Rva0084E730LocaleDefault` | `__Locale_numeric_default` |
| 0x0084E740 | 5 | `_Rva0084E740LocaleDefault` | `__Locale_time_default` |
| 0x0084E750 | 5 | `_Rva0084E750LocaleDefault` | `__Locale_collate_default` |
| 0x0084E760 | 5 | `_Rva0084E760LocaleDefault` | `__Locale_monetary_default` |
| 0x0084E770 | 5 | `_Rva0084E770LocaleDefault` | `__Locale_messages_default` |
| 0x0084E7B0 | 23 | `_Rva0084E7B0LocaleName` | `__Locale_numeric_name` |
| 0x0084E7D0 | 23 | `_Rva0084E7D0LocaleName` | `__Locale_time_name` |
| 0x0084E7F0 | 23 | `_Rva0084E7F0LocaleName` | `__Locale_collate_name` |
| 0x0084E810 | 23 | `_Rva0084E810LocaleName` | `__Locale_monetary_name` |
| 0x0084E830 | 23 | `_Rva0084E830LocaleName` | `__Locale_messages_name` |
| 0x0084EBC0 | 224 | `_dup_0084EBC0` | `__Locale_strxfrm` |
| 0x0084ECA0 | 61 | `_Rva0084ECA0` | `__Locale_d_fmt` |
| 0x0084ECE0 | 61 | `_Rva0084ECE0` | `__Locale_long_d_fmt` |
| 0x0084ED20 | 420 | `_Rva0084ED20Tail` | `__Locale_t_fmt` |
| 0x0084EED0 | 48 | `_Rva0084EED0` | `__Locale_am_str` |
| 0x0084EF00 | 48 | `_Rva0084EF00` | `__Locale_pm_str` |
| 0x0084EF30 | 227 | `_Rva0084EF30` | `__Locale_t_fmt_ampm` |
| 0x0084FF70 | 271 | `_Rva0084FF70` | `__Locale_extract_ctype_name` |
| 0x00850080 | 271 | `_Rva00850080` | `__Locale_extract_numeric_name` |
| 0x00850190 | 271 | `_Rva00850190` | `__Locale_extract_time_name` |
| 0x008502A0 | 271 | `_Rva008502A0` | `__Locale_extract_collate_name` |
| 0x008503B0 | 271 | `_Rva008503B0` | `__Locale_extract_monetary_name` |
| 0x008504C0 | 159 | `_Rva008504C0` | `__Locale_d_t_fmt` |
| 0x00850560 | 159 | `_Rva00850560` | `__Locale_long_d_t_fmt` |

## Carried from the donor

The upstream file and its compiler flags come from BFME2-Rebuild
(`vendor/stlport-4.6/src/c_locale.c`, revision d4b755ce). The names are STLport's own, taken from
the compiled object's symbols, not from the donor ledger.
