# VideoPlayer table and helper audit

All code addresses below are RVAs. Retail 1.03 installs the concrete table
at VA 0112CCC0. WorldBuilder installs VA 010FC238 in 00106280, where the
assertion at VA 010FC21C names TheVideoPlayer and the file at VA 010FC1E0
names Libraries/Source/VideoPlayer/VideoPlayer.cpp. The same constructor
stores three arguments after the subsystem base. Following each ILT gives
the following correspondence, independently of function order in the files.

| Slot | Game | WorldBuilder | Role |
|---|---|---|---|
|0|0081C7C0|001066D0|deleting destructor|
|1|0081CB30|00106A80|init|
|2|009A1A50|003642E0|inherited|
|3|00067930|0001EF9C|inherited|
|4|0081C340|00106080|reset|
|5|0081C360|001060A0|update|
|6|00067940|0001EF9D|inherited|
|7|009A16C0|00363EC0|inherited|
|8|009A16D0|00363F10|inherited|
|9|0081C330|00106070|deinit|
|10|0081C370|001060B0|loseFocus|
|11|0081C380|001060C0|regainFocus|
|12|0081C7B0|001066C0|open|
|13|0081C390|001060D0|firstStream|
|14|0081C3A0|001060E0|closeAllStreams|
|15|0081D2C0|00107200|addVideo|
|16|0081CF40|00106ED0|removeVideo|
|17|0081C5C0|001064D0|getNumVideos|
|18|0081C5F0|00106500|getVideo by index|
|19|0081CD70|00106CF0|getVideo by title|
|20|007E3AB0|00106330|getFieldParse|
|21|0081C580|00106340|notifyVideoPlayerOfNewProvider|
|22|0081CA10|001069B0|getSubTitleMgrForVideo|
|23|007E3AC0|00106350|set the next-reset flag|

## Identity and extent

The matched destructor and constructor, table positions and distinct ILT
entries distinguish the one-byte returns in slots 5, 9, 10 and 11. Each is
followed by INT3 alignment. See 0081c360-video-leaves.md and
0081c7b0-video-null.md for the subsystem prefix, focus entries and retail
PlayMovieAndBlock dispatch. The derived table at VA 01128D30 overrides
slot 9 with 007E3AD0, which finishes with a jump to 0081C330 after the
same call as the derived destructor. Slot 12 releases its by-value string
and returns null with ret 8 (14 bytes). The derived implementation 007E5080
consumes the second word as flags. Zero Hour's one-argument open and its
extra load slot do not describe this ABI.

INI::parseVideoDefinition dispatches through +50h. The six-byte getter
returns the five-field Video parse table at VA 0112CBD8 followed by its
terminator. MilesAudioManagerSetHardwareAccelerated calls through +54h
with the provider-valid flag. The base consumes one word (ret 4, three
bytes). Slot 23 writes one byte at +14h then returns (five bytes), as
does WorldBuilder 00106350. Retail reset checks exactly this byte,
conditionally closes the streams and clears it. The generated alias
borrowed AIGroup code with identical bytes. That object's member is
unrelated to this table. The original slot 23 spelling remains unknown.

Retail 0081C550 calls SubsystemInterface at 009A1A30, installs the player
table, stores the callbacks at +8, +C and +10 and returns with ret 12
(41 bytes). The derived constructor 007E3A80 forwards all three. No store
initializes +14h here. The callback signatures follow 0081C7E0, init
and subtitle parsing (see video-library-subtitles.md). The path helper
at 0081C7E0 formats Data/%s/Movies/ from the +8 callback returning a
string by value, releases it and returns with ret 4 (128 bytes).

WorldBuilder 00106390 cites VideoPlayer.cpp lines 372 and 377 for
duplicate insertion and pNewStream->mpNext == NULL. Both images walk
links at +4, return the existing stream on a duplicate and otherwise
prepend it. Retail 0081C420 returns with ret 4 (38 bytes), sharing VA
0130B198 with firstStream and the unlink helper 0081C3D0. The VP6 caller
007E5080 passes the player in ECX and one stream on the stack. The field
name is witnessed, the method spelling remains address-derived.

## References

The service names follow GeneralsMD/Code/GameEngine/Include/GameClient/
VideoPlayer.h and the SubsystemInterface prefix, reconciled against
both BFME tables and the callers above. BFME2-Rebuild d4b755ce6
include/GameClient/VideoPlayer.h and src/Code/Libraries/Source/VideoPlayer/
VideoPlayer.cpp support the service sequence with a different prefix.
Open-BFME-2 e2e999599 Code/GameEngine/Include/GameClient/VideoPlayerClass.h
and Code/GameEngine/Source/GameClient/VideoPlayer.cpp were checked for
the same family. Neither donor supplies BFME 1 addresses, slot numbers
or proof of an original spelling for the flag setter or either helper.

## Compiler-emitted cleanup bodies

The player and subtitle units emit further cleanup routines. They have
separate retail anchors even though the game inlines their normal paths.

