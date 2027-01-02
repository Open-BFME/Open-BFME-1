# `_RTC_CheckEsp` at 0x009F7502 is source-owned, beside `_RTC_CheckStackVars`

## The problem

The row for `__RTC_CheckEsp` (0x009F7502, 35 B) named the toolchain's
`msvcrt.lib` member `..\build\intel\dll_obj\stack.obj` as its source. That
member (3929 bytes, SHA-256
df82d34b85b5b31b606f158fd9b7db335eb01fcf7e8fc5699876e2cd37d1c587) defines two
functions in two `.text` sections: `__RTC_CheckEsp` (35 B) and
`@_RTC_CheckStackVars@8` (90 B). The second is recovered as C++ in
`game/Libraries/Source/CRT/VS2003/RtcStack.cpp` (0x009F7525). A link that pulls
the member for `__RTC_CheckEsp` therefore gets `@_RTC_CheckStackVars@8` twice.
Reproduced on 2027-01-02: a test program compiled with the compiler's run-time
checks (`/RTC`), linked with the recovered CRT objects and `msvcrt.lib` and no
`/FORCE`, fails with LNK2005 on `_RTC_CheckStackVars`, defined by both
`RtcStack.obj` and `msvcrt.lib(stack.obj)`.

## The repair

`game/masm_dumps/RTC_CheckEsp.asm` defines `__RTC_CheckEsp`. With both halves of
the member owned by source, nothing selects `stack.obj`.

## Facts from the BFME 1 target and toolchain

- Retail bytes at 0x009F7502..0x009F7525: `jne +1; ret; push ebp; mov ebp,esp;
  sub esp,0; push eax; push edx; push ebx; push esi; push edi; push 0;
  push [ebp+4]; call 0x009F7889; pop ecx; pop ecx; pop edi; pop esi; pop ebx;
  pop edx; pop eax; mov esp,ebp; pop ebp; ret`. The call target is the matched
  `?_RTC_Failure@@YAXPAXH@Z` (0x009F7889, `RtcError.cpp`).
- The member's section is the same 35 bytes with one REL32 at +0x14 against
  `?_RTC_Failure@@YAXPAXH@Z`, and a static label `$esperror` at +3.
- Why assembly: the function's input is the caller's zero flag (set means the
  stack pointer compared equal), and its failure path returns with EAX and EDX
  as it found them. No C or C++ calling convention states either. This is
  compiler support code, called by code the compiler inserts for its run-time
  stack checks.
- The scoped gate matches the assembled body: 35 of 35 bytes, relocation on
  target.
- BFME 1 WorldBuilder has the same 35 bytes once, at RVA 0x00A2B17E, directly
  followed by `_RTC_CheckStackVars` at RVA 0x00A2B1A1. Retail has the pair the
  same way at 0x009F7502 and 0x009F7525: two halves of one member.

## Facts carried from the donor (a lead)

Open BFME 2 at e2e99959 holds the same body as
`Code/masm_dumps/RTC_CheckEsp.asm`, paired with its
`Code/Libraries/Source/CRT/RtcStack.cpp`. Its instruction text was adapted.
Its retail address (0x0075A5A2) and ledger row were not used.

## Limits

The row is assembly and earns no C++ credit. Linking of the whole game is not
measured here.
