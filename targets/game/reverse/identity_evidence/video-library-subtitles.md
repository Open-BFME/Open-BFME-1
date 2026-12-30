# VideoPlayer library, SubTitle.cpp

## EA names and retail identity

BFME 1 workshop vanilla 1.03 WorldBuilder names
`Z:\LOTR\code\Libraries\Source\VideoPlayer\SubTitle.cpp` at file offset
0xCFC5B4. RVA 0x0010788C references the GetStartFrame diagnostic at file
offset 0xCFC57C. The separate header path at file offset 0xD15478 ends
in VideoPlayer/SubTitle.h. The diagnostic strings beside it name
SubTitleManager::HasBeenDisplayed, GetText, SetDisplayedStats and GetColor.
Retail retains all five diagnostic texts. These fix the class spelling
and capitalization. See also ea_evidence.csv for these five RVAs.

The entry constructor at 0x0081D760 installs the table at VA 0x0112CF0C.
It copies a UnicodeString into +4, stores color at +8, start frame at
+0x18 and clears displayed at +0x20. The 14-byte destructor at 0x0081D7B0
and slot-zero deleting destructor at 0x0081D960 belong to this 36-byte
entry. class_contract.py and the matched derived constructor at 0x00434810
agree. The 56-byte two-string records around 0x006ED250 are a distinct
layout. The placement helper at 0x006EF760 calls the copy constructor
at 0x006EE740. Both that constructor and the 0x006ED250 range copy
operate on narrow strings at +0 and +4, with no vptr and a 56-byte
stride. See 006f2cc0-animation-debug-retry.md. This refutes the former
SubtitleEntry and subtitleCopy identities. The vector erase at 0x006F2A10
uses Gen006EDEA0 and calls ILT 0x0001DC23 at 0x006F2A2B. It jumps to
0x006ED250. Instantiating STLport __copy on this same 56-byte element
reproduces all 158 bytes and both calls to StringBase<char>::set. The
direction and stride rule out the old backward-copy payload spelling.
The copy constructor reproduces all 110 bytes and calls the narrow
copy helper twice. Gen006EDEA0 is the existing address-derived element
name. It does not purport to be an EA spelling.
The distinct 0x003CC170 fill_n COMDAT copies entry pointers, not records.
It is emitted by the manager vector here, as in s554-gen-alias-comdat-m.md.

- 0x006ED320 copies the wide string at +4 via 0x00888400. The caller at
  0x006ED3D0 gets its receiver from the entry vector and calls ILT
  0x00014952, which jumps to this getter. The helper keeps its address.
  The old AsciiString pin on this ILT conflicts with the wide copy
  through 0x00888400. Remove it with its final narrow caller. The
  address stays disputed in the ledger while that pin is retired.
  See 006016b0-string-accessors.md for the hidden result ABI.
- 0x006ED350 reads displayed and 0x006ED470 sets it. 0x006ED4F0 reads
  color. 0x0081D890 reads start frame. All index the vector at +0x14.
  0x006EE520 calls all five and releases the returned wide buffer at
  0x008881D0. This rules out the former AsciiString return type.
- 0x0081CA10 returns the manager pointer at Video+0x18 and compares the
  name at manager+8. Its own diagnostic names the query. See
  video-library-player.md for the slot 22 callers and the allocation.

## Manager lifetime and parsing

0x0081CB30 allocates 0x64 bytes and calls 0x0081DA30 with the factory,
label lookup and filename. At 0x0081DE40 the Label parser calls manager
+4 with a narrow label and a UnicodeString destination and tests AL.
The value passed to 0x0081DDD0 is this same wide text. Its factory call
passes the font name and pitch at +0x0C and +0x10 followed by that text,
color, style, alignment, line and both frames. The factory 0x004349D0
and entry constructor independently agree. The former int and narrow
string declarations hid these types.

The FieldParse table at VA 0x0112CDA0 anchors the manager offsets. The
getter 0x0081D400 and parseSubtitle 0x0081D7C0 both reference it.
0x0081D600 writes the flag at +0x60 and parses 15 line positions, see
0x0081d600-donor-port.md. 0x0081D520 walks +0x14..+0x18, dispatching
entry slot 1, see 0x0081d520-broadcaster-abi.md. Its name stays opaque.
The entry-pointer push and growth rows at 0x0081DC50 and 0x0081DAD0
use the same vector type as 0x0081DDD0.

0x0081DBE0 deletes each entry through slot zero, clears the vector and
both strings, then zeroes the font pitch. 0x0081DC90 calls that operation
before destroying precisely those members. 0x0081DD20 calls it too,
sets the name at +8 and loads the file using the video-definition ILT
callback. The manager ownership is supported by this entire layout and
call chain. The clear and load names keep their addresses.

## References

BFME 1 bodies and retail extents are retained. The existing LineTable
port credits open-bfme-2 Code/GameEngine/Source/GameClient/Rva006883F0Finish.cpp.
Reviewed open-bfme-2 e2e999599, Code/GameEngine/Source/GameClient/SubtitleEntry.cpp,
SubtitleManagerAccessors.cpp, Code/GameEngine/Source/Common/SubTitleManagerHasBeenDisplayed.cpp
and reverse/functions.csv. The entry and wide text agree, while the
VideoPlayer query uses a different slot. bfme2-rebuild d4b755ce6
src/Code/Libraries/Source/VideoPlayer/SubTitle.cpp lists GetStartFrame
as a hypothesis. VideoPlayer.cpp has several subtitle rows as comments.
GeneralsMD GameClient/VideoPlayer.cpp has no corresponding manager.
No foreign pins or offsets were used.

## Verification scope

The 23 rows in SubTitle.cpp cover 3,874 bytes, including the complete
entry vector destructor identified in video-library-audit.md.
For those extents retail_relocs.py reports 77 HIGHLOW sites, all present
as COFF DIR32 fixups. The 15 other absolute fixups are FS-relative
__except_list operands with zero displacement. There are 116 REL32
operands. FieldParse and both string-pointer arrays remain in the
original data owner, Rva0081DE40ParseSubTitleEntry.cpp.

The animation debugger at 0x006F2CC0 calls the constructor through
ILT 0x00011040 and the range copy through 0x0001DC23. Its former
SubtitleEntry declaration forwarded a 56-byte history element to a
name now reserved for a different object. Using Gen006EDEA0 preserves
all 3,881 bytes. The one changed REL32 symbol at +0x9A5 is the copy
constructor. The state 9 cleanup at 0x00C4B9B8 remains 17 bytes.