* tools/eh_info.py 0x0081D040 shows the known video vector destructor
  unwinding through 00C546F0 with no receiver adjustment to 0081C890.
  The corresponding COFF action targets _Vector_base<Video> destruction.
  The 64-byte target computes the capacity in 28-byte elements and releases
  storage. The existing EHsc instantiation in VideoVectorDestructor.cpp
  emits the action and body together.
* Retail 0081C9A0 calls ILT 000167CF to Video::~Video at 000C3410, tests
  the low delete bit, conditionally calls operator delete at 00881EB0
  and returns the original receiver with ret 4 (30 bytes). Video has
  three string fields and no vfptr. The native scalar deleting destructor
  emitted by the library targets the same two callees.
* tools/eh_info.py 0x0081DC90 shows the manager destructor unwinding
  through 00C54776 at receiver +14h to 0081D990. This is the complete
  vector<SubtitleEntry *> member, also used by addSubtitle. The COFF
  cleanup names that vector destructor, distinguishing it from the
  byte-identical vector base and integer instantiations. The 45-byte
  function releases four-byte element storage using the two allocator
  paths at 00881EB0 and 0082E5F0.

Other nearby isolated template bodies lack such a caller or unwind
witness. A matching stride alone cannot establish their element types.

## Verification and limits

| Source | Rows | Bytes | Retail HIGHLOW | FS exception list | REL32 |
|---|---:|---:|---:|---:|---:|
| VideoPlayer.cpp (library) | 31 | 2960 | 61 | 16 | 64 |
| SubTitle.cpp | 23 | 3874 | 77 | 15 | 116 |
| VideoPlayerDestructorThunk.cpp | 6 | 165 | 7 | 0 | 8 |

The two library files have 138 retail HIGHLOW sites from
tools/retail_relocs.py. Each has a COFF DIR32 at that offset. The other
31 absolute operands address the FS exception list with zero displacement.
These totals exclude the separately compiled VideoVectorDestructor.cpp
and the derived VP6 player. They count verified ownership, including
previously matched bytes, and do not measure newly recovered game bytes.

The 0081C9A0 candidate remains a generated row. The add_match.py gen-dtor
check requires target=0x followed by the eight-digit RVA. The existing
000167CF row uses target=FUN_004c3410 (VA). tools/callees.py follows
the actual jump, but the ledger guard cannot establish that association.
No pin or generated source was changed to force the replacement.

0081C3D0 still belongs to BfmeThreeHundredFiftyFour.cpp. The retail
function gets slot 13, walks slot 1 and updates either the predecessor's
+4 or VA 0130B198. It is called by the stream destruction paths at
0081E4C0 and 0081E511. The scoped build verifies the existing 72-byte
body. Its identity change is outside this batch.

The checked caller at 007E5080 passes the player explicitly to the
nonvirtual insertion helper. Using an empty C++ base in the caller's
local declaration produced 738 bytes with VC7.1 /MD /EHsc. Keeping
the existing player declaration and casting its receiver at this one
call reproduced the 737-byte body. The derived constructor at 007E3A80
forwards its arguments directly through the existing member-call
representation. Removing the separate forwarding method eliminates a
conflicting definition under the old base constructor pin and preserves
the 37 bytes and both relocations.

The derived table at VA 01128D30 pairs the deleting destructor leading
to 007E4A00 with slot 9 at 007E3AD0. See 007e4d40-movie-init.md for
the owner. The 16-byte override at 007E3AD0 calls 009A4D60 and jumps to
VideoPlayer::deinit, preserving ECX. The complete destructor at 007E4A00
installs the same table and inlines both calls before destroying the
VideoPlayer base. This identifies the override independently of the
other call pairs in TailPairForwarders.cpp. Direct calls avoid both
the old linker aliases and competing out-of-line forwarding definitions.

## Scoped check on d3730eb9aa

The three units above have 60 unique matched RVAs and 6,999 bytes.
The concrete table has 19 player-specific entries and five inherited
entries. The interface and concrete tables have 48 verified targets in
total, after following ILT jumps, weak destructor references and slot
wrappers. The scoped build including consumers and providers checked
504 functions and 29 data rows across 37 sources. The relocation ledger
compared 486 anchored rows with no missing or differing rows. The
separate section review still flags the movie-init object, where
different globals imply different origins for one section. The type
review retains both historical TheVideoPlayer spellings at VA 0130B190.
The matched data owner uses VideoPlayerInterface.

The official link preview timed out at 150 seconds. The 2026-12-30
census failed. A diagnostic refresh of the 2026-12-29 index (7c88f67e8a)
with 37 local objects reported no direct findings for the library files,
lifetime object, derived destructor or VP6 open. Including the current
file/FileSystem.cpp provided doesFileExist. Its own dependencies and
duplicate providers, _bfmeVft1050B in the mixed constructor unit and
_bfmeVftUC in the stream destructor unit remain open in these previews.
They cannot establish current link closure.
