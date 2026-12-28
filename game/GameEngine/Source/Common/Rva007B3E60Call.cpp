// cl: /O2 /Ob0

class Rva007B3E60G
{
public:
	void bar(void *);
};

extern "C" void __identifier("?bar@Rva007B3E60G@@QAEXPAURva007B3BD0Node@@@Z")() throw(...);

class W3DProjectedShadowManager;
extern W3DProjectedShadowManager *TheW3DProjectedShadowManager;

class Rva007B3E60
{
public:
	void run();
};

void Rva007B3E60::run()
{
	typedef void (Rva007B3E60G::*BarCall)(void *);
	union { void *address; BarCall member; } call;
	call.address = (void *)__identifier("?bar@Rva007B3E60G@@QAEXPAURva007B3BD0Node@@@Z");
	(reinterpret_cast<Rva007B3E60G *>(TheW3DProjectedShadowManager)->*call.member)(this);
}
