// AptObject: an Apt value that owns a table of named members and a list of
// the interfaces it implements.
//
// Identity: the BFME 1 WorldBuilder compiles asserts from
// "AptObject/AptObject.h", and its asserts call getHasClass through the
// virtual at table offset 0x1C. The only retail table whose slot 7 reads a
// "has class" bit is the 19-slot table at VA 0x01136058, which the
// constructor at RVA 0x00899F00 installs. The class name AptObject itself is
// not spelled in either image; it follows the header's name.
// Evidence: targets/game/reverse/identity_evidence/aptobject-layout.md
//
// Every member name that is a table offset (slotAt0C ...) is a placeholder.
#ifndef APT_OBJECT_H
#define APT_OBJECT_H

#include "../AptValue.h"
#include "../Rva89ACB0Holder.h"

class BfmeItemDX;
void __cdecl bfmeRemove(BfmeItemDX *item);

class AptObject : public AptValue
{
public:
	AptObject(unsigned int type, int tableSize);                // 0x00899F00

	// The block carries an eight-byte header in front of the object.
	static void operator delete(void *memory, unsigned int bytes)
	{
		bfmeRemove((BfmeItemDX *)memory);
		TheBfmeFree((char *)memory - 8, bytes + 8);
	}

	virtual int slotAt0C();                     // 0x00899410: members plus interfaces
	virtual AptValue *slotAt10(int index);      // 0x00899430: interface, then member
	virtual bool slotAt14();                    // 0x00899480: true
	virtual int slotAt18();                     // 0x00899490: address of the member table
	virtual int slotAt1C();                     // 0x00899400: the "has class" bit
	virtual void slotAt20(int value);           // 0x008993E0: sets it
	virtual bool slotAt24();                    // 0x008994A0: true
	virtual int slotAt28(int self, int name);   // 0x008A48A0: the registerClass native
	// 0x00899380, deleting form 0x00899500. The destructors of the derived
	// classes carry this body with the call to slot 16 left as a call; the
	// compiler only does that here when the destructor is forced inline.
	__forceinline virtual ~AptObject()
	{
		AptObject::slotAt40(0, 0);
		m_interfaces = 0;
	}
	virtual void slotAt3C();                    // 0x00899460: drops members and interfaces
	virtual void slotAt40(AptValue **interfaces, int count);   // 0x008975D0: replaces the interface list
	virtual AptValue **slotAt44(int *count);    // 0x008994B0: the interface list
	virtual bool slotAt48(AptValue *value);     // 0x008994D0: is value one of the interfaces

protected:
	Rva0089C860State m_members;                 // +0x08
	AptValue **m_interfaces;                    // +0x18
	unsigned int m_interfaceCount : 8;          // +0x1C
	unsigned int m_hasClass : 1;
	unsigned int m_bit9 : 1;
};

#endif
