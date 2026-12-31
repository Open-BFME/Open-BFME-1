# INI.cpp, the INI library's unit

Path: BFME 1's WorldBuilder (workshop-vanilla-1.03) holds the string
Z:\LOTR\Code\Libraries\Source\ini\INI.cpp, and Z:\LOTR\Code\GameEngine\Source\Common\INI\
inihelp.cpp for the game's own helpers. Retail keeps this unit in one block,
0x00850600..0x008541D6; the helpers lie at 0x000B8DB0..0x000BBB60.

One compile of the whole unit gives every INI function of the block with retail's bytes,
and each call and global in them resolves to the address the ledger records.

## A changed name

0x00853B30 is INI::load(AsciiString, AsciiString, AsciiString, int, int). The old row
spelled the three strings with a private stand-in class, BFMERetailAsciiString.

Its name is EA's INI::loadBlock. BFME 2's worldbuilder.exe has that string in the assertion of its
function at 0x002D18D0, which takes the same five arguments (ret 0x14) and calls the same steps in the
same order: prepFile, readLine, isDeclarationOfType, parseLine. BFME 1's has the function at 0x00118C00
without the string. ea_evidence.csv pairs it as strong. The last two arguments go to prepFile as an
INILoadType and to s_xfer as an Xfer pointer.

- 0x00853B30: old name `?load@INI@@QAE_NVAsciiString@@00HH@Z`, new name `?loadBlock@INI@@QAE_NVAsciiString@@00W4INILoadType@@PAVXfer@@@Z`

INI::scanIndexList (0x008509E0) keeps its name although ea_evidence.csv says scanIndexListFromString:
BFME 1's worldbuilder.exe says "INTERNAL ERROR! scanIndexList: No name list provided!" in that body.

## Left out: INI's constructor and destructor

0x00851230 and 0x008512E0 build and destroy the TextFile at +0x834. TextFile's own
constructor and destructor are blocked under their old names (file-library-textfile.md), so
these two stay in INIDefaultConstructorThunk.cpp and INIDestructorThunk.cpp until then.

Donors reviewed: Zero Hour GeneralsMD Common/INI/INI.cpp; bfme2-rebuild d4b755ce6
(Libraries/Source/ini/INI.cpp).

## The macro table

INI's #define macros are one STLport hash_map from a number to an AsciiString. Written that
way, with make_pair for the insert and a const_iterator find, prepFile (0x00853610) and
preprocessMacro (0x008524B0) match with no stand-in type, and the unit emits the helpers
below. Every call they make was followed in retail and names the same function; the address
order fits the compiled unit's.

Not proven: whether the key is signed. The code is the same for both; the names say
unsigned because the key is a bit hash. 0x00850790 is that hash and keeps its old name.

0x00850760 and 0x00850900 have the code of INI::getSepsPercent and GameMakeColor, but those
inline functions are already placed in earlier units (0x000C7EB0, 0x00083400), and the
linker keeps one copy of an inline function. They are something else and keep their names.

