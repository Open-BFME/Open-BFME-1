# Four startup functions named by the thunk table and their tables

tools/ilt_oracle.py CONFIRMS every new name below exactly.

| RVA | New name | Old name | Evidence |
|---|---|---|---|
| 0x006426E0 | ?createNewGameResultsInterface@GameResultsInterface@@SAPAV1@XZ | ?make006426E0@@YAPAVGen00642300@@XZ | GameEngine::init calls it for "TheGameResultsQueue"; it allocates 0x80 bytes and runs the GameResultsQueue constructor 0x00642300 |
| 0x003BFC20 | ?LoadPostProcess@LivingWorldLogic@@UAEXXZ | ?run@Rva003BFC20@@QAEXXZ | slot 1 of the LivingWorldLogic Snapshot table 0x010EDBC8, through thunk 0x0003478E |
| 0x0033C9E0 | ?LoadPostProcess@ScriptEngine@@MAEXXZ | ?sync@Rva0033C9E0Owner@@QAEXXZ | slot 1 of the ScriptEngine Snapshot table 0x010E7A18, through thunk 0x00012E36 |
| 0x00097350 | ?cleanUpReplayFile@RecorderClass@@QAEXXZ | ?m@Gen_00097350@@QAEXXZ | GameEngine::execute calls it on TheRecorder; the body is one ret, as the reference's release build |

Both LoadPostProcess bodies are entered with the Snapshot base, 8 bytes into the
object, so their member offsets are 8 larger than the old address-derived views.
