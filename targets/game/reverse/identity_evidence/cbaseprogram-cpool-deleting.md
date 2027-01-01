# CBaseProgram CPool Deleting Destructor Identity Evidence

`0x00A6B7C9` is currently registered as the address-derived alias `??_GRva00A6B7C9SizeOptDeleting@@UAEPAXI@Z`.
In `CBaseProgram::CopyPool` (`0x00A6BBBB`) and `CBaseProgram::AddPool` (`0x00A6BAB5`) from `inputs/vendor/d3dx9/d3dx9.lib` (`obj\i386\cbaseprogram.obj`), both functions allocate `0x34` bytes with global `operator new`, construct `CPool`, call `CPool::Initialize`, and on failure directly `call 0x00A6B7C9` with `push 1; mov ecx, esi`.

Under MSVC 7.1 `/O1 /MD /GX- /Ob0`, deleting a non-virtual-dtor `CPool` emits that exact direct call to `??_GCPool@D3DXShader@@QAEPAXI@Z` at `0x00A6B7C9`, matching both `CopyPool` (75/75 B) and `AddPool` (87/87 B) byte-for-byte.

pin-identity-override: ??_GCPool@D3DXShader@@QAEPAXI@Z 0x00A6B7C9 caller=0x00A6BBBB CBaseProgram::CopyPool in d3dx9.lib calls 0x00A6B7C9 directly as CPool scalar deleting destructor under /O1 /Ob0
