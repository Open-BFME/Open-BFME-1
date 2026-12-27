# 0x012D6DFC is ShaderClass::ShaderDirty, defined once

Zero Hour's shader.cpp defines `bool ShaderClass::ShaderDirty=true;` (protected).
Retail holds 01 at 0x012D6DFC. ShaderClass::Apply (shader.cpp) tests and clears
it, and Set_Shader and Invalidate callers in matched code test and set the same
byte. Shadow/Rva007BB060.cpp defined a second copy as Rva012D6DFCShaderDirty, so
a linked build would have set one flag and tested the other. The copy is gone
and its readers use the member's own name.
