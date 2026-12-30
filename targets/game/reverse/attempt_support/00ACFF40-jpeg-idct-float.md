# Floating-point IDCT at 00ACFF40

BFME 1 v1.03, Summer 2003 d3dx9.lib, obj\i386\jidctflt.obj. The
ledger extent is 4366 bytes through RET 14h, plus two alignment
bytes in the archive's .text section. A single library function,
no corresponding donor source or earlier attempt located. All 64
direct calls are to the same __ftol import jump at 00B0289E.
The name and signature come from the original archive. The first
two argument accesses establish +148h for the limiter and +50h for
the component float table. The four rotation constants come from
the original COFF relocations.

With VC 7.1 13.10.3077 /O2 /MD the ordinary column and row loops
compile to 1064 bytes. Writing the eight second-pass rows as
separate, equivalent macro expansions restores the unrolled
layout at 4364 bytes. Promoting the odd coefficient at +10h to
double for the first multiply restores the FLD / FILD / FMULP
sequence in the first pass and the full 4366-byte extent.
The trial now differs only in instruction scheduling at +A9..+D6
before resolving references. All 109 relocation positions and
types agree, including the 45 identical constant symbol names.
Moving the lifetimes of the first two odd coefficients and
varying which column products widen did not improve the schedule.

The reference 13.00.9178 compiler emits __ftol, while 13.10.3077
emits __ftol2 at each of the 64 conversions. These are different
targets. /QIfist abolishes the calls and makes the function 4654
bytes. /QIfist-, /G5, /G6, /G7, /GB, /O1, /Ox, /Og, /Ot, /Os,
/Op, /arch:SSE and /arch:SSE2 did not restore the reference.
The same runtime-helper difference is documented in
game/Libraries/Source/D3DX9/FXLVM.cpp. Check whether a supported VC 7.1 option can produce
the original helper before tuning the schedule further. Do not
substitute the other helper by changing a symbol pin.

The diagnostic source in targets/game/reverse/attempts/0x00acff40.cpp
uses local field views for probing. Reconcile these with the other
JPEG units before integrating. The archive provider remains in use.
