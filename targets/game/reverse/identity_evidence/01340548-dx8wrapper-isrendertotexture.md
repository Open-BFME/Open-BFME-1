# 0x01340548 is DX8Wrapper::IsRenderToTexture

Established from BFME 1: the matched Set_Render_Target bodies at 0x009052B0,
0x00905470, 0x00906F10 and 0x00906FA0 write this one byte as the
render-to-texture flag. It is zero-filled in .data.

Carried from the WW3D2 source: dx8wrapper.h declares the member as a protected
static bool and dxwrapper.cpp defines it false. The private spelling the four
TU-local class views used (@@0_NA) had no definition; they now declare it
protected.
