# 0x0035A2A0 / 0x0035A060 unique-name helpers — cluster session 2026-12-06

Status: NOT exact. Both helpers went from 68 to 48 non-relocation diffs (350/350 B,
shape 0.958/7 -> 0.975/5). Each helper now gets this result compiled in the same TU
as its caller. Both callers stay EXACT in those TUs:
- build/wf/0035a2a0-cluster/best_pair_df10_a2a0.cpp
  - ?rvaUniqueName0035a2a0@@YAXPAVRva0035A220Owner@@PAVAsciiString@@@Z @0x0035A2A0: 350/350, 48 diffs, 0.975
  - ?parse@Rva0035DF10ScriptParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z @0x0035DF10: EXACT 227
- build/wf/0035a2a0-cluster/best_pair_dd40_a060.cpp
  - ?rvaUniqueName0035a060@@YAXPAVRva00359FE0Owner@@PAVAsciiString@@@Z @0x0035A060: 350/350, 48 diffs, 0.975
  - ?parse@Rva0035DD40GroupParser@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z @0x0035DD40: EXACT 363
Helper-only reference-param form: best48.cpp. Probe log: results.jsonl (266 lines).

## New lever (the attractor wall is broken)
Write the bounds check in the inlined loop lookup as a named BEGIN iterator plus a named
COUNT taken from the iterator difference:

    unsigned int nameIndex = table->findNameIndex( name );
    std::vector<int>::const_iterator begin = table->m_nameIndexes.begin();
    unsigned int count = table->m_nameIndexes.end() - begin;
    if ( nameIndex < count ) { int recordIndex = table->m_nameIndexes[nameIndex]; ... }

With that, the donor's argument-form loop `candidate.format("%s %d", name.str(), ++suffix)`
keeps the table in EBX, zero in ESI and the record index spilled. The loop top
(+0x45..+0x95) is now byte-exact. That is the retail shape the two earlier attractors
could not reach together.
Count spelling decides the attractor (all arg form):
- named iterator-difference count, begin local first: 48 (`const int*`, `iterator`,
  `const_iterator`, `int`/`size_t` count and `begin[n]`/`v[n]` indexing are all the same)
- named `end()-begin()`, no begin local: 50 (end is loaded first)
- unnamed `size()` in the if: 249. This one gives retail's find registers (begin ECX,
  end EDX, rec*20 in EBP, thisLen in EAX) but the table falls out of EBX.
- named `count = size()`, `size()` after a begin local, or a casted unnamed difference: 252

## Remaining 48 bytes (one decision, two places)
1. After findNameIndex, retail has begin=ECX/end=EDX (`sub edx,ecx`). Ours has
   begin=EDX/end=ECX. That makes the record index land in EAX, so the offset coalesces
   into EAX. The compare temporaries then rotate: ours has thisLen EDX, thatLen/result
   EBP, offset EAX; retail has EAX, EDX and EBP. The spill store and the candidate load
   also reorder at +0xAA..+0xB8.
2. Tail `name = candidate`: retail does `mov ecx,[esp+30]; lea eax,[esp+10]; push eax`.
   Ours does `lea ecx,[esp+10]; push ecx; mov ecx,[esp+34]`.
Every spelling that names count puts begin in EDX. Only an unnamed size() puts it in
ECX, and that loses the attractor.

## Inert in the 48 configuration (do not retry)
- Function-template or class-template lookup or compare.
- Lookup as a member of the table, a member of the owner, or an owner forwarder.
- Compare spellings: ternary, `if(c)`, inline min, pointer params, swapped params,
  member on Record, `!cmp`.
- Record-index forms: `const`, split declaration, named record-name reference,
  `*(n+begin)`, `n[begin]`, CSE re-read of `begin[n]` for -1, `begin()+i` for the
  released read, find-id/-1 split (donor/0x359CE0 style).
- Helper-level forms: declaration order (changes slots only), table local or not,
  early return, `for(;;)`, `name.set`, `*name =`, alias, StringBase cast set, the
  `text =` in-arg assignment, `int number = ++suffix`, a pre-increment statement.
- Element types: long, unsigned, void*.
- Flags: /G5 /G6 /Ob1 /Ox /GS /Og... (all inert); /G7 and /O1 are much worse.
- Diagnostics (not landable): volatile record index; removing the compare (begin stays
  EDX even then).

## Next ideas
- Find a count spelling that is named, which keeps the attractor, but where the minuend
  takes EDX, or a non-named form that still keeps the table in EBX.
- Possibly a different container member (an STLport member that wraps size, or a
  derived vector class).
