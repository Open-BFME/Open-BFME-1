# VideoPlayer library, BFME 1

## WorldBuilder evidence

Workshop vanilla 1.03 worldbuilder.exe (SHA-256
`5be8adf1807f7ba38acd598d89685e231eb90b8808b0650770557191a3b8192f`)
names `Z:\LOTR\code\Libraries\Source\VideoPlayer\VideoPlayer.cpp` at VA
0x010FC1E0. The debug path has direct references from the subtitle query
and init at RVAs 0x00106A48 and 0x00106C13. The query also references
`VideoPlayer::getSubTitleMgrForVideo should not FAIL!` at VA 0x010FC32C.
The matching retail diagnostic is at VA 0x0112CD30.

WorldBuilder init calls the manager constructor at 0x001079F0, tests its
result and stores it at [esi+0x18] at RVA 0x00106BDF. On the null path it
passes the assertion expression `video.m_subTitleMgr` (VA 0x010FC364),
line 218 and the above file. This gives the member spelling. Independently,
retail init constructs the manager at 0x0081DA30 and stores the result at
Video+0x18. The retail query reads that pointer and compares the name at
manager+8. The 28-byte record and the other fields are documented in
game/GameEngine/Include/GameClient/Video.h. name_oracle has no entry for
Video+0x18. Both BFME 2 headers below used m_subtitleManager.

## Placement

The following slots were read independently at WorldBuilder VA 0x010FC238
and retail VA 0x0112CCC0. Addresses in the table are RVAs.

| Slot | Method | WorldBuilder | Retail | Retail bytes |
| --- | --- | --- | --- | ---: |
| 1 | init | 0x00106A80 | 0x0081CB30 | 574 |
| 4 | reset | 0x00106080 | 0x0081C340 | 21 |
| 13 | firstStream | 0x001060D0 | 0x0081C390 | 6 |
| 14 | closeAllStreams | 0x001060E0 | 0x0081C3A0 | 36 |
| 15 | addVideo | 0x00107200 | 0x0081D2C0 | 270 |
| 16 | removeVideo | 0x00106ED0 | 0x0081CF40 | 195 |
| 17 | getNumVideos | 0x001064D0 | 0x0081C5C0 | 34 |
| 18 | getVideo(int) | 0x00106500 | 0x0081C5F0 | 66 |
| 19 | getVideo(AsciiString) | 0x00106CF0 | 0x0081CD70 | 338 |
| 22 | getSubTitleMgrForVideo | 0x001069B0 | 0x0081CA10 | 278 |

In each image the seven video-record methods use one vector, at VA 0x0141D3BC in
WorldBuilder and 0x0130B19C in retail. Both init bodies load the default
and override Video.ini paths. Retail INI::parseVideoDefinition (0x000C3480)
dispatches slot 15 and parseSubtitle (0x0081D7C0) dispatches slot 22.
The name lookup trims both strings before comparing without case. The
two mutators compare internal names, then replace or append, or erase.
Their file placement follows their table, shared
data and position in the same block in both builds. Their ledger names
agree with GeneralsMD Code/GameEngine/Source/GameClient/VideoPlayer.cpp.
The wb1 path for init takes priority over that older GameClient path.

The seven video-record methods now share a declaration and the typed
vector from Rva00C6D830Init.cpp. The manager layout is shared through
SubTitle.h. The shared INI header still lacks the
verified callback signature at 0x00853CB0. See 00853cb0-ini-callback-load.md.
The diagnostic remains owned by VideoPlayerQueries.cpp in data_rows.csv.

## References and limits

- open-bfme-2 e2e999599, Code/GameEngine/Include/GameClient/VideoPlayerClass.h
  and BfmeVideoRecord.h, Code/GameEngine/Source/GameClient/VideoPlayerGetVideo.cpp
  and reverse/functions.csv. Its query already credits BFME 1. The 29-slot
  table and callback offsets differ. No code or addresses imported.
- bfme2-rebuild d4b755ce6, src/Code/Libraries/Source/VideoPlayer/VideoPlayer.cpp,
  include/GameClient/VideoPlayer.h and worklist. The global vector agrees.
  Its subtitle manager query is slot 27. BFME 1 uses slot 22.
- WorldBuilder separately names VideoPlayer/SubTitle.cpp (VA 0x010FC5B4)
  and spells the manager SubTitleManager in its GetStartFrame diagnostic.
  HasBeenDisplayed, GetText, SetDisplayedStats and GetColor are also named.
  The query, its callers and the table references now share that spelling.
  See video-library-subtitles.md for the entry layout and wide-string ABI.

## Checks and remaining dependencies

Slots 17 and 18 agree with the GeneralsMD VideoPlayer.h virtuals,
including the two getVideo overloads. At 0x0081C5C0 the difference
between vector endpoints is divided by 28. At 0x0081C5F0 the signed
index is checked against this count before indexing the same vector.
WorldBuilder reads the same pair of endpoints at both slots. The
older free-function names Rva0081C5C0Count and bfmeSlotAt missed the
virtual dispatch. bfme2-rebuild d4b755ce6 src/Code/Libraries/Source/
VideoPlayer/VideoPlayer.cpp gives the typed vector operations at
0x006893D0 and 0x00689400. open-bfme-2 e2e999599 Code/GameEngine/
Source/GameClient/VideoPlayer.cpp retains a free-function view.

