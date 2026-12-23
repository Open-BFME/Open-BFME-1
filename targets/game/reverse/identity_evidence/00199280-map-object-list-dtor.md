# list<MapObject *> base destructor at ILT 0x0000E480

Retail 0x00199280 writes the "CastleTemplates" chunk and keeps its member list
in a local `_STL::list<MapObject *>`. The elements are the MapObject pointers it
walks through the +0x04 next link. At the early return (+0x423) it calls ILT
0x0000E480, which jumps to 0x00194DA0: a 66-byte list base destructor (clear,
then free the 12-byte node). The row there, tg_00194da0, is an address-token
alias whose object symbol is the `list<int>` spelling of the same template; it
does not claim a real name for the body.

`ilt_oracle check` of the name at 0x0000E480: CONFIRMED (exact), p_false 1.30e-03.

pin-identity-override: ??1?$_List_base@PAVMapObject@@V?$allocator@PAVMapObject@@@_STL@@@_STL@@QAE@XZ 0x0000E480 caller=0x00199280 early return of the matched CastleTemplates writer destroys its local list of MapObject pointers here
