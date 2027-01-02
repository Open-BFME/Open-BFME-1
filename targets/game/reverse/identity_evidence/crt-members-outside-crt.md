# Four CRT members were filed outside Libraries/Source/CRT

Target: retail 1.03 unpacked `lotrbfme.exe`. The statically linked CRT sources
are in `game/Libraries/Source/CRT/`. Four more CRT members were recovered in
game directories, so the CRT library depended on them. They are re-homed to
`game/Libraries/Source/CRT/VS2003/`. No body, name, address or size changes.

| Member | RVA / VA | Was in | Now |
|---|---|---|---|
| `_XcptFilter` import stub, address-owned name `?Rva009F7EEC_XcptFilter@@YAHKPAX@Z` | 0x009F7EEC, 6 B | `GameEngine/Source/Common/XcptFilterImportThunk.cpp` | `XcptFilterImportThunk.cpp` |
| `_onexit`, `atexit`, `__onexitbegin`, `__onexitend` | 0x009F6E00 38 B, 0x009F6E26 18 B, VA 0x01357214, VA 0x01357204 | `WWVegas/WWDebug/AtexitThunk.c` | `AtexitThunk.c` |
| `_fmode` | VA 0x0134FBAC, 4 B | `GameEngine/Source/Common/Rva0134FBACFmode.c` | `Rva0134FBACFmode.c` |
| `_except_handler3` import stub | 0x009F6C50, 6 B | one body in `WWVegas/WWLib/Rva009F6C40ImportStubs.cpp` | `ExceptHandler3Import.cpp` |

## Facts from the BFME 1 target and toolchain

- The toolchain's `Vc7/lib/msvcrt.lib` defines each name. Its first linker
  member maps `__onexit`, `_atexit`, `___onexitbegin` and `___onexitend` to
  `build\intel\dll_obj\atonexit.obj`, `__fmode` to `xtxtmode.obj`, and
  `__XcptFilter` and `__except_handler3` to the `MSVCR71.dll` import objects.
  The same index names the members already in the CRT directory (`crtexew.obj`,
  `cinitexe.obj`, `seccook.obj`, `ehvecctr.obj`, `ti_inst.obj`, `stack.obj`).
- In retail they lie inside the CRT's own run. `_fmode` at VA 0x0134FBAC
  directly follows `_dowildcard`, `_newmode` and `_commode` (0x0134FBA0 to
  0x0134FBA8). `_onexit` and `atexit` at 0x009F6E00 lie between `type_info`
  (0x009F6CA4), the array unwind helpers (0x009F6D18) and the vector
  constructor iterator (0x009F6EE4).
- `_WinMainCRTStartup` (0x009F72C4) is the consumer of `_fmode`,
  `__onexitbegin`, `__onexitend` and the `_XcptFilter` stub. The recovered CRT
  sources reach `_except_handler3` through every `__try` they contain.
- BFME 1 WorldBuilder (`workshop-vanilla-1.03`) holds the same bodies, found by
  relocation-masked search, in one CRT run (RVAs): array unwind 0x007E1F34,
  `_except_handler3` stub 0x007E20EC, `_onexit` 0x007E223C, `atexit`
  0x007E2262, vector constructor iterator 0x007E22AA, `WinMainCRTStartup`
  0x007E2418, security cookie initializer 0x007E2B32, `_XcptFilter` stub
  0x007E2BB0.

Earlier notes that stay authoritative for each identity:
`009f7eec-import-stub.md`, `20261120-fp8-atonexit-members.md`,
`0134fbac-fmode.md`, `009f6c50-except-handler3-import.md`. They name the old
paths; this note records the new ones.

## Facts carried from donors (leads, not proof)

Open BFME 2 at e2e99959 keeps its `_XcptFilter` stub in its CRT directory
(`Code/Libraries/Source/CRT/XcptFilterImport.cpp`) under the real name. It
keeps `AtexitThunk.cpp` under `WWVegas/WWDebug`, where BFME 1 had it.
BFME2-Rebuild at d4b755ce has no source for these members. Zero Hour is built
with an older compiler and has no counterpart.

## Inference and limits

- The destination directory is a convention, not an EA path: EA did not ship
  the compiler's runtime as source, so `ea_evidence.csv` has no path for these
  rows and the placement lane has no rule for them. The basis is member
  identity: the library member that defines a public CRT name.
- The `_XcptFilter` stub keeps its address-owned name. `009f7eec-import-stub.md`
  records that a source defining `__XcptFilter` itself collides with the import
  library's stub in a strict link, so BFME 2's real-name spelling is not adopted.
- Linking is not measured here. `tools/import_binding.py check` passes for both
  import stubs at their new paths.
