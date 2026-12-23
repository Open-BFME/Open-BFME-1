# AssetList constructor used by the W3DDisplay image texture helper

The private helper 0x006F18F0, compiled inside the 0x006F21B0 unit, builds a local object at +0x83 through ILT 0x0002FB80, which jumps to 0x00143B20. It then passes that same local to 0x00141D00, the matched `AssetList::operator<<(const AsciiString &)`, and on to 0x009EBAC0, and destroys the pointer set at its start through 0x00140950. An object handed to an AssetList member as `this` directly after construction is an AssetList.

The layouts agree: 0x00143B20 (65 bytes) sets up a pointer set at +0, zeroes +0x0C and stores 1 in the byte at +0x10. The matched AssetList operators read and write those fields.

The existing row name for 0x00143B20, `BfmeList950B`, is a generated placeholder class with no evidence of its own.

pin-identity-override: ??0AssetList@@QAE@XZ 0x00143B20 caller=0x006F18F0 constructed local is the this pointer of the matched AssetList insert at 0x00141D00
