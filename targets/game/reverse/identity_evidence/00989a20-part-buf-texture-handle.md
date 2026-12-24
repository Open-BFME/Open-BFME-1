# The handle class in part_buf.cpp is BfmeHandleCX

`ParticleBufferClass`'s copy constructor (0x00989A20) receives four texture
handles by value. The file called their class `RefCountedHandle`, a local name.

- The unwind map of 0x00989A20 destroys the four temporaries in the fragments
  0x00C5FDFE, 0x00C5FE11, 0x00C5FE2F and 0x00C5FE55. Each one jumps to the
  thunk 0x00030652, which leads to 0x0005CC00.
- 0x0005CC00 is the matched destructor `??1BfmeHandleCX@@QAE@XZ`
  (TextureHandleDestructor.cpp): a null guard and a tail call to
  `TextureClass::Release_Ref`. Retail has other copies of this body, so the
  address identifies the class.
- Our object lists the same four cleanups in the same states.

The two getters that return the handle keep their address-derived owners; only
the return type is respelt.
