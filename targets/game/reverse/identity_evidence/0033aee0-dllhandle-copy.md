# DllHandle load failure copy at RVA 0x0033AEE0

The BFME1 throw in FXParticleEditor_ctor.cpp uses ThrowInfo VA 0x01207858.
Its catchable type array at 0x01207844 has three entries. The first
record at 0x01207824 names LoadFailure in DllHandle via type descriptor
0x012B3CD8 (`.?AVLoadFailure@DllHandle@?A0x5ffd0d56@@`). Its 12-byte
object has a copy function at ILT VA 0x00421080, which jumps to VA
0x0073AEE0. The next entry at 0x01207804 names DllHandle::Exception
and points to a different copy at VA 0x0073AEC0.

Replace `?bfmeGoDWL@BfmeThingDWL@@QAEPAXPAX@Z` with
`??0LoadFailure@DllHandle@?A0x5ffd0d56@@QAE@ABV012@@Z`. The 26-byte extent through
ret 4 is unchanged. ECX is the destination and the stack argument is
the source reference. The call at +8 uses MSVCR71 slot 0x01359210
for the exception copy constructor. The following store installs
the table at 0x010E75B4. Its two entries are ILT 0x00435139 to
the deleting destructor at RVA 0x00339060 and the exception::what
import stub at 0x00DF6F58. The default construction at RVA 0x00339040
and the FXParticleEditor throw site use this same table.

Open-BFME-2 e2e99959950e, Code/GameEngine/Source/GameLogic/ScriptEngine/
ScriptEngine_DllHandleExceptionCopies.cpp, corroborates the nested
classes. Its folded table and link alias do not apply. This local view
models the inlined intermediate copy using the common exception base
and preserves the distinct BFME1 table. BFME2-Rebuild d4b755ce6711
has no matching copy helper. No donor addresses or aliases are used.

The full anonymous namespace tag comes from the retail type descriptor.
The ILT oracle confirms the complete decoration exactly. Omitting that
tag gives a contradicted name even though the instructions still match.