| RVA | Function | Old name |
| --- | --- | --- |
| 0x008506F0 | `?getCount@MultiIniFieldParse@@QBEHXZ` | `?get@Rva008506F0DwordField@@QBEHXZ` |
| 0x00850770 | `?isEOF@INI@@QBE_NXZ` | `?get@Rva00850770ByteField@@QBEEXZ` |
| 0x00850780 | `?size@?$vector@URva009CBFA0Elem@@V?$allocator@URva009CBFA0Elem@@@_STL@@@_STL@@QBEIXZ` | `?dup_00850780@@YAXXZ` |
| 0x00850C80 | `??0?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Const_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@ABU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@1@@Z` | `?dup_00850c80@@YAXXZ` |
| 0x00850CF0 | `??0?$_Hashtable_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@PAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@1@PAV?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@1@@Z` | `?dup_00850cf0@@YAXXZ` |
| 0x00850D10 | `??$?9U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@1@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@1@U?$equal_to@I@1@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@1@@_STL@@YA_NABU?$_Hashtable_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@0@0@Z` | `?dup_00850d10@@YAXXZ` |
| 0x00850D50 | `??R?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@QBEABIABU?$pair@$$CBIVAsciiString@@@1@@Z` | `?pass@Rva00850D50Pass@@QBEHH@Z` |
| 0x00850D60 | `?_M_bkt_num_key@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEIABII@Z` | `?dup_00850d60@@YAXXZ` |
| 0x00850D80 | `?allocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@_STL@@QAEPAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IPBX@Z` | `?allocate@?$allocator@URva00850D80Elem@@@_STL@@QAEPAURva00850D80Elem@@IPBX@Z` |
| 0x00850E00 | `??0?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@ABU01@@Z` | `?dup_00850e00@@YAXXZ` |
| 0x00850E20 | `?getNumLines@TextFile@@QBEHXZ` | `?size@Rva00850E20@@QBEHXZ` |
| 0x008511B0 | `??0?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@PBU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@1@PBV?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@1@@Z` | `?dup_008511b0@@YAXXZ` |
| 0x008511D0 | `?_M_bkt_num@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEIABU?$pair@$$CBIVAsciiString@@@2@I@Z` | `?dup_008511d0@@YAXXZ` |
| 0x008511F0 | `??0?$pair@U?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@_N@_STL@@QAE@ABU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@1@AB_N@Z` | `?dup_008511f0@@YAXXZ` |
| 0x00851210 | `?_M_bkt_num_key@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEIABI@Z` | `?dup_00851210@@YAXXZ` |
| 0x00851330 | `??1?$pair@IVAsciiString@@@_STL@@QAE@XZ` | `?invoke@Rva00851330@@QAEXXZ` |
| 0x00851340 | `??1?$pair@$$CBIVAsciiString@@@_STL@@QAE@XZ` | `?invoke@Rva00851340@@QAEXXZ` |
| 0x00851DF0 | `?end@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@2@XZ` | `?dup_00851df0@@YAXXZ` |
| 0x00851E00 | `??$?0IVAsciiString@@@?$pair@$$CBIVAsciiString@@@_STL@@QAE@ABU?$pair@IVAsciiString@@@1@@Z` | `??0?$pair@$$CBHVAsciiString@@@_STL@@QAE@ABU01@@Z` |
| 0x00851E20 | `?_M_bkt_num@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEIABU?$pair@$$CBIVAsciiString@@@2@@Z` | `?dup_00851e20@@YAXXZ` |
| 0x00851E40 | `??0?$pair@IVAsciiString@@@_STL@@QAE@ABIABVAsciiString@@@Z` | `??0?$pair@$$CBHVAsciiString@@@_STL@@QAE@ABHABVAsciiString@@@Z` |
| 0x00851E60 | `??$_M_find@I@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEPAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@1@ABI@Z` | `?dup_00851e60@@YAXXZ` |
| 0x00851EC0 | `??0?$pair@$$CBIVAsciiString@@@_STL@@QAE@ABU01@@Z` | `??0Rva00851EC0Pair@@QAE@ABU0@@Z` |
| 0x00852180 | `?end@?$hash_map@IVAsciiString@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@3@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@2@XZ` | `?dup_00852180@@YAXXZ` |
| 0x00852190 | `?_M_next_size@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@ABEII@Z` | `?__stl_next_prime@_STL@@YGII@Z` |
| 0x008521D0 | `??$make_pair@IVAsciiString@@@_STL@@YA?AU?$pair@IVAsciiString@@@0@ABIABVAsciiString@@@Z` | `?bfmeGoDQB@@YAPAUBfmeOutDQB@@PAU1@PAHPAX@Z` |
| 0x00852200 | `??$find@I@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@1@ABI@Z` | `?dup_00852200@@YAXXZ` |
| 0x00852240 | `??$_Construct@U?$pair@$$CBIVAsciiString@@@_STL@@U12@@_STL@@YAXPAU?$pair@$$CBIVAsciiString@@@0@ABU10@@Z` | `??$_Construct@U?$pair@$$CBHUGen_t_00852240_p12cd@@@_STL@@U12@@_STL@@YAXPAU?$pair@$$CBHUGen_t_00852240_p12cd@@@0@ABU10@@Z` |
| 0x00852300 | `?find@?$hash_map@IVAsciiString@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@3@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@2@ABI@Z` | `?dup_00852300@@YAXXZ` |
| 0x00852340 | `?resize@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAEXI@Z` | `?resize@?$hashtable@URva00852340Value@@IU?$hash@I@_STL@@URva00852340ExtractKey@@U?$equal_to@I@3@V?$allocator@URva00852340Value@@@3@@_STL@@QAEXI@Z` |
| 0x00852460 | `?_M_new_node@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@AAEPAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@2@ABU?$pair@$$CBIVAsciiString@@@2@@Z` | `?Rva00852460Create@@YGPAUAllocatedBlockC@@PAX@Z` |
| 0x00852760 | `?insert_unique_noresize@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBIVAsciiString@@@2@@Z` | `?bfmeInsertUnique@Gen_00852760@@QAE?AUBfmeInsertResultF@@PBUBfmeHashValue@@@Z` |
| 0x008534E0 | `?insert_unique@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBIVAsciiString@@@2@@Z` | `?insert@?$hash_map@HUGen_t_008534e0_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_008534e0_p12cd@@@_STL@@@3@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@U?$pair@$$CBHUGen_t_008534e0_p12cd@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHUGen_t_008534e0_p12cd@@@_STL@@@2@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_008534e0_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_008534e0_p12cd@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBHUGen_t_008534e0_p12cd@@@2@@Z` |
| 0x00853590 | `?insert@?$hash_map@IVAsciiString@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@3@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBIVAsciiString@@@2@@Z` | `?insert@?$hash_map@HUGen_t_00853590_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_00853590_p12cd@@@_STL@@@3@@_STL@@QAE?AU?$pair@U?$_Ht_iterator@U?$pair@$$CBHUGen_t_00853590_p12cd@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHUGen_t_00853590_p12cd@@@_STL@@@2@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00853590_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00853590_p12cd@@@_STL@@@2@@_STL@@_N@2@ABU?$pair@$$CBHUGen_t_00853590_p12cd@@@2@@Z` |

