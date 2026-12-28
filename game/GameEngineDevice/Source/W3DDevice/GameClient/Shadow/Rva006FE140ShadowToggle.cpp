// cl: /DNDEBUG /MD /EHsc
// BFME shadow-enable toggle helper, retail 0x006FE140 (150 bytes).
//
// Identity: "this" calls the already-landed Gen_006091B0::bfmeSetEnabled(bool)
// and BfmeThingEMH::bfmeGoEMHa/bfmeGoEMHb(void) (both taking ecx=this with no
// mismatch), so this object shares layout with those callees' "this". The
// TheLivingWorldManager singleton (0x012F706C, already named) is used only as the
// implicit "this" for two BfmeLivingWorldManager particle-system calls; a
// second global at 0x01306EEC (TheW3DShadowManager; called as the implicit
// "this" for the landed W3DShadowManager::setTimeOfDay/setLightPosition) is
// reached through the file's g_bfmeTheShadowManager macro. No caller or vtable slot proves the owning
// method name, so the class and method stay address-derived.

#include "../../../../../GameEngine/Include/Common/ScalarTypes/Int.h"
#include "../../../../../GameEngine/Include/Common/ScalarTypes/UnsignedByte.h"
typedef unsigned char Bool;
#include "../../../../../GameEngine/Include/Common/ScalarTypes/Real.h"

extern "C" void __identifier("?bfmeSetEnabled@Gen_006091B0@@QAEX_N@Z")() throw(...); // Gen_006091B0::bfmeSetEnabled(bool), ecx=this
extern "C" void __identifier("?rva00617e30@BfmeLivingWorldManager@@QAEXXZ")() throw(...); // BfmeLivingWorldManager::rva00617e30(void), ecx=TheLivingWorldManager
extern "C" void __identifier("?rva00617c60@BfmeLivingWorldManager@@QAEXXZ")() throw(...); // BfmeLivingWorldManager::rva00617c60(void), ecx=TheLivingWorldManager
extern "C" void __identifier("?setTimeOfDay@W3DShadowManager@@QAEXW4TimeOfDay@@@Z")() throw(...); // W3DShadowManager::setTimeOfDay(TimeOfDay), ecx=g_bfmeTheShadowManager
extern "C" void __identifier("?bfmeGoEMHb@BfmeThingEMH@@QAEXXZ")() throw(...); // BfmeThingEMH::bfmeGoEMHb(void), ecx=this
extern "C" void __identifier("?bfmeGoEMHa@BfmeThingEMH@@QAEXXZ")() throw(...); // BfmeThingEMH::bfmeGoEMHa(void), ecx=this
extern "C" void __identifier("?setLightPosition@W3DShadowManager@@QAEXHMMM@Z")() throw(...); // W3DShadowManager::setLightPosition(int,float,float,float), ecx=g_bfmeTheShadowManager

// 0x012F706C is retail's `LivingWorldManager *TheLivingWorldManager`
// (?TheLivingWorldManager@@3PAVLivingWorldManager@@A, defined in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldManager.cpp);
// it is used only as the implicit "this" of the two landed
// BfmeLivingWorldManager methods, reached through reinterpret_casts.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
class W3DShadowManager;
extern W3DShadowManager *TheW3DShadowManager;
static inline void *g_bfmeTheShadowManagerView() { return (void *)TheW3DShadowManager; }
class GlobalData;
extern GlobalData *TheWritableGlobalData;
#define TheWritableGlobalData ((unsigned char *)TheWritableGlobalData)

class Rva006FE140Owner
{
public:
	void rva006fe140(Bool enable);

private:
	unsigned char m_pad0000[8];
	Bool m_enabled;
	unsigned char m_pad0009[0x14c - 9];
	Real m_lightX;
	Real m_lightY;
	Real m_lightZ;
};

template <typename Ret, typename Recv>
static Ret CallOn(Recv *object, void (*function)(void))
{
	union {
		void (*plain)(void);
		Ret (Recv::*member)(void);
	} cast;
	cast.plain = function;
	return (object->*cast.member)();
}

template <typename Ret, typename Recv, typename Arg>
static Ret CallOn(Recv *object, void (*function)(void), Arg arg)
{
	union {
		void (*plain)(void);
		Ret (Recv::*member)(Arg);
	} cast;
	cast.plain = function;
	return (object->*cast.member)(arg);
}

template <typename Ret, typename Recv, typename A0, typename A1, typename A2, typename A3>
static Ret CallOn(Recv *object, void (*function)(void), A0 a0, A1 a1, A2 a2, A3 a3)
{
	union {
		void (*plain)(void);
		Ret (Recv::*member)(A0, A1, A2, A3);
	} cast;
	cast.plain = function;
	return (object->*cast.member)(a0, a1, a2, a3);
}

// ?rva006fe140@Rva006FE140Owner@@QAEXE@Z
void Rva006FE140Owner::rva006fe140(Bool enable)
{
	if (m_enabled == enable)
		return;

	CallOn<void>(this, __identifier("?bfmeSetEnabled@Gen_006091B0@@QAEX_N@Z"), enable);

	if (enable)
		CallOn<void>(reinterpret_cast<Rva006FE140Owner *>(TheLivingWorldManager), __identifier("?rva00617e30@BfmeLivingWorldManager@@QAEXXZ"));
	else
		CallOn<void>(reinterpret_cast<Rva006FE140Owner *>(TheLivingWorldManager), __identifier("?rva00617c60@BfmeLivingWorldManager@@QAEXXZ"));

	if (g_bfmeTheShadowManagerView() == 0)
		return;

	if (*(UnsignedByte *)((unsigned char *)TheLivingWorldManager + 0x164) == 0)
		return;

	if (!enable) {
		Int timeOfDay = *(Int *)(TheWritableGlobalData + 0x218);
		CallOn<void>(reinterpret_cast<Rva006FE140Owner *>(g_bfmeTheShadowManagerView()),
			__identifier("?setTimeOfDay@W3DShadowManager@@QAEXW4TimeOfDay@@@Z"), timeOfDay);
		CallOn<void>(this, __identifier("?bfmeGoEMHb@BfmeThingEMH@@QAEXXZ"));
	} else {
		CallOn<void>(this, __identifier("?bfmeGoEMHa@BfmeThingEMH@@QAEXXZ"));
		CallOn<void>(reinterpret_cast<Rva006FE140Owner *>(g_bfmeTheShadowManagerView()),
			__identifier("?setLightPosition@W3DShadowManager@@QAEXHMMM@Z"), 0, m_lightX, m_lightY, m_lightZ);
	}
}
