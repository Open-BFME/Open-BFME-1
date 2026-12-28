// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for CloudBreakSpecialPowerModuleData.
// The exact constructor at 0x002592A0 installs dedicated vtable 0x010B3CD8;
// slot zero routes through ILT 0x0003D861 to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x0001F76C.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// The destructor (0x00259320) is implicit: it stores no table of its own, destroys
// the one member that needs it, then the base.
class SpecialPowerModuleData
{
public:
	virtual ~SpecialPowerModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( SpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( SpecialPowerModuleData )
};

template <class T> class StringBase
{
	void releaseBuffer();
	friend class AsciiStringMember;
};

class AsciiStringMember
{
public:
	__forceinline ~AsciiStringMember() { reinterpret_cast<StringBase<char> *>(this)->releaseBuffer(); }

private:
	void *m_data;
};

class CloudBreakSpecialPowerModuleData : public SpecialPowerModuleData
{
	char m_pad[0x218 - 4];
	AsciiStringMember m_member;
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceCloudBreakSpecialPowerModuleDataDeletingDestructor(const CloudBreakSpecialPowerModuleData &that)
{
	CloudBreakSpecialPowerModuleData value(that);
}