## The macro table and the last helpers

The table at VA 0x0130CE58 is INI.cpp's own: its constructor, clear and destructor lie in this
unit's block and nothing else uses them. Defined here, it makes the compiler emit them, its
start-up code 0x00C6DB80 and the clean-up 0x00C70E60. The small helpers agree with the order
in which the compiler emits them. 0x00850790 is the hash prepFile has pasted in. 0x00851FA0
reads lines up to the EndScript token and 0x008522A0, the parser of the field BeginScript,
stores the result; worldbuilder.exe gives neither a name, so both keep their addresses.

- 0x00850900: old name `?dup_00850900@@YAXXZ`, new name `?GameMakeColor@@YAHEEEE@Z`
- 0x00850CA0: old name `?offset@Rva00850CA0PointerOffset@@QBEPADXZ`, new name `??D?$_Ht_iterator@U?$pair@$$CBIVAsciiString@@@_STL@@U?$_Const_traits@U?$pair@$$CBIVAsciiString@@@_STL@@@2@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QBEABU?$pair@$$CBIVAsciiString@@@1@XZ`
- 0x00850CB0: old name `?self@Rva00850CB0Self@@QAEPAV1@XZ`, new name `??0?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@QAE@XZ`
- 0x00850CC0: old name `?Rva00850CC0Noop@@YAXXZ`, new name `??1?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@QAE@XZ`
- 0x00850CD0: old name `?Rva00850CD0Noop@@YAXXZ`, new name `??1?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@_STL@@QAE@XZ`
- 0x00850CE0: old name `?self@Rva00850CE0Self@@QAEPAV1@H@Z`, new name `??0?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@_STL@@QAE@ABV01@@Z`
- 0x00850D30: old name `?self@Rva00850D30Self@@QAEPAV1@H@Z`, new name `??$?0U?$pair@$$CBIVAsciiString@@@_STL@@@?$allocator@PAX@_STL@@QAE@ABV?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@1@@Z`
- 0x00850D40: old name `?self@Rva00850D40Self@@QAEPAV1@H@Z`, new name `??$?0U?$pair@$$CBIVAsciiString@@@_STL@@@?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@_STL@@QAE@ABV?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@1@@Z`
- 0x00850DC0: old name `?deallocate@?$allocator@URva00850D80Elem@@@_STL@@QAEXPAURva00850D80Elem@@I@Z`, new name `?deallocate@?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@_STL@@QAEXPAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@2@I@Z`
- 0x00851190: old name `?Rva00851190Noop@@YAXXZ`, new name `??1?$_STLP_alloc_proxy@IU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@V?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@2@@_STL@@QAE@XZ`
- 0x008511A0: old name `?dup_008511a0@@YAXXZ`, new name `??0?$_STLP_alloc_proxy@IU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@V?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@@1@I@Z`
- 0x00851EA0: old name `??_GGen_dtor_00851ea0@@UAEPAXI@Z`, new name `??_G?$pair@$$CBIVAsciiString@@@_STL@@QAEPAXI@Z`
- 0x00851FA0: old name `?bfmeMakeVSO@BfmeSrcVSO@@QAE?AVBfmeStrVSO@@XZ`, new name `?Rva00851FA0Read@INI@@QAE?AVAsciiString@@XZ`
- 0x00852290: old name `?Rva00852290Forward@@YAXPAVRva00851340@@@Z`, new name `??$_Destroy@U?$pair@$$CBIVAsciiString@@@_STL@@@_STL@@YAXPAU?$pair@$$CBIVAsciiString@@@0@@Z`
- 0x008522A0: old name `?bfmeApplyVSO@@YAXPAVBfmeSrcVSO@@HPAVBfmeStrVSO@@@Z`, new name `?parseRva008522A0@INI@@SAXPAV1@PAX1PBX@Z`
- 0x00852490: old name `Gen_hashraw_00852490`, new name `?_M_delete_node@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@AAEXPAU?$_Hashtable_node@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@Z`
- 0x00852800: old name `Gen_hashraw_00852800`, new name `?clear@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAEXXZ`
- 0x00853460: old name `??1?$hashtable@U?$pair@$$CBHUGen_t_00853460_p12cd@@@_STL@@HU?$hash@H@2@U?$_Select1st@U?$pair@$$CBHUGen_t_00853460_p12cd@@@_STL@@@2@U?$equal_to@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00853460_p12cd@@@_STL@@@2@@_STL@@QAE@XZ`, new name `??1?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@XZ`
- 0x00853510: old name `tg_00853510`, new name `?_M_initialize_buckets@?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@AAEXI@Z`
- 0x00853580: old name `?j_00853580@@YAXXZ`, new name `??1?$hash_map@IVAsciiString@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@3@@_STL@@QAE@XZ`
- 0x008535C0: old name `??0?$hash_map@HUGen_t_008535c0_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_008535c0_p12cd@@@_STL@@@3@@_STL@@QAE@IABU?$hash@H@1@ABU?$equal_to@H@1@ABV?$allocator@U?$pair@$$CBHUGen_t_008535c0_p12cd@@@_STL@@@1@@Z`, new name `??0?$hashtable@U?$pair@$$CBIVAsciiString@@@_STL@@IU?$hash@I@2@U?$_Select1st@U?$pair@$$CBIVAsciiString@@@_STL@@@2@U?$equal_to@I@2@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@2@@_STL@@QAE@IABU?$hash@I@1@ABU?$equal_to@I@1@ABV?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@1@@Z`
- 0x00853EC0: old name `??0?$hash_map@HUGen_t_008535c0_p12cd@@U?$hash@H@_STL@@U?$equal_to@H@3@V?$allocator@U?$pair@$$CBHUGen_t_008535c0_p12cd@@@_STL@@@3@@_STL@@QAE@XZ`, new name `??0?$hash_map@IVAsciiString@@U?$hash@I@_STL@@U?$equal_to@I@3@V?$allocator@U?$pair@$$CBIVAsciiString@@@_STL@@@3@@_STL@@QAE@XZ`

