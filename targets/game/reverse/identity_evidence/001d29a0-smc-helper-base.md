# The base ObjectSMCHelper's constructor cleanup destroys (0x001D29A0)

`Object::Object` builds `ObjectSMCHelper` inline. Retail's unwind state 15 (toState 14,
FuncInfo 0x00DF8070, handler 0x00C0971F, 36 states) destroys the finished base:

    00C09620  mov ecx, [ebp+14h]
    00C09623  jmp 0x0002514E          ; ILT -> 0x00256C60

## Why the base is not ModuleInterface

- 0x00256C60 stores three virtual tables, at +0x00, +0x0C and +0x10, before it goes on
  to 0x00047C53. The object destroyed has three polymorphic subobjects.
  `ModuleInterface` in this unit has one table and ends at +0x0C.
- States 18 and 27 destroy the `ObjectHelper` base of the recovery and weapon-status
  helpers through the same 0x0002514E, where `??1ObjectHelper@@UAE@XZ` is pinned.
- `ObjectSMCHelper.cpp` (constructor 0x001C54A0, destructor 0x002570C0, both matched)
  already derives the class from a base that holds the three interfaces and owns the
  destructor.

This unit cannot call that base `ObjectHelper`: here the name is the 12-byte first
subobject of the other helpers, which their recorded table names need. The base takes
the name already pinned at 0x0002514E, `??1Rva0002514EMultiBase@@UAE@XZ`.

`ModuleInterface` stays as the first subobject, so `??_7ObjectSMCHelper@@6BModuleInterface@@@`
and the other tables this unit emits are unchanged.
