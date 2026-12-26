// Retail 0x0005BE30 (ILT 0x34833) is matched as Rva0005BE30::dispatch.
// Retail 0x009F6C16 is matched as ?ji_009f6c16@@YAXXZ.
extern "C" void __identifier("?ji_009f6c16@@YAXXZ")(void);

class Rva0005BE30
{
public:
	void dispatch();
};

class BfmeThingVA
{
public:
	void *bfmeKillVA(int flags);
};

void *BfmeThingVA::bfmeKillVA(int flags)
{
	reinterpret_cast<Rva0005BE30 *>(this)->dispatch();
	if ((flags & 1) != 0)
		reinterpret_cast<void (__stdcall *)(void *)>(__identifier("?ji_009f6c16@@YAXXZ"))(this);
	return this;
}
