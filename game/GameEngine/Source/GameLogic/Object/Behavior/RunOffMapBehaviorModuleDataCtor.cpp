// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System

// RunOffMapBehaviorModuleData::RunOffMapBehaviorModuleData, 0x00126760, 96
// bytes. ModuleFactory's data-create proc for "RunOffMapBehavior" (dp050 in
// module_factory.cpp) runs this through ILT 0x001267E0, which is the
// friend_newModuleData factory, so the class name is the module factory's.
//
// Layout, from the body itself: this+0x08 and this+0x0C get 10.0f, this+0x10
// and this+0x18 get 0, and the AsciiString at this+0x14 is zeroed and then
// handed the interned empty literal at 0x01336E50 by
// StringBase<char>::set (0x00887C90, StringBase.cpp). The +0x04 dword
// of the base is never written, so the base ctor is elided and the vptr store
// at 0x0108E9F0 is the only base-side effect.
//
// ecx is loaded with the member's address before the vptr store and reused for
// both the member's own zeroing and the set call that follows -- it is the
// thiscall argument set up early, not a separate cursor.
//
// Two unwind states, 0 and 1, count the two destructible things built before
// the throwing call: the base and the member.
//
// The four scalar stores are plain, not volatile: left ordinary, MSVC 7.1
// schedules them after the set() argument push exactly as retail does, whereas
// qualifying them volatile pins them ahead of it and costs 15 bytes.
#include "ascii_string.h"
#include "snapshot.h"

// 0x01336E50 is the interned empty literal retail hands the member's set(). The
// one spelling game/ defines at that VA is
// ?Rva01336E50EmptyString@@3VAsciiString@@A, the object
// game/GameEngine/Source/Common/Bfme/Rva00C6DC10StaticInit.cpp defines, so the
// reference carries that name.
extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")

// This is BehaviorModuleData (see the evidence note below). It keeps a name of
// its own because the Zero Hour units emit another shape under the real one, and
// the link would keep theirs. It declares no destructor: retail's ??1 below
// stores only the Snapshot vtable (0x01073744) on its way out.
class RunOffMapBehaviorModuleDataBase : public Snapshot
{
protected:
	unsigned int m_unused04;
};

// This class declares no destructor of its own. The compiler generates it here:
// ??1 is the 67-byte body at 0x001279D0 (the string at +0x14, then the base) and
// ??_G the 30-byte one at 0x001279A0, which slot 0 of the vtable 0x0108E9F0
// reaches. The constructor's unwind path destroys the base alone, through
// ILT 0x0001921D, whose body 0x00122D10 is BehaviorModuleData's destructor.
// Evidence: targets/game/reverse/identity_evidence/001279a0-runoffmapbehaviormoduledata-dtor.md
class RunOffMapBehaviorModuleData : public RunOffMapBehaviorModuleDataBase
{
public:
	RunOffMapBehaviorModuleData();

private:
	float m_speed1;				// +0x08
	float m_speed2;				// +0x0c
	bool m_requiresSpecificTrigger;				// +0x10
	AsciiString m_runOffMapWaypointName;		// +0x14
	bool m_dieOnMap;				// +0x18
};

// ??0RunOffMapBehaviorModuleData@@QAE@XZ
RunOffMapBehaviorModuleData::RunOffMapBehaviorModuleData()
{
	m_dieOnMap = false;
	m_speed1 = 10.0f;
	m_speed2 = 10.0f;
	m_requiresSpecificTrigger = false;
	// StringBase<char>::set, not AsciiString::set: the inline forwarder would be
	// emitted here as a COMDAT retail does not have.
	m_runOffMapWaypointName.StringBase<char>::set( Rva01336E50EmptyString );
}
