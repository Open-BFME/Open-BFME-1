// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: the destructor at 0x005225F0 (141 B) zeroes the singleton
// g_rva012F49D0 (defined by Bfme5TinyEleven.cpp) then releases two ref-counted
// pointers at +0x3C and +0x40 -- each a manual (non-atomic) refcount at the
// pointee's +4 decremented, and the pointee's virtual deleting destructor
// (vtable slot 0, push 1) called once the count reaches zero, the same shape
// as Bfme5RefHoldersByVal.cpp's Bfme5RefCounted/Release_Ref -- before
// chaining to the base destructor S4Owner::~S4Owner (0x00464E20 via ILT)
// (0x00021FC1).

#include "../../../Libraries/Source/templates/templates_referenceptr.h"

extern void *g_rva012F49D0;					// retail 0x012F49D0

class Rva005225F0RefCounted
{
public:
	void Release_Ref()
	{
		if ((m_refs = m_refs - 1) <= 0)
			Delete_This(1);
	}

protected:
	virtual void Delete_This(unsigned int);
	int m_refs;
};

class S4Owner
{
public:
	virtual ~S4Owner();
};

class Rva005225F0 : public S4Owner
{
public:
	virtual ~Rva005225F0();

private:
	char m_unreconstructed04[ 0x3c - 0x04 ];
	ReferencePtr<Rva005225F0RefCounted> m_ptr3c;
	ReferencePtr<Rva005225F0RefCounted> m_ptr40;
};

// ??1Rva005225F0@@UAE@XZ
Rva005225F0::~Rva005225F0()
{
	g_rva012F49D0 = 0;
}
