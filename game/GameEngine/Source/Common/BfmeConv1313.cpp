// Open-BFME5 conversions.
//
// The retail calls land on ILT thunks (0x00039C2F, 0x0001E402, 0x0003F9EA,
// 0x0000C9B4), so each reference names the matched body behind its thunk; the
// few whose body has no unambiguous name keep the thunk's symbol. VC7.1
// rejects __thiscall on a free function
// pointer (C4234), so the thunks called with ecx = this go through a
// member-function pointer, the idiom MilesAudioManagerRva006A5E60.cpp uses.

extern "C" void __identifier("??0Rva0006B690TailDtor@@QAE@XZ")() throw(...);
extern "C" void __identifier("?setDisabled@Object@@QAEXW4DisabledType@@@Z")() throw(...);
extern "C" void __identifier("?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __cdecl __identifier("?Rva0010C3C0@@YAAAVXfer@@PAVMidVirtualSlot90Receiver@@PAX@Z")(void *what, int *tail);

extern "C" __declspec(dllimport) void *__stdcall SetErrorMode(int a);

// 0x0111C9A8 is the W3D/Win32 GameEngine vftable; symbols.csv pins it as
// ?g_bfme928Vft@@3PADA, the spelling BfmeConv928.cpp already uses.
extern "C" void __identifier("??_GGen_dtor_006bafa0@@UAEPAXI@Z")() throw(...);
extern "C" void __cdecl __identifier("?j_0002badf@@YAXXZ")();
extern "C" void __cdecl __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")();
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@Win32GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@Win32GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __cdecl __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")();
extern "C" void __cdecl __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")();
extern "C" void __identifier("?init@GameEngine@@UAEXHQAPAD@Z")() throw(...);
extern "C" void __identifier("?execute@GameEngine@@UAEXXZ")() throw(...);
extern "C" void __cdecl __identifier("?setFramesPerSecondLimit@GameEngine@@UAEXH@Z")();
extern "C" void __identifier("?getFramesPerSecondLimit@GameEngine@@UAEHXZ")() throw(...);
extern "C" void __identifier("?setFirstUpdate@AcademyStats@@QAEX_N@Z")() throw(...);
extern "C" void __identifier("?getQuitting@GameEngine@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?Gen_0006c170@@YAXXZ")() throw(...);
extern "C" void __identifier("?serviceWindowsOS@Win32GameEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0006b6b0@@QAEDXZ")() throw(...);
extern "C" void __identifier("?setGameInProgress@GameInfo@@QAEX_N@Z")() throw(...);
extern "C" void __cdecl __identifier("?j_0000eb7e@@YAXXZ")();
extern "C" void __identifier("?createFileSystem@GameEngine@@MAEPAVFileSystem@@XZ")() throw(...);
extern "C" void __identifier("?createGameLogic@Win32GameEngine@@MAEPAVGameLogic@@XZ")() throw(...);
extern "C" void __identifier("?make006BA850@@YAPAVGen006FB500@@XZ")() throw(...);
extern "C" void __identifier("?createMessageStream@GameEngine@@MAEPAVMessageStream@@XZ")() throw(...);
extern "C" void __identifier("?createModuleFactory@Win32GameEngine@@MAEPAVModuleFactory@@XZ")() throw(...);
extern "C" void __identifier("?bfmeNewRva006C0570@@YAPAVRva006C0570@@XZ")() throw(...);
extern "C" void __identifier("?createFunctionLexicon@Win32GameEngine@@MAEPAVFunctionLexicon@@XZ")() throw(...);
extern "C" void __identifier("?make006BAA10@@YAPAVGen006C1D70@@XZ")() throw(...);
extern "C" void __identifier("?make006BA9A0@@YAPAVGen006FA630@@XZ")() throw(...);
extern "C" void __cdecl __identifier("?j_00023df3@@YAXXZ")();
extern "C" void __identifier("?make006BAA90@@YAPAVGen0078ABB0@@XZ")() throw(...);
extern "C" void __identifier("?_bfme_updateNetworkAndLogic@GameEngine@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?_bfme_updateClientSubsystems@GameEngine@@UAEXXZ")() throw(...);
// C++ view of the same symbol: 33 four-byte slots (sizes the datum).
extern char g_bfme928Vft[132];
// Retail 0x0111C9A8 slots, read from the image (vtable_lookup.py); each is the
// ILT thunk or direct body retail stores there.
extern "C" void *__identifier("?g_bfme928Vft@@3PADA")[] =
{
	(void *)&__identifier("??_GGen_dtor_006bafa0@@UAEPAXI@Z"),
	(void *)&__identifier("?j_0002badf@@YAXXZ"),
	(void *)&__identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ"),
	(void *)&__identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ"),
	(void *)&__identifier("?reset@Win32GameEngine@@UAEXXZ"),
	(void *)&__identifier("?update@Win32GameEngine@@UAEXXZ"),
	(void *)&__identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z"),
	(void *)&__identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ"),
	(void *)&__identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z"),
	(void *)&__identifier("?init@GameEngine@@UAEXHQAPAD@Z"),
	(void *)&__identifier("?execute@GameEngine@@UAEXXZ"),
	(void *)&__identifier("?setFramesPerSecondLimit@GameEngine@@UAEXH@Z"),
	(void *)&__identifier("?getFramesPerSecondLimit@GameEngine@@UAEHXZ"),
	(void *)&__identifier("?setFirstUpdate@AcademyStats@@QAEX_N@Z"),
	(void *)&__identifier("?getQuitting@GameEngine@@UAE_NXZ"),
	(void *)&__identifier("?Gen_0006c170@@YAXXZ"),
	(void *)&__identifier("?serviceWindowsOS@Win32GameEngine@@UAEXXZ"),
	(void *)&__identifier("?m@Gen_0006b6b0@@QAEDXZ"),
	(void *)&__identifier("?setGameInProgress@GameInfo@@QAEX_N@Z"),
	(void *)&__identifier("?j_0000eb7e@@YAXXZ"),
	(void *)&__identifier("?createFileSystem@GameEngine@@MAEPAVFileSystem@@XZ"),
	(void *)&__identifier("?createGameLogic@Win32GameEngine@@MAEPAVGameLogic@@XZ"),
	(void *)&__identifier("?make006BA850@@YAPAVGen006FB500@@XZ"),
	(void *)&__identifier("?createMessageStream@GameEngine@@MAEPAVMessageStream@@XZ"),
	(void *)&__identifier("?createModuleFactory@Win32GameEngine@@MAEPAVModuleFactory@@XZ"),
	(void *)&__identifier("?bfmeNewRva006C0570@@YAPAVRva006C0570@@XZ"),
	(void *)&__identifier("?createFunctionLexicon@Win32GameEngine@@MAEPAVFunctionLexicon@@XZ"),
	(void *)&__identifier("?make006BAA10@@YAPAVGen006C1D70@@XZ"),
	(void *)&__identifier("?make006BA9A0@@YAPAVGen006FA630@@XZ"),
	(void *)&__identifier("?j_00023df3@@YAXXZ"),
	(void *)&__identifier("?make006BAA90@@YAPAVGen0078ABB0@@XZ"),
	(void *)&__identifier("?_bfme_updateNetworkAndLogic@GameEngine@@UAEXH@Z"),
	(void *)&__identifier("?_bfme_updateClientSubsystems@GameEngine@@UAEXXZ")
};

class BfmeThingTGE
{
public:
	BfmeThingTGE();
	void *m_bfmeVft;
	char m_bfmePad[0x58];
	void *m_bfmeHandle;
};

class BfmeSubTGB
{
public:
	void bfmeSetTGB(int a);
};

class BfmeThingTGB
{
public:
	void bfmeGoTGB(int a);
	void bfmeUseTGB(int a);
};

union BaseThunkTGE
{
	void (*raw)();
	void (BfmeThingTGE::*member)();
};

union SetThunkTGB
{
	void (*raw)();
	void (BfmeSubTGB::*member)(int);
};

union UseThunkTGB
{
	void (*raw)();
	void (BfmeThingTGB::*member)(int);
};

BfmeThingTGE::BfmeThingTGE()
{
	BaseThunkTGE base;
	base.raw = __identifier("??0Rva0006B690TailDtor@@QAE@XZ");
	(this->*base.member)();
	m_bfmeVft = __identifier("?g_bfme928Vft@@3PADA");
	m_bfmeHandle = SetErrorMode(1);
}

void BfmeThingTGB::bfmeGoTGB(int a)
{
	SetThunkTGB set;
	set.raw = __identifier("?setDisabled@Object@@QAEXW4DisabledType@@@Z");
	((*(BfmeSubTGB **)((char *)this - 0x18))->*set.member)(3);

	UseThunkTGB use;
	use.raw = __identifier("?onEnterReached@DockUpdate@@UAEXPAVObject@@@Z");
	(this->*use.member)(a);
}

struct BfmeArgTGC
{
	int m_bfmeHead;
	int m_bfmeTail;
};

class BfmeSourceTGC
{
public:
	virtual void bfmeV0TGC() = 0;
	virtual void bfmeV1TGC() = 0;
	virtual void bfmeV2TGC() = 0;
	virtual void bfmeV3TGC() = 0;
	virtual void bfmeV4TGC() = 0;
	virtual void bfmeV5TGC() = 0;
	virtual void bfmeV6TGC() = 0;
	virtual void bfmeV7TGC() = 0;
	virtual void bfmeV8TGC() = 0;
	virtual void bfmeV9TGC() = 0;
	virtual void bfmeV10TGC() = 0;
	virtual void bfmeV11TGC() = 0;
	virtual void bfmeV12TGC() = 0;
	virtual void bfmeV13TGC() = 0;
	virtual void bfmeV14TGC() = 0;
	virtual void bfmeV15TGC() = 0;
	virtual void bfmeV16TGC() = 0;
	virtual void bfmeV17TGC() = 0;
	virtual void bfmeV18TGC() = 0;
	virtual void bfmeV19TGC() = 0;
	virtual void bfmeV20TGC() = 0;
	virtual void bfmeV21TGC() = 0;
	virtual void bfmeV22TGC() = 0;
	virtual void bfmeV23TGC() = 0;
	virtual void bfmeV24TGC() = 0;
	virtual void bfmeV25TGC() = 0;
	virtual void *bfmeGetTGC(BfmeArgTGC *p) = 0;
};

void bfmeGoTGC(BfmeSourceTGC *src, BfmeArgTGC *p)
{
	__identifier("?Rva0010C3C0@@YAAAVXfer@@PAVMidVirtualSlot90Receiver@@PAX@Z")(src->bfmeGetTGC(p), &p->m_bfmeTail);
}