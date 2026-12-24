# 0x000600F0: _WinMain@16, 1,362 bytes

Name. The original CRT object `crtexew.obj` (`_WinMainCRTStartup`) calls
`_WinMain@16` at +385. In retail that call reaches ILT 0x0004AC0A, a jump to
0x000600F0. The body keeps an EBP frame and returns with `ret 10h`, the four
stdcall words of WinMain.

Extent. The old rows split one body: a 1,356 byte dump at 0x000600F0 and the
6 byte getter `?Rva0006063CGet@@YAPAXXZ` at 0x0006063C. Retail's own exception
tables join them:

- the prologue pushes handler 0x00FF277C, which loads FuncInfo VA 0x011DFBDC
  (magic 0x19930520, 10 states, 1 try block);
- the try block entry at VA 0x011DFBC8 covers states 0 to 8 with one handler;
- the handler record at VA 0x011DFBB8 has type 0 (catch all) and address
  0x0046063C, so RVA 0x0006063C is the entry of WinMain's `catch (...)`;
- its bytes are `B8 D3 04 46 00 C3`: return the continuation 0x004604D3, which
  is WinMain + 0x3E3. INT3 padding starts at 0x00060642.

The compiler emits the catch block inside the `_WinMain@16` COMDAT, so the
claim is 0x000600F0 to 0x00060642, 1,362 bytes. The getter was never a
function of its own.

One translation unit. WinMain passes hInstance to 0x0005F2B0 in EDI and the
token to 0x0005D5B0 in EAX, and it inlines 0x0005D620 once. Those private
conventions need the static helpers in the same file, so nextParam, strtrim and
the window initializer moved here from their own files with unchanged names.

Code generation. With `strpbrk` read into a local function pointer in
nextParam, the compiler gave the second GetRegistryLanguage() temporary its own
stack slot (25 bytes differ). The plain `strpbrk` calls give retail's slots.

Destructors. WinMain destroys an `ATL::CImage` and a `Version`. The bodies this
file emits for `??1CImage@ATL@@UAE@XZ` (134 bytes, from the VS2003 atlimage.h)
and `??1Version@@QAE@XZ` (103 bytes, implicit, from the Zero Hour version.h)
equal retail 0x0005EC20 and 0x0005F4B0 outside relocated words. WinMain calls
them through ILT 0x00031160 and 0x00007CB1, so symbols.csv pins both names
there. The rows that own the two bodies keep their address-derived names.
