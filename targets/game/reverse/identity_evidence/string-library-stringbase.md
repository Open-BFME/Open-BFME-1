# Libraries/Source/string: StringBase.cpp

worldbuilder.exe names Libraries/Source/string/StringBase.cpp and StringBase.h. Retail and WorldBuilder
export StringBase's members, so their names and addresses are EA's own.

0x00887240 and 0x00887290 exchange two pointers passed by reference on the stack. They lie between
debugIgnoreLeaks and the two skipWhitespace bodies, one per character type. As an inline template that
StringBase::swap uses, the compiler emits both and pastes them into swap (0x0006F4E0, 0x004B22E0).
Neither image exports the helper, so its name is its address.

- 0x00887240: old name `?dup_00887240@@YAXXZ`, new name `??$Rva00887240Swap@UHeader@?$StringBase@D@@@@YAXAAPAUHeader@?$StringBase@D@@0@Z`
- 0x00887290: old name `?dup_00887290@@YAXXZ`, new name `??$Rva00887240Swap@UHeader@?$StringBase@G@@@@YAXAAPAUHeader@?$StringBase@G@@0@Z`

## The character helpers keep their names

The eight rows from 0x00886FC0 to 0x00887060 have the same ledger names before and after the
twelve files were joined. Each wraps one C runtime function: isspace, iswspace, tolower, towlower,
toupper, towupper, _vsnprintf and vswprintf. The separate files could not see the static helpers, so
their string functions named the C function directly. In one unit they call the helper, which calls
that C function, and their bytes are the same. No identity changes, and no original name is known.
