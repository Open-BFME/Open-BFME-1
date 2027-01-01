# templates/templates_referenceptr.h

Established:

- BFME 1's WorldBuilder names z:\lotr\code\libraries\source\templates\templates_referenceptr.h in 29 functions. Each
  checks m_obj != NULL, with line 0xCF (17 of them) or 0xD6, and returns the pointer, the object's first and only
  member read.
- BFME 2's WorldBuilder (workshop-vanilla-1.06) has the same path and __FUNCTION__ texts such as
  ReferencePtr<class AudioEventInfo const >::operator->' and ReferencePtr<struct PlayingAudio>::operator*'.
- BFME 1's thunk table (tools/ilt_oracle.py) confirms ReferencePtr<const AudioEventInfo> in the AudioEventRTS
  constructors with an ObjectID (0x000B4440) and a DrawableID (0x000B45E0), and ReferencePtr<PlayingAudio>, PlayingAudio
  being a struct, in a deque's erase (0x006A6F00). Of 816 names with other template names it confirmed none.

Not established:

- EA's names of the object's two counting functions. Add_Ref and Release_Ref are this repo's.
- The order of the steps in the assignment. Adding first and releasing second keeps the bytes of every source tried.
- The other three thin AudioEventRTS constructors: neither type fits the thunk table, so their names stay.
- erase at 0x006A6F00 keeps its name for now; its callers share dozens of names whose type is open.

In each converted source the type of the object keeps its own name. Pointers to textures and other WW3D objects are
not this class; WWLib has RefCountPtr for them.
