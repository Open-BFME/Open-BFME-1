// Open-BFME5: retail RVA 0x006159C0, 129 bytes.
//
// Its sole matched caller at 0x006094C0 loads TheLivingWorldManager from
// 0x012F706C into ECX, null-checks it, and tail-jumps through ILT 0x0003BE58
// to this body.  Retail stores one byte at manager+0x288, calls the matched
// HideControlBar(bool) through ILT 0x00002847, then traverses the native
// AsciiString/object-pointer hash map at manager+0x194.  The same map layout
// is independently established by 0x006157C0 and 0x00615C20.
//
// Each mapped object is called through ILT 0x0000EA6B to body 0x0061C2A0, which
// the ledger owns as ?bfmeUpdateBNA@BfmeThingNA@@QAEXXZ
// (game/GameEngine/Source/Common/BfmeThingNAStateUpdates.cpp), so the map's value
// type and its method are spelled through that proven identity rather than the
// address-derived placeholder this file used to reference.  Iterator increment
// passes the node AsciiString at +4 to the bucket helper at 0x00611CA0.
//
// First exact probe: 129/129 bytes with four relocations, t=4min.
// campaign=luna36h-20260907 lane=expand08 model=gpt-5.6-sol-ultra.
//
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include "Common/STLTypedefs.h"
#include <hash_map>

// Retail reaches HideControlBar(bool) through ILT 0x00002847.
extern "C" void __identifier("?HideControlBar@@YAX_N@Z")() throw(...);
typedef void (__cdecl *HideControlBarFn)(bool immediate);
#define HideControlBar(immediate) (((HideControlBarFn)__identifier("?HideControlBar@@YAX_N@Z"))(immediate))

// The mapped value type. Only the one method this file calls is needed and that
// method is real (see the header comment), so no layout is invented here; the
// map's iterator only ever holds a pointer to it.
class BfmeThingNA
{
public:
	void bfmeUpdateBNA();
};

typedef _STL::hash_map<AsciiString, BfmeThingNA *,
	rts::hash<AsciiString>, _STL::equal_to<AsciiString> > Rva006159C0Map;

class BfmeLivingWorldManager
{
public:
	void rva006159c0();

private:
	unsigned char m_prefix[0x194];
	Rva006159C0Map m_objects;
	unsigned char m_middle[0x288 - 0x194 - sizeof(Rva006159C0Map)];
	bool m_flag288;
};

void BfmeLivingWorldManager::rva006159c0()
{
	m_flag288 = true;
	HideControlBar(true);
	for (Rva006159C0Map::iterator it = m_objects.begin();
		it != m_objects.end(); ++it)
	{
		it->second->bfmeUpdateBNA();
	}
}
