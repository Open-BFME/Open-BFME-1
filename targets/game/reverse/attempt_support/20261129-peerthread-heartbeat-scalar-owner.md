# PeerThread heartbeat interval: one physical scalar owner

One data-owner task: the existing accepted `extern unsigned
s_heartbeatInterval;` in PeerThread_ThreadFunction.cpp becomes `unsigned
s_heartbeatInterval = 10000;`. One new4B initialized COFF scalar and one
newly admitted4B data row. No function body, name, type, include, header,
source flags, function row, pin, alias or DIR32 record is changed.

## Independent BFME1 evidence

The actual BFME1 loader image places bytes10270000 at writable .data
VA012B9668, exactly unsigned10000. The full5508B emitted parent extent
starting at RVA0064FB90 has exactly one literal operand for this cell,
at+5219 (0x1463). Original WINMM!timeGetTime is called through the IAT;
ECX receives the previous heartbeat, EDX loads this4B interval, the
original adds EDX,ECX and compares EAX,EDX with unsigned JBE. The existing
source uses the same unsigned timer expression before peerStateChanged.
The existing exact DIR32 name is the sole record at this cell; no matched
datum overlaps. Original startup section bytes establish initializer,
not identity by a zero run or guessed layout.

The accepted parent identity is established by ILT0002C6EC, constructor
and vtable slot8 and its5316B main boundary, with existing catch rows and
the full5508B emitted extent explained in identity_evidence/
0064fb90-thread-function.md and0064fb90-peerthread-catch.md. The current
ordinary control build passes both actual source rows and the main's full
EH/body guard. The old re_attempts50247 register/DIR32 inconsistency is
historical: current original cell, original operand, current DIR32, later
accepted body and normal build independently agree. No pin was retagged.

## Donor and choice

Official archived BFME2 donor remains e2e99959950e6eebfe1ced5663aa05de320afc52;
the successful official freshness check27Nov17:52UTC is within72h of this
task. Code/GameEngine/Source/GameNetwork/GameSpy/Thread/PeerThread.cpp:279
defines `static UnsignedInt s_heartbeatInterval=10000`, and2544 uses the
same elapsed heartbeat expression. Its source history and current file
were inspected. GeneralsMD's PeerThread.cpp96/1735 agrees. Those provide
role/unsigned/initializer context; original address and operand are
independent BFME1 evidence. Existing BFME1 reconstruction linkage is
retained; EA's original external linkage, a new class/layout, donor
addresses, anchors, compiler overrides or donor build inputs are not
claimed or transferred. BFME2's whole PeerThread TU is not substituted
for the accepted BFME1 split source.

Current linking-first next/near and donor-provider packets were inspected.
The unchanged aiMoveToPosition/EH/ScriptActions and Rva008B4630 ownership
prerequisites were not retried. Earlier BuffLogic/NetConn/UI/DX8/shader/
Mouse data families were already admitted. SnapshotActivated was rejected
before modification because its real member is private and ordinary
sizeof admission deliberately refuses that access; no alternate access
route was introduced. The present real missing scalar owner is selected
without projecting a whole-file link gain.

## Normal admission and complete emitted-object delta

Normal build.cmd control and candidate each pass2/2 matched source rows,
retaining5397 row bytes, plus all35 literals,21 empty-string references,
71DIR32 references, source claims and body/EH guards. Native
add_data_match proves sizeof4, allocation extent4 and original initializer
10270000 under the unchanged real source compiler context. All original
source rows remain unchanged; these checks receive no new function credit.

The complete runtime graph has936 nodes before
and after;935 old nodes are exactly preserved.
The sole changed .data node grows8->12B. New unsigned10000 is at+0;
existing qr2Sock=-1 and SECONDS_PER_LOGICFRAME_REAL bytes8988083d retain
their bytes and move+4 to offsets4/8. This measured relocatable placement
change is not whole-object equality or final retail placement. The sole
undefined-to-defined transition is the real interval symbol. No new
function, undefined dependency, weak route or COMDAT/CRT initializer is
added. Every old code/EH/CRT/RTC/FPO/SafeSEH/directive/relocation node stays
exact; only CodeView .debug$S/.debug$T are excluded. All compiler-local
positions/types/owners are preserved; numerical label renames, if any,
are enumerated in the diagnostic proof rather than retagged in a ledger.
This is preservation relative to the actual current control object: old
unplaced/helper COMDATs are not newly proved to match retail. Existing
native wrong-selected/duplicate/COMDAT and other unresolved debt remains
outside this scalar repair and is recorded in the before/after receipts.

The normal current native baseline covers22997 objects with
missing0/stale0 and no strong, COMMON or COMDAT provider of the exact
accepted scalar name. Posthook normal incremental native refresh requires
every other object to remain byte-identical and all actual inputs current;
its result is required before publication. The old census
{'date': '2026-11-21 10:53', 'commit': '42237e2367'} is a frozen selection reference and refreshed preview,
not a new MAP census. No new linked bytes, complete executable/image
placement, startup, crash, memory, speed or runtime execution is claimed.

Diagnostics: W:/OpenBFME/diagnostics/one-per-project-20261129-1518/bfme1.
Tracked receipt binds original reads, admission, builds and complete
precommit proof. Final frozen manifest binds exact committed source,
normal hooks, posthook provider/currentness, and both progress checks.

Sicher: original4B scalar/access, ordinary admission and measured scoped
object facts. Full image and runtime effects remain unproven.
