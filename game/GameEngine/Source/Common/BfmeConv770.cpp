// 0x008365B0 by its ledger row, called through its one-argument stdcall ABI.
extern "C" void __identifier( "??8locale@_STL@@QBE_NABV01@@Z" )() throw( ... );

bool __stdcall bfmeGoDSD(void *what)
{
	return reinterpret_cast<char (__stdcall *)(void *)>(__identifier( "??8locale@_STL@@QBE_NABV01@@Z" ))(what) == 0;
}
