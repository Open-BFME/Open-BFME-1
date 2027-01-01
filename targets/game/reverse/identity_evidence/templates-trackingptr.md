# templates/templates_trackingptr.h

A TrackingPtr is an entry in a list that its object keeps: the object at +0, the previous entry at +4, the next at +8.
The object has the first entry at +0x98 and the last at +0x9C.

Established:

- BFME 1's WorldBuilder names z:\lotr\code\libraries\source\templates\templates_trackingptr.h in four functions.
  Each checks for a null object; one adds the entry at the end of the list (line 0x65), one takes it out (0x74).
- BFME 2's WorldBuilder (workshop-vanilla-1.06) names the class and the functions in its __FUNCTION__ texts:
  TrackingPtr<class FXParticleSystem::ParticleSystem>::AddTrackingPtr, ::RemoveTrackingPtr and ::operator->'.
- BFME 1's thunk table (tools/ilt_oracle.py) confirms, for TrackingPtr<FXParticleSystem::ParticleSystem>:
  the constructor from a pointer 0x005C2110, the copy constructor 0x005C2170, the assignment 0x005C21D0, the
  destructor 0x001DA440, the private RemoveTrackingPtr 0x001DA3F0, _List_base::clear 0x005C5CE0, vector::push_back
  0x006FA960, __copy 0x006FA270 and __destroy_aux 0x006FA420. The names used before fit none of these.
- The class has a default constructor of its own. It clears the object, the previous and the next entry in this order
  (0x005C3B30, 0x005C37E0, 0x00603520, W3DTankDraw's and Particle's constructors); the one from a pointer clears the
  next entry first. It is always expanded.
- The thunk table also confirms FXParticleSystem::ParticleSystem::getSlave 0x0060BB60, returning a TrackingPtr, and
  the body matches with this type.
- It confirms FXParticleSystem::ParticleSystemManager::findParticleSystem 0x005C3B30 too, returning a TrackingPtr, with
  a ParticleSystemID of the same namespace. The body matches with these types and reads the system's ID through
  operator->, null check included.
- One template compiles to retail's bytes for all of them that have a row here.

Not established:

- The names of the members and of the two list fields in the object.
- operator-> is declared only. With a null object it returns what 0x005CFF50 supplies, whose name is not known.
- The function at 0x005C2240 takes the entry out and clears the object as well. 46 names tried (each as private,
  protected and public) fit nothing; it keeps its name BfmeNodeZK::bfmeLeaveZK.
- The home of the ledger's copies. FXParticleSystem.cpp is a file that WorldBuilder names, but as templates they can
  have come from any source that uses them.

Some sources keep a class of their own on top of the template, because their functions' names use it.
LivingWorldEyeTowerDestructor.cpp keeps a plain stand-in: retail's destructor there does not take the entry out.
