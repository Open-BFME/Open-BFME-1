# GlobalData's 36-byte light element: one placeholder name for two units

All facts come from BFME 1 retail 1.03 bytes and its thunk table.

- `??0GlobalData` stores thunks 0x00436E7B (constructor, body 0x00083440) and
  0x004128FA (destructor, body 0x00083450) for three `[6][3]` arrays of 36-byte
  elements at +0x224, +0x4AC and +0x734.
- `??1GlobalData` passes the same destructor thunk 0x004128FA for the same three
  members. The two units therefore describe one element class.
- `GlobalDataConstructor.cpp` named it `BfmeGdElem36`,
  `GlobalDataDestructor.cpp` named it `GdElemSlot`. Both are agent-made.
- `python3 tools/ilt_oracle.py check '??0GdElemSlot@@QAE@XZ' 0x00036E7B` says
  CONTRADICTED (p_false 3.26e-04), so that spelling cannot carry the paired
  constructor pin. `BfmeGdElem36` is a recognized placeholder and claims nothing.

The destructor unit adopts `BfmeGdElem36`. The class's real name stays open.
