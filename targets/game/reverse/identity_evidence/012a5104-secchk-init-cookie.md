# `init_cookie`: the initializer-table entry of `secchk.obj`, retail VA 0x012A5104

## The problem

`__security_init_cookie` (0x009F7FC8, `security_cookie_init.cpp`) replaces the
compiled-in security cookie with an unpredictable value. Retail has no call to
it. The image holds exactly one pointer to it, at VA 0x012A5104 in `.data`, and
retail has no load configuration directory, so the Windows loader does not set
the cookie either. Startup reaches the function only through that pointer.

No recovered source carried the pointer. A program linked from the recovered CRT
sources therefore kept the compiled-in cookie 0xBB40E64E for its whole run.
Reproduced on 2027-01-02 with the CRT component test (`tools/component_link.py
crt`, which lands separately): the test program
read 0xBB40E64E after startup, and the link map had no
`___security_init_cookie` at all.

## Facts from the BFME 1 toolchain

`Vc7/lib/msvcrt.lib`, member `build\intel\dll_obj\secchk.obj` (4029 bytes,
SHA-256 67e9ad2929eaec6adeb3f70a2bc81836449933b3f8b394256e7e0db28cd337d2) holds
three pieces:

| Piece | Section | Size | Symbol |
|---|---|---|---|
| pointer to `___security_init_cookie` | `.CRT$XCAA`, flags 0xC0300040, one DIR32 | 4 B | `_init_cookie`, STATIC |
| failure reporter | `.text` | 49 B | `_report_failure`, STATIC |
| the check | `.text` | 14 B | `@__security_check_cookie@4`, EXTERNAL |

The cookie itself is `seccook.obj` and the initializer is `seccinit.obj`. Every
function compiled with `/GS` refers to `@__security_check_cookie@4`, which
selects `secchk.obj`; its `.CRT$XCAA` pointer then selects `seccinit.obj`.

## Facts from the BFME 1 target

- Retail `.data` VA 0x012A5104 holds 0x00DF7FC8, the VA of the matched
  `___security_init_cookie`. A scan of every section finds no other pointer to
  it and no `call` to it.
- The slot lies in the C++ initializer table: `__xc_a` is VA 0x012A5000 and
  `__xc_z` is VA 0x012A617C (`20261120-crt-initializer-sentinels.md`). It is the
  first non-zero slot after `__xc_a`, which is where `.CRT$XCAA` sorts.
- BFME 1 WorldBuilder is built the same way: its copy of the initializer is at
  RVA 0x007E2B32, the one pointer to it is at RVA 0x00F9A104, nothing calls it,
  and the image has no load configuration directory.
- The other two pieces are already matched rows: `_report_failure` (0x009F74C3,
  `security_cookie_report.cpp`) and `@__security_check_cookie@4` (0x009F74F4,
  `security_cookie_check.cpp`, landed 2026-12-30). Since that landing a link
  takes the check from source, so the native member and the pointer it carried
  are no longer selected.

## The repair

`security_cookie_check.cpp`, the unit that owns the check, defines the pointer
as the member does: `static`, named `init_cookie`, in `.CRT$XCAA`. Under the
unit's own flags the compiler emits a section equal to the member's in name,
size, flags, bytes, relocation and symbol; `tools/tests/test_security_cookie_init.py`
compares the two and checks that a link holds exactly one pointer to the
initializer. The check's 14 bytes are unchanged.

## Ledger

There is no row for the pointer. `tools/add_data_match.py` admits only symbols
with external storage, and the member's symbol is static. The initializer
tables' four delimiters have data rows; the entries between them belong to the
objects that contribute them (`20261120-crt-initializer-sentinels.md`).
A first attempt gave the pointer external linkage and an address-derived name
to obtain a row. That form is not the member's and was dropped.

## Component check

`tools/component_link.py crt` links the recovered CRT with a test program and
checks the entry two ways.

At run time the program reads the cookie after startup. It is no longer
0xBB40E64E, and the image has no load configuration directory, so Windows did
not set it.

Against retail, the `.CRT$XCAA` section is placed at RVA 0x00EA5104. Nothing
refers to an initializer-table entry, so no relocation in retail's code gives
its address. The evidence is the table: between the placed delimiters `__xc_a`
and `__xc_z`, that slot is the only one holding the address of the placed
`___security_init_cookie`, and no other section claims it. A table entry that
retail's table does not hold this way fails the component, because the linker
keeps the entry of every object it links.

Controls run on 2027-01-02, before and after the placement rule was added:

| Change to the entry | Without the rule | With the rule |
|---|---|---|
| none | PASS, entry reported "unplaced, not in the image" | PASS, entry matches at 0x00EA5104 |
| removed | FAIL: the program reads 0xBB40E64E | the same |
| moved to `.CRT$XIAA` | PASS, the same report | FAIL: linked, no retail evidence places it |
| pointed at `_setargv` | FAIL: the program reads 0xBB40E64E | FAIL for both reasons |

The other five components print the same report with and without the rule.
The rule does not place an entry that retail reaches through a jump or holds
more than once (retail's two RTC tables repeat one pointer 25 times); such an
entry fails until evidence for it is added.

## Donors

Open BFME 2 at e2e99959 and BFME2-Rebuild at d4b755ce have no `init_cookie` and
no `.CRT$XCAA` section in any source. Nothing is carried from them.

## Limits

The whole game's initializer order and linking are not measured here.
`tools/startup_tables.py retail` currently reports "delimiters not found" for
all four tables, because it reads the delimiters from a library-member row and
`_WinMainCRTStartup` is now a source row.
