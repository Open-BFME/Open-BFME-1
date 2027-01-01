#ifndef APTVALUE_H
#define APTVALUE_H

// The Apt value base and the integer value, BFME 1 retail layout.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
//
// AptValue is eight bytes: the table pointer and one flags word. Its table
// at VA 0x01135D68 has sixteen slots, the deleting destructor thirteenth.
// Slots other than AddRef and Release are named after their table offset.

#include "AptValue/Rva00899560Pool.h"

extern void *(*Rva008C5D70Alloc)(unsigned int bytes);
extern void (__cdecl *TheBfmeFree)(void *, unsigned int);

class AptValue
{
public:
	virtual void AddRef();                    // 0x008991B0
	virtual void Release();                   // 0x008991E0
	virtual void slotAt08();                    // 0x00891810: slotAt38, slotAt3C, then delete this
	virtual int slotAt0C() = 0;
	virtual AptValue *slotAt10(int) = 0;
	virtual bool slotAt14();                    // 0x00891830: false
	virtual int slotAt18();                     // 0x00891840: zero
	virtual int slotAt1C();                     // 0x00891850: zero
	virtual void slotAt20(int);                 // 0x00891860: nothing
	virtual bool slotAt24();                    // 0x00891870: false
	virtual int slotAt28(int, int);             // 0x00891880: zero
	virtual bool slotAt2C(int, int, int);       // 0x00891890: false
	virtual void slotAt30();                    // 0x008918A0: delete this
	virtual ~AptValue() {}                    // 0x00891800, deleting form 0x008928B0
	virtual void slotAt38();                    // 0x008918B0: nothing
	virtual void slotAt3C();                    // 0x008918C0: nothing

	// Bits 0-5 type, 6-13 root count, 15 defined, 16-27 reference count,
	// 30 queued in the release registry at VA 0x01337810.
	union
	{
		unsigned int m_flags;
		struct
		{
			unsigned m_type : 6;
			unsigned m_bits06 : 9;
			unsigned m_valid15 : 1;
		};
		// The halves; Release reads the count from the upper one.
		struct
		{
			unsigned short m_flagsLow;
			unsigned short m_flagsHigh;
		};
	};

	int toInteger() const;                    // 0x00898300
	float toNumber();                         // 0x008983D0
	bool rva00898480Check();                  // 0x00898480

	unsigned int getType() const { return m_flags & 0x3f; }
	bool isUndefined() const { return ((m_flags >> 15) & 1) == 0; }
	// Bit 30. The name is the one the Apt sources already use; Release at
	// 0x008991E0 shows the bit marks a value queued in the release registry.
	bool GetMaxRefCountHit() const { return (m_flags >> 30 & 1) != 0; }
	bool isSprite() const { int kind = getType(); return kind >= 12 && kind <= 19 && !isUndefined(); }
	__forceinline bool isInteger() const { return getType() == 7 && !isUndefined(); }
	__forceinline bool isFloat() const { bool undefined = isUndefined(); return m_type == 6 && !undefined; }
	bool isString() const { return (getType() == 1 || getType() == 42) && !isUndefined(); }
	__forceinline bool isType(int kind) const { return getType() == kind && !isUndefined(); }

	// Queue the value in the release registry, or clear bit 30 when it is full.
	__forceinline void queueRelease();

protected:
	// The form that leaves the release registry alone. AptCIH's constructor at
	// 0x00892DA0 has it inline; the second argument only selects it.
	__forceinline AptValue(int type, int)
	{
		unsigned int value = m_flags & 0xffffffc0;
		value |= type;
		value &= 0xb000803f;
		value |= 0x8000;
		m_flags = value;
	}

	__forceinline AptValue(int type)
	{
		m_flags = (((m_flags & ~0x3f) | type) & 0xf000803f) | 0x8000;
		if (type != 0x1c && type != 0xa)
		{
			m_flags |= 0x40000000;
			queueRelease();
		}
		else
		{
			m_flags &= 0xbfffffff;
		}
	}
};

// The registry's insert is always inline in retail.
struct AptReleaseRegistry : public Rva00899560Pool
{
	// The form Release uses: it has a result, which Release drops.
	__forceinline int queueIndexed(AptValue *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
		{
			value->m_flags &= 0xbfffffff;
			return -1;
		}
		m_items[count] = value;
		return m_count++;
	}
	__forceinline void queue(AptValue *value)
	{
		int &count = m_count;
		if (count >= m_capacity)
			value->m_flags &= 0xbfffffff;
		else
		{
			m_items[count] = value;
			++count;
		}
	}
};