## BlockParse's accessors and getSepsPercent

VA 0x0130CE50 is the head of the BlockParse list: BlockParse's constructor (0x0007BCA0) puts
each entry there and findBlockParse walks it. 0x00850720 returns that head; 0x00850730, 0x00850740
and 0x00850750 return an entry's next pointer, token and parser. worldbuilder.exe has the same run
in the same order (0x00114D00 to 0x00114D60) and names none of them. The next in the run, +0x418,
is INI::getSepsPercent, before isEOF as in Zero Hour's INI.h. Its name stood at 0x000C7EB0, which
tools/ilt_oracle.py contradicts (0.0003); that body returns to a neutral name.

- 0x000C7EB0: old name `?getSepsPercent@INI@@QBEPBDXZ`, new name `?dup_000c7eb0@@YAXXZ`
- 0x00850760: old name `?get@Rva00850760DwordField@@QBEHXZ`, new name `?getSepsPercent@INI@@QBEPBDXZ`
- 0x00850720: old name `?Rva00850720Global@@YAPAXXZ`, new name `?Rva00850720First@BlockParse@@SAPBU1@XZ`
- 0x00850730: old name `?get@Rva00850730DwordField@@QBEHXZ`, new name `?Rva00850730Next@BlockParse@@QBEPBU1@XZ`
- 0x00850740: old name `?get@Rva00850740DwordField@@QBEHXZ`, new name `?Rva00850740Token@BlockParse@@QBEPBDXZ`
- 0x00850750: old name `?get@Rva00850750DwordField@@QBEHXZ`, new name `?Rva00850750Parse@BlockParse@@QBEP6AXPAVINI@@@ZXZ`

## Constructor, destructor and the colour helper

The constructor 0x00851230 sets each member as Zero Hour's does and builds the TextFile at +0x834
last; the destructor 0x008512E0 undoes it. Both call TextFile's bodies at 0x009CBDC0 and 0x009CBFE0
(see file-library-textfile.md), which are pinned for them. 0x00850900 has the code of GameMakeColor,
whose place at 0x00083400 tools/ilt_oracle.py confirms (0.0019), so this second body is another
function: the one parseColorInt has pasted in.

- 0x00850900: old name `?dup_00850900@@YAXXZ`, new name `?Rva00850900MakeColor@@YAHEEEE@Z`

## Callers that prove the names

These names replace older pins on the same bodies; each caller's object spells the new one.

pin-identity-override: ?loadBlock@INI@@QAE_NVAsciiString@@00W4INILoadType@@PAVXfer@@@Z 0x00853B30 caller=0x00339330 the FX particle system manager loads one block through it
