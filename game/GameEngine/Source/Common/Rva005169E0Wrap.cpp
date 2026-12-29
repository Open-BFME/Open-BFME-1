// cl: /O2 /Ob0 /DNDEBUG /DWIN32 /D_WINDOWS /MD

class Gen00024B7C
{
public:
	unsigned char handle(int a);
};

class LANAPI;
extern LANAPI *TheLAN;
extern "C" void __identifier("?has@Rva00685200@@QAE_NPAURva00685200Node@@@Z")() throw(...);

class Rva005169E0
{
public:
	unsigned char wrap(int a);
};

unsigned char Rva005169E0::wrap(int a)
{
	if (TheLAN)
	{
		typedef unsigned char (Gen00024B7C::*HandleCall)(int);
		union { void (*function)(); HandleCall member; } handleCall;
		handleCall.function = __identifier("?has@Rva00685200@@QAE_NPAURva00685200Node@@@Z");
		return (reinterpret_cast<Gen00024B7C *>(TheLAN)->*handleCall.member)(a);
	}
	return 0;
}