__forceinline void AptValue::queueRelease()
{
	((AptReleaseRegistry *)g_rva01337810GcRoots)->queue(this);
}

// Twelve bytes: the value or, on the free list at VA 0x013387D0, the link.
// Table at VA 0x01136400.
struct Rva008D29C0Node;
extern Rva008D29C0Node *Rva008D29C0Head;

class AptInteger : public AptValue
{
public:
	static AptInteger *Create(int value);     // 0x008A11E0
	// The body of Create. Several action handlers have it inline.
	static __forceinline AptInteger *createInline(int value);

	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *memory, unsigned int bytes) { TheBfmeFree(memory, bytes); }

	__forceinline AptInteger(int value) : AptValue(7), m_value(value) {}

	virtual void slotAt08();                    // 0x008D2A20: onto the free list
	virtual int slotAt0C();                     // 0x008A1180: zero
	virtual AptValue *slotAt10(int);            // 0x008A1190: null
	virtual void slotAt30();                    // 0x008D2A10: onto the free list
	virtual ~AptInteger() {}                  // 0x008A11D0, deleting form 0x008A11A0

	union
	{
		AptInteger *m_next;
		int m_value;
	};
};

__forceinline AptInteger *AptInteger::createInline(int value)
{
	AptInteger *object = (AptInteger *)Rva008D29C0Head;
	if (object != 0)
	{
		Rva008D29C0Head = (Rva008D29C0Node *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptInteger(value);
}

// Twelve bytes, type 5: the value or, on the free list at VA 0x013387D4,
// the link. Table at VA 0x011360A8.
class Rva008D2A80;
extern Rva008D2A80 *g_rva008D2A80;

class AptBoolean : public AptValue
{
public:
	static AptBoolean *Create(bool value);    // 0x008996B0
	// The body of Create. Several action handlers have it inline.
	static __forceinline AptBoolean *createInline(bool value);

	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *memory, unsigned int bytes) { TheBfmeFree(memory, bytes); }

	__forceinline AptBoolean(bool value) : AptValue(5), m_value(value) {}

	virtual void slotAt08();                    // 0x008D2A90: onto the free list
	virtual int slotAt0C();                     // 0x00899650: zero
	virtual AptValue *slotAt10(int);            // 0x00899660: null
	virtual void slotAt30();                    // 0x008D2A80: onto the free list
	virtual ~AptBoolean() {}                  // 0x008996A0, deleting form 0x00899670

	union
	{
		AptBoolean *m_next;
		bool m_value;
	};
};

__forceinline AptBoolean *AptBoolean::createInline(bool value)
{
	AptBoolean *object = (AptBoolean *)g_rva008D2A80;
	if (object != 0)
	{
		g_rva008D2A80 = (Rva008D2A80 *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptBoolean(value);
}

// Twelve bytes, type 6: the value or, on the free list at VA 0x013387CC,
// the link. Table at VA 0x01136698.
class Rva008D29A0;
extern Rva008D29A0 *g_rva008D29A0;

class AptFloat : public AptValue
{
public:
	static AptFloat *Create(float value);     // 0x008A4CD0
	// The body of Create. Several action handlers have it inline.
	static __forceinline AptFloat *createInline(float value);

	static void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	static void operator delete(void *memory, unsigned int bytes) { TheBfmeFree(memory, bytes); }

	__forceinline AptFloat(float value) : AptValue(6), m_value(value) {}

	virtual void slotAt08();                    // 0x008D29B0: onto the free list
	virtual int slotAt0C();                     // 0x008A4C70: zero
	virtual AptValue *slotAt10(int);            // 0x008A4C80: null
	virtual void slotAt30();                    // 0x008D29A0: onto the free list
	virtual ~AptFloat() {}                    // 0x008A4CC0, deleting form 0x008A4C90

	union
	{
		AptFloat *m_next;
		float m_value;
	};
};

__forceinline AptFloat *AptFloat::createInline(float value)
{
	AptFloat *object = (AptFloat *)g_rva008D29A0;
	if (object != 0)
	{
		g_rva008D29A0 = (Rva008D29A0 *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptFloat(value);
}

#endif
