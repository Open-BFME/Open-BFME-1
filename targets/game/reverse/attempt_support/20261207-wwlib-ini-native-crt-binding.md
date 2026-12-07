# WWLib INI native CRT import binding, 2026-12-07

`game/Libraries/Source/WWVegas/WWLib/ini.cpp` requested two CRT import names
that BFME1 does not import. Its own matched retail instructions prove all
six emitted duplication calls read VA01359308, MSVCR71.dll!_mbsdup, and both
case comparisons read VA0135933C, MSVCR71.dll!_strcmpi. Native
`import_binding.plan`, complete COFF relocation counts and matched-site counts
agree:6+2 sites; no affected reference lies outside a matched row. These are
native IAT identities, not semantic guesses from the old strdup/stricmp names.

Use the canonical VC7.1 declarations: add `<mbstring.h>`, spell the comparison
calls `_strcmpi`, and pass explicitly converted unsigned-byte strings to
`_mbsdup`, converting its returned byte pointer to the existing char-pointer
interface. Seven source duplication expressions produce the six emitted sites.
No wrapper, pin, alternate-name directive, runtime stub, provider selection
exception, ledger change or shared-header change is added.

## Provenance and ruled-out adaptations

Base cb56f8e9862ce88ac82ec2fbcfb7686a4a47bb45. Official BFME2 reference master
was refreshed on2026-12-06 and remained clean at
e2e99959950e6eebfe1ced5663aa05de320afc52.
`reverse/attempt_support/import-bindings-link-20261021/readme.md` documents
its target-specific native-slot repair and recycler's stricmp/_strcmpi binding.
BFME2's `Code/Libraries/Source/WWVegas/WWLib/ini.cpp` instead requires a direct
strdup call, not BFME1's FF15/_mbsdup route; that declaration policy is not copied.
BFME1's `20261111-runtime-import-setup.md` independently establishes that this
image imports _strcmpi, not _stricmp. BFME1's own PE import directory and all
native operands establish the two actual DLL/name/slot identities here.

## Validation and precise limits

Normal `build.cmd` verifies209/209 existing rows,57 literals+7 empty refs,
2 floats and127 DIR32 sites, with0 baselined body-guard findings. The row-size
sum15023B is retained existing coverage. The linking metric is14133B after
merged intervals/lane filtering/removing0xCC; it is not the historical census's
15005B and is not new authored function coverage.

The complete normal COFF graph has462 ordinary nodes before and after. After
only the two explicit IAT-target renames, every byte, relocation offset/type,
section flag, COMDAT selection/association, local label position, FPO/EH/CRT
record and directive agrees. No defined node/code/data is added or removed.
The18 existing deleting-destructor weak routes are unchanged. Only two UNDEF
names change. Native import classification and `verify_object` accept all17
imports and the source's6+2 witnessed bindings.

One normal full-current refresh rebuilds1485 genuinely stale/missing TUs and
checks2400 data rows, then rejudges23007 current objects. The source's BEFORE
has only unresolved __imp__strdup/__imp__stricmp, with no stale/unknown/other
blocker. A narrow normal AFTER preview reports LINKS0->14133B. Currentness,
all-object generations, actual import-library providers and all affected global
consumers are fenced again after normal commit hooks in the author diagnostics.
These are refreshed native previews, not a new MAP census/image or runtime proof.

An optional additional `import_binding.strict_link` diagnostic fails identically
before and after on existing `/include:___DebugIncludeInLink1`: its isolated
non-import-stub inventory misses directive-only roots. The actual current graph
has one unchanged strong provider in `game/Libraries/Source/debug/debug_debug.cpp`.
The source's directive is unchanged. No private stub-list/tool change or invented
PASS receipt repairs that diagnostic. It remains FAIL separately from the normal
source-build/commit/link-preview admission. No gate-read import pin is changed:
AGENTS's sole writer applies to __imp_ PIN writes, so this source-only correction
does not substitute for or bypass a pin-writing refusal. Native PE/library and
actual production-provider evidence establish the source binding instead.

Credit: exactly1 linking item;0 recovered original functions,0 data-owner tasks,
0 new exact C++ bytes,0 new storage, and no full-image/runtime claim. The separate
Contains emission hypothesis is banked with0 credit and leaves source unchanged.
