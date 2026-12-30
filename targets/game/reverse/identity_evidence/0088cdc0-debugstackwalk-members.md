# DebugStackwalk constructor and accessors, DebugIOOds::Read

Donor revisions: open-bfme-2 e2e999599, bfme2-rebuild d4b755ce6. Reference: Zero
Hour GeneralsMD/Code/Libraries/Source/debug (debug_stack.cpp, internal_io.h).

Facts from the BFME 1 retail image:

| RVA | Size | Body | Identity |
| --- | --- | --- | --- |
| 0x0088CDC0 | 12 | push esi / mov esi,ecx / call 0x0088C550 / mov eax,esi / pop esi / ret | DebugStackwalk::DebugStackwalk |
| 0x0088CDE0 | 6 | mov eax,[0x01336E80] / ret | DebugStackwalk::GetDbghelpHandle |
| 0x0088CDF0 | 6 | mov al,[0x01336E7C] / ret | DebugStackwalk::IsOldDbghelp |
| 0x0088F9E0 | 5 | xor eax,eax / ret 8 | DebugIOOds::Read |

- 0x0088C550 is the matched InitDbghelp body. Zero Hour's constructor does
  nothing but call InitDbghelp; Debug::Debug (0x00889370) calls 0x0088CDC0 on
  its stackWalk member and nothing else constructs one.
- The three bodies lie between GetSymbol (0x0088C960) and StackWalk
  (0x0088CE00), in the order Zero Hour's debug_stack.cpp defines them.
- Debug::PostStaticInit (0x0088AF60) calls 0x0088CDF0 where Zero Hour calls
  IsOldDbghelp and passes 0x0088CDE0's result to GetModuleFileName where Zero
  Hour passes GetDbghelpHandle.
- The DebugIOOds vtable is at RVA 0x00D35060 (installed by Create, 0x0088FA10).
  Slot 1 reaches 0x0088F9E0, between Delete (0x0088F970) and EmergencyFlush
  (0x0088F9F0) of the same class. Zero Hour's slot 1 is
  `int Read(char *, int) { return 0; }`. Its former spelling,
  CComModule::Init, was a gen-alias on an identical body in GameEngine.cpp.

Inference: the names are Zero Hour's; exact bytes alone would not prove them.
