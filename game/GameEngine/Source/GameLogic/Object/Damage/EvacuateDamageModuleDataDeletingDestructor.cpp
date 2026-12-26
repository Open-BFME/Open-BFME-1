// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for EvacuateDamageModuleData.
// The exact constructor at 0x00250C20 installs dedicated vtable 0x010B2018;
// slot zero routes through ILT 0x000076A8 to this 30-byte wrapper, whose
// complete destructor is reached through ILT 0x00004BD8.

// The destructor (0x00250DF0) is implicit: it stores no table of its own, destroys
// the one member that needs it, then the base.
class Snapshot
{
public:
	virtual ~Snapshot() {}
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

class EvacuateDamageModuleData : public Snapshot
{
	char m_pad[8 - 4];
	AsciiStringMember m_member;
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceEvacuateDamageModuleDataDeletingDestructor(const EvacuateDamageModuleData &that)
{
	EvacuateDamageModuleData value(that);
}
