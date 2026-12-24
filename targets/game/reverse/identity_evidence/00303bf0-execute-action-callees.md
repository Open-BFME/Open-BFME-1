# Two callees of ScriptActions::executeAction (0x00303BF0)

The dispatcher is a byte-exact C++ row in this change and calls both bodies directly through their ILT slots
with `ecx = this`, so both are ScriptActions members.

* 0x002EFDB0: case 215 passes a string and an integer. The older row spells the same body as a free
  `__stdcall` function, `doModifyBuildableStatus(void *, void *)`; the member spelling is the one in
  `ScriptActions.cpp` (`doModifyBuildableStatus( const AsciiString&, Int )`).
* 0x002F06A0: case 335 pushes two strings, and the body forwards them to view vtable slot +0x9C. Case 336
  calls 0x002F06C0 without arguments, which forwards to slot +0xA0. Enabling the slave mode takes a template
  name and a bone name, disabling it takes nothing, so 0x002F06A0 is the enable function. The older row names
  it `doC3CameraDisableSlaveMode( void )`.

pin-identity-override: ?doModifyBuildableStatus@ScriptActions@@IAEXABVAsciiString@@H@Z 0x002EFDB0 caller=0x00303BF0 case 215 of the dispatcher calls it as a member with a string and an int
pin-identity-override: ?doC3CameraEnableSlaveMode@ScriptActions@@IAEXABVAsciiString@@0@Z 0x002F06A0 caller=0x00303BF0 case 335 of the dispatcher calls it with two strings
