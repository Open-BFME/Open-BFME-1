# FrameDataManager's destructor and deleting destructor are public

Retail was linked `/INCREMENTAL`, so every external function defined in a
command-line object owns a 5-byte `jmp` thunk at `0x401005 + 5*slot` and the
thunk order fixes the linker hash bucket of the decorated name. `tools/ilt_oracle.py`
tests a name against that window (window/B ~ 2.5e-4 per name, measured 6.2e-4).

Measured at the two bodies of `game/GameEngine/Source/GameNetwork/FrameDataManager.cpp`:

| name | rva | verdict |
| --- | --- | --- |
| `??1FrameDataManager@@UAE@XZ` | 0x00670540 | CONFIRMED p=5.87e-04 |
| `??1FrameDataManager@@MAE@XZ` | 0x00670540 | CONTRADICTED (outside slots 54414:32005-32013) |
| `??_GFrameDataManager@@UAEPAXI@Z` | 0x006708F0 | CONFIRMED p=1.44e-03 |
| `??_GFrameDataManager@@MAEPAXI@Z` | 0x006708F0 | CONTRADICTED (outside slots 34180, 36686) |

So the class's destructor is public in BFME's translation unit, not protected.
The TU-local class view moves `virtual ~FrameDataManager()` from `protected:`
to `public:` (a following `protected:` label keeps the data members where they
were), and both rows and their baseline keys follow.

`tools/ilt_repair.py apply --kind tu-access` (expected false 2.94e-03) performed
the edit; `./build.sh`-equivalent `tools/build.py game/GameEngine/Source/GameNetwork/FrameDataManager.cpp`
reports both bodies byte-identical, so nothing about the emitted code changed --
a 30-byte scalar wrapper stays 30 bytes.
