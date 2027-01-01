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

The create functions, all in FXParticleSystem and with a ParticleSystemTemplate that is not const:

- ParticleSystemManager::createParticleSystem 0x005C3A30 and the static ParticleSystem::Create 0x005C33E0, which builds
  the system; both bodies match with these types. ParticleSystemManager::createAttachedParticleSystemID 0x005C3A90. For
  the first and the last, one of 6 and one of 72 natural spellings fits; for Create, one of 90 names tried.
- ParticleSystem's constructor 0x005CF850 is private there. Its row keeps the global class for now, so Create calls it
  through a view of that class.

Leads, not applied. The thunk table confirms these names as well; the same spellings in five invented namespaces gave
one hit in 4545:

- 0x005CF850 ??0ParticleSystem@FXParticleSystem@@AAE@PAVParticleSystemTemplate@1@W4ParticleSystemID@1@_N@Z
- 0x005CE090 ??1ParticleSystem@FXParticleSystem@@UAE@XZ
- 0x005D0D70 ?DoXfer@ParticleSystem@FXParticleSystem@@MAEXAAVXfer@@@Z
- 0x005CB570 ?GetSnapshotName@ParticleSystemManager@FXParticleSystem@@MAEPBDXZ
- 0x005BE130 ?attachToDrawable@ParticleSystem@FXParticleSystem@@QAEXPBVDrawable@@@Z
- 0x005BE170 ?attachToObject@ParticleSystem@FXParticleSystem@@QAEXPBVObject@@@Z
- 0x005C3630 ?computeParticleVelocity@ParticleSystem@FXParticleSystem@@QBE?AUCoord3D@@PBU2@@Z
- 0x005C1FB0 ?destroy@ParticleSystem@FXParticleSystem@@QAEXXZ
- 0x005C3C80 ?destroyAttachedSystems@ParticleSystemManager@FXParticleSystem@@QAEXPAVObject@@@Z
- 0x005C3C10 ?destroyParticleSystemByID@ParticleSystemManager@FXParticleSystem@@QAEXW4ParticleSystemID@2@@Z
- 0x005C9F90 ?findTemplate@ParticleSystemManager@FXParticleSystem@@QBEPAVParticleSystemTemplate@2@ABVAsciiString@@@Z
- 0x005BD550 ?getParticleCount@ParticleSystem@FXParticleSystem@@QBEIXZ
- 0x005BDDB0 ?getPosition@ParticleSystem@FXParticleSystem@@QAEXPAVCoord3D@@@Z
- 0x005BD580 ?getPriority@ParticleSystem@FXParticleSystem@@QBE?AW4ParticlePriorityType@2@XZ
- 0x005BE6C0 ?init@ParticleSystemManager@FXParticleSystem@@UAEXXZ
- 0x005BD500 ?isDestroyed@ParticleSystem@FXParticleSystem@@QBE_NXZ
- 0x005BD510 ?isSaveable@ParticleSystem@FXParticleSystem@@QBE_NXZ
- 0x00336560 ?isSystemForever@ParticleSystem@FXParticleSystem@@QBE_NXZ
- 0x005CECB0 ?newTemplate@ParticleSystemManager@FXParticleSystem@@QAEPAVParticleSystemTemplate@2@ABVAsciiString@@@Z
- 0x005BE770 ?removeOldestParticles@ParticleSystemManager@FXParticleSystem@@QAEHIW4ParticlePriorityType@2@@Z
- 0x005BDFA0 ?rotateLocalTransformY@ParticleSystem@FXParticleSystem@@QAEXM@Z
- 0x005BE060 ?rotateLocalTransformZ@ParticleSystem@FXParticleSystem@@QAEXM@Z
- 0x005BDE40 ?setLocalTransform@ParticleSystem@FXParticleSystem@@QAEXPBVMatrix3D@@@Z
- 0x005BDE00 ?setPosition@ParticleSystem@FXParticleSystem@@QAEXPBVCoord3D@@@Z
- 0x005C1F60 ?setSaveable@ParticleSystem@FXParticleSystem@@QAEX_N@Z
- 0x005BE120 ?setSkipParentXfrm@ParticleSystem@FXParticleSystem@@QAEX_N@Z
- 0x005BDD90 ?start@ParticleSystem@FXParticleSystem@@QAEXXZ
- 0x005BDDA0 ?stop@ParticleSystem@FXParticleSystem@@QAEXXZ
- 0x005D1140 ?update@ParticleSystem@FXParticleSystem@@UAE_NH@Z
- 0x00336570 ?getParticleCount@ParticleSystemManager@FXParticleSystem@@QBEIXZ
- 0x005C3590 ?setMaster@ParticleSystem@FXParticleSystem@@QAEXABV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
- 0x005C35E0 ?setSlave@ParticleSystem@FXParticleSystem@@QAEXABV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
- Two accesses fit and the table cannot tell which: 0x005CB560, 0x005C3740, 0x005BDEE0, 0x005BE6F0.

Not established:

- The names of the members and of the two list fields in the object.
- operator-> is declared only. With a null object it returns what 0x005CFF50 supplies, whose name is not known.
- The function at 0x005C2240 takes the entry out and clears the object as well. 46 names tried (each as private,
  protected and public) fit nothing; it keeps its name BfmeNodeZK::bfmeLeaveZK.
- The home of the ledger's copies. FXParticleSystem.cpp is a file that WorldBuilder names, but as templates they can
  have come from any source that uses them.

Some sources keep a class of their own on top of the template, because their functions' names use it.
LivingWorldEyeTowerDestructor.cpp keeps a plain stand-in: retail's destructor there does not take the entry out.
