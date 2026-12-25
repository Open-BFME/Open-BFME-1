// cl: /DNDEBUG /MD /EHsc
// Retail 0x009DB560, 12 bytes: a cdecl forwarder to the imported Sleep, called
// by DX8Wrapper::End_Scene. _msleep is another retail body (0x00854370), so this
// one keeps an address-derived name.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

void __cdecl Rva009DB560Sleep(unsigned long milliseconds)
{
	Sleep(milliseconds);
}
