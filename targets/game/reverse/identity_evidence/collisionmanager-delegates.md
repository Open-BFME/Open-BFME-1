# CollisionManager delegation through +0x0C

The BFME 1 constructor at 0x009A25B0 allocates 0xC070 bytes and stores
the implementation in the final word of the 16-byte facade. WorldBuilder
VA 0x00E26E9D constructs the same owner. Its destructor at 0x00E26F30
uses the pointer at +0x0C. The virtual update at game RVA 0x009A2560
loads ECX from that word and jumps to CollisionManagerImpl::Update.
All three delegates below have the same 3-byte load and 5-byte tail
jump. Each ends before the padding to the next 16-byte boundary.

* 0x009A2570 forwards to 0x009A2960. GameLogic::init (0x0038A1F0)
  calls it on TheCollisionManager with no argument. The implementation
  sets the axis count to two and requests a rebuild on change.
* 0x009A2590 forwards to 0x009A29A0 with one argument. The matched Object
  registration path at 0x001CA2E0 passes the interface at Object+0x70.
  The implementation checks slot +0x1C and installs a new 0xA4-byte
  record via slot +0x18. Keep the existing void pointer declaration.
* 0x009A25A0 forwards to 0x009A36F0 with one argument. The removal path
  at 0x001BF300 passes the same +0x70 subobject. The destination clears
  that association via slot +0x18 and returns with RET 4. Use the
  existing Rva009A36F0Param pointer type. The 0x0028B810 caller uses
  both the install and removal paths through TheCollisionManager.

The generated argument-free placeholders for the last two entries omit
the stack argument consumed by their targets. Keep the address in each
facade method name. The EA name of a target cannot name its wrapper.

WorldBuilder VA 0x01285EF0 supplies the collisionmanager_data.cpp path.
BFME2-Rebuild d4b755ce groups the corresponding delegates and constructor
at 0x00758210 through 0x00758250 in
`src/Code/Libraries/Source/collisionmanager/collisionmanager_data.cpp`
as placement hypotheses. Open-BFME-2 e2e99959 has the related data
unit under `Code/Libraries/Source/collisionmanager/`. GeneralsMD lacks
this library. Grouping the existing virtual update and these delegates
at the data path is a structural inference. The addresses, receiver
adjustments and stack conventions above are from BFME 1.

## Generated signatures

The three removed gen-shim rows use the same generator method name
`m` and a no-argument declaration. The addresses in their original
class names are preserved in the new methods. The common single-letter
name carries no evidence of an original EA spelling.
