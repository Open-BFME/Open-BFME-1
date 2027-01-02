// cl: /DNDEBUG /MD /EHsc
#include "../../../../Include/Common/ScalarTypes/Bool.h"
#include "../../../../../Libraries/Source/subsystem/SubsystemInterface.h"

// Dtor of the subsystem registered as TheHouseColorSystem, slot 0 of vtable
// 0x01075D24. Filed as HijackerUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Derived vtbl, AsciiString @+0xc then @+0x8, call base dtor.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30.
class HouseColorSystem : public SubsystemInterface
{
public:
	virtual ~HouseColorSystem();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	AsciiString m_firstString;
	AsciiString m_secondString;
};

// ??1HouseColorSystem@@UAE@XZ
HouseColorSystem::~HouseColorSystem()
{
}