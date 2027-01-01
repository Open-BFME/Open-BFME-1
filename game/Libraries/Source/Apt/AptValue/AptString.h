// AptString, the string value: sixteen bytes, type 1, table at VA 0x011367C8.
// An EAStringC at +8 and, at +0xC, the link of the free list whose head is at
// VA 0x01338478. Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#ifndef APTSTRING_H
#define APTSTRING_H

#include "../AptValue.h"
#include "../string/EAStringC.h"

struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;

class AptString : public AptValue
{
public:
	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *memory, unsigned int bytes) { TheBfmeFree(memory, bytes); }

	AptString();                                // 0x008A9B00

	virtual void slotAt08();                    // 0x008A9BE0: onto the free list
	virtual int slotAt0C();                     // 0x008A9890: zero
	virtual AptValue *slotAt10(int);            // 0x008A98A0: null
	virtual int slotAt28(int, int);             // 0x008AB0E0: the string members
	virtual void slotAt30();                    // 0x008A9B90: onto the free list
	virtual ~AptString();                       // 0x008A9830, deleting form 0x008A9B60

	EAStringC m_string;
	AptString *m_next;
};

#endif