Slots 4, 13 and 14 agree with the GeneralsMD reset, firstStream and
closeAllStreams declarations. WorldBuilder and retail read the byte
at +0x14 in slot 4, conditionally call slot 14, then clear the byte.
Slot 23 sets it in both images (0x00106350 and 0x007E3AC0). Slot 13
reads the list head at VA 0x0141D3B8 in WorldBuilder and 0x0130B198
in retail. Slot 14 re-reads it through slot 13 after each stream close
at vtable offset 0x1C. BFME 1's insertion helper at 0x0081C420 owns the
list head. open-bfme-2 e2e999599 Code/GameEngine/Source/GameClient/
VideoPlayer.cpp and bfme2-rebuild d4b755ce6 src/Code/Libraries/Source/
VideoPlayer/VideoPlayer.cpp corroborate the loop and the conditional
reset with different slots and flag offset. The upstream Zero Hour
member list and unconditional reset would be wrong here.

The ten rows total 1,818 already matched bytes. tools/retail_relocs.py
identifies 53 HIGHLOW sites across them. All are COFF DIR32 sites. The
other seven DIR32 operands are FS-relative __except_list references to
zero. There are also 35 REL32 sites. tools/reloc_ledger.py resolves the
end cursor as vector+4. Its review still lists the legacy standalone
g_bfmeVideoTableEnd spelling at VA 0x0130B1A0.

## Player and interface lifetime

Retail VA 0x0112CC60 is a 24-slot interface table immediately before the
24-slot VideoPlayer table at VA 0x0112CCC0. Slot zero is 0x0081C530
in the interface and 0x0081C7C0 in the player. The interface constructor
0x0081C500 calls the SubsystemInterface constructor and installs CC60.
The complete destructor 0x0081C520 restores CC60 and tails to the
SubsystemInterface destructor. The deleting destructor 0x0081C530
calls exactly 0x0081C520. Together these identify the former Rva0081C500
and Rva0081C520TailDtor as VideoPlayerInterface, the type of the
TheVideoPlayer global. The existing 0x0081C520 pin agrees.

The deleting destructor 0x0081C7C0 calls 0x0081C590, which installs CCC0,
conditionally clears TheVideoPlayer, restores CC60 and chains to the
same base. The two tables share the five concrete inherited slots
2, 3, 6, 7 and 8. The player supplies the methods listed above.
VideoPlayerDestructorThunk.cpp emits all six lifetime bodies and both
tables together. The old Zero Hour no-argument constructor emitted two
23-slot tables. Retail uses three arguments at 0x0081C550, documented
in 007e4d40-movie-init.md. The GeneralsMD interface omits the subtitle
query. Neither BFME 2 donor supplies BFME 1's table layout.

## Video vector helpers

VideoPlayer::addVideo at 0x0081D2C0 passes a Video reference to
0x0081D280. This push_back constructs a 28-byte record via 0x0081C8D0
or calls 0x0081D160 to grow the vector. The latter constructs elements
at four sites through 0x0081C8D0 and calls 0x0081D0F0 to release the old
storage. This last call establishes _M_clear. The distinct vector
destructor with unwind state is 0x0081D040. The former 0x0081D0F0
object symbol was a duplicate destructor instantiation.

The placement construction helper 0x0081C8D0 calls 0x0081C6B0. This
copy constructor copies three narrow strings at offsets 0, 4 and 8
through 0x00887B60 and copies the scalar tail through +0x18. These
operations on the known Video vector refute the generated pair
instantiation and identify the former Open2Rec81C6B0. The uninitialized
copy and fill helpers 0x0081C940 and 0x0081C970 use this same
construction path and 28-byte stride. The 0x0081D280 push, 0x0081D160
growth and both uninitialized ranges previously used Rva0081D280Element.

VideoPlayer::removeVideo at 0x0081CF40 calls the single-element erase
at 0x0081CED0. Its assignment copy at 0x0081C730 calls 0x00887C90
for all three narrow strings. The pointer-dispatch wrapper 0x0081C920
calls the same body, formerly bfmeCopyVIA. Both 0x0081C9D0 and erase
use Video::~Video at 0x000C3410 through the 0x000167CF thunk.

The 12-byte GeneralsMD record could emit the pointer-dispatch and
destroy wrappers, but also emitted a 92-byte assignment copy where
retail has 125 bytes and an incompatible erase. Both wrappers now come
from the actual vector operations. The canonical BFME 1 header plus
_STLP_NO_EXCEPTIONS emits all eleven helpers in the player object.
No donor address, record size or compiler switch was carried over.

## Final table and relocation checks

The 31 rows in Libraries/Source/VideoPlayer/VideoPlayer.cpp total
2,960 bytes. The two tables in VideoPlayerDestructorThunk.cpp are
96 bytes each, with 24 relocations each. Following the compiler's
weak deleting destructor references and the forwarding jumps gives
48 matching targets, including the inherited and pure virtual entries.
The six lifetime bodies total 165 bytes. See video-library-audit.md
for the constructor, slot 23 correction, helper identities and counts.
