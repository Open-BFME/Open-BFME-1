# TaintManager facade name and weak destructor relocation

Tested on f2f45a1578. The 143-byte retail constructor at 0x00880F00
is called from GameEngine::init at 0x00079060 for TheTaintManager.
Registration at 0x00074D50 and the Snapshot name at 0x00880FB0 agree.
See ../identity_evidence/taintmanager-grid.md for both base layouts and
the editor matches. The evidence supports renaming Rva00880F00Subsystem
to TaintManager. The name is still blocked at the data gate.

The private MSVC 7.1 trial moved the complete declaration from
TaintManager.cpp to a shared TaintManager.h after SubsystemInterface,
with Snapshot second and TaintManagerImpl *m_data at +12. Use the same
class in game_engine_subsystems.h and GameEngineInit.cpp, where the
allocation becomes new TaintManager without a cast. The matched flags
in TaintManager.cpp and GameEngineInit.cpp reproduced all ten facade
bodies and the 7,322-byte caller outside relocation fields. The resulting
class size was 16. BFME2-Rebuild d4b755ce include/GameLogic/BfmeTaintManager.h
and Open-BFME-2 e2e99959 Code/GameEngine/Source/Common/GameEngineInit.cpp
use 20 bytes in BFME 2, too large for the BFME 1 allocation.

The old qualified vtable names in dir32_addresses.csv require verified
replacement owners before tools/dir32_record.py can retire them.
tools/add_data_match.py accepted ??_7TaintManager@@6BSnapshot@@@ at VA
0x01132B44, all 16 bytes and four relocations. For the 36-byte table
??_7TaintManager@@6BSubsystemInterface@@@ at VA 0x01132B54 it reported
`+0x0: relocation to TU-local ??_ETaintManager@@UAEPAXI@Z cannot be placed`.
The actual COFF record in that trial was symbol 52, storage class 105
(weak external), auxiliary search mode 2, default symbol 51
??_GTaintManager@@UAEPAXI@Z (external). That scalar deleting destructor
is retail RVA 0x00881180. Slot zero contains VA 0x00C81180.
The data verifier checks for ordinary external storage before consulting
the resolver. The weak pin cannot settle that check. Revisit when the
data verifier can prove this weak selection. The trial, including the
first data row, was reverted. Neither DIR32 record changed.
