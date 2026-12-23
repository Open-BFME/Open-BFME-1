# 0x001D9630: the decorated name doStuffToObj is contradicted

The body is Zero Hour's `GenericObjectCreationNugget::doStuffToObj` with BFME's additions, and
BFME 2 matches its own copy at 0x001F22A8 as
`?doStuffToObj@GenericObjectCreationNugget@@IBEXPAVObject@@ABVAsciiString@@PBUCoord3D@@PBVMatrix3D@@MPBV2@IH@Z`.

`tools/ilt_oracle.py check` contradicts that spelling at 0x001D9630 (p_false 4.6e-04), and the
public one the saved draft used. Private, protected and public access, const and non-const, and
the pointer, reference and integer variants of each argument were also tried. The few that fit
do so at the rate expected by chance and none is a plausible signature.

So the role is known and the BFME 1 decorated name is not. The row keeps the address-derived
method name `rva001D9630`, and the source comment records the Zero Hour name.

The `adjustVector` call goes to 0x001DA380, the file-static copy in
ObjectCreationList.cpp. The plain name `?adjustVector@@YAXPAUCoord3D@@PBVMatrix3D@@@Z` belongs to
the other copy at 0x00429350, so this source calls it `rva001DA380AdjustVector`.
