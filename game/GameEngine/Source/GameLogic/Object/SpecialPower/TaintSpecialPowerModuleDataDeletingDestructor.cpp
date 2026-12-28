// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for
// TaintSpecialPowerModuleData. The exact constructor at 0x0026B870 installs
// dedicated vtable 0x010B8550; slot zero routes through ILT 0x0002C025 to
// this 30-byte wrapper. The wrapper calls the complete destructor through
// ILT 0x0000A187.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// The destructor (0x0026B8E0) is implicit: it stores no table of its own, destroys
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

class TaintSpecialPowerModuleData : public SpecialPowerModuleData
{
	char m_pad[0x210 - 4];
	AsciiStringMember m_member;
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceTaintSpecialPowerModuleDataDeletingDestructor(const TaintSpecialPowerModuleData &that)
{
	TaintSpecialPowerModuleData value(that);
}
