// cl: /GX /Igame/GameEngine/Source/Common/System
#include "xfer.h"

struct BfmeFlagPair
{
	bool m_bfmeFirst;
	bool m_bfmeSecond;
};

struct BfmeAcceptFrame
{
	BfmeFlagPair m_bfmePair;
	unsigned int m_bfmeScratch;
};

class BfmeFlagTarget
{
public:
	virtual void bfmeSlot0(void);
	virtual bool bfmeSlot1(void);
	virtual void bfmeSlot2(void);
	virtual bool bfmeSlot3(void);
	virtual bool bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeDescribe(BfmeFlagPair *flags);		// slot 10, vtable+0x28
	virtual void bfmeSlot11(void);
	virtual void bfmeSlot12(void);
	virtual void bfmeSlot13(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot15(void);
	virtual void bfmeSlot16(void);
	virtual void bfmeSlot17(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot19(void);
	virtual void bfmeSlot20(void);
	virtual void bfmeSlot21(void);
	virtual void bfmeSlot22(void *region);			// slot 22, vtable+0x58
	virtual void bfmeSlot23(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot25(void);
	virtual void bfmeSlot26(void);
	virtual void bfmeSlot27(float *value);			// slot 27, vtable+0x6C
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot29(unsigned int *value);		// slot 29, vtable+0x74
	virtual void bfmeSlot30(int *value);			// slot 30, vtable+0x78
	virtual void bfmeSlot31(void);
	virtual void bfmeSlot32(void);
	virtual void bfmeSlot33(void);
	virtual void bfmeSlot34(void);
	virtual void bfmeSlot35(bool *value);			// slot 35, vtable+0x8C
};

class BfmeSinkA
{
public:
	void bfmeAccept(BfmeFlagTarget *target);		// retail 0x008815A0

private:
	char m_bfmeRegion[0x18];				// +0x00
	float m_bfmeCellSize;				// +0x18
	float m_bfmeCellSizeInv;				// +0x1C
	int m_bfmeWidth;					// +0x20
	int m_bfmeHeight;					// +0x24
	class BfmeCellFC *m_bfmeCells;				// +0x28
};

class Gen_008812D0
{
public:
	void bfmeVisitCells(void);					// matched 0x00881410
};

class BfmeCellFC
{
public:
	BfmeCellFC();
	~BfmeCellFC();
	__declspec(noinline) void bfmeSeed(Xfer &xfer);

	unsigned char m_bfmeKind;
	unsigned char m_bfmeGap[3];
	int m_bfmeValue;
};

void *__cdecl operator new[](unsigned int size);
void __cdecl operator delete[](void *block);

unsigned long CRC_Memory(const unsigned char *data, unsigned long length,
	unsigned long crc);

// ?bfmeAccept@BfmeSinkA@@QAEXPAVBfmeFlagTarget@@@Z
void BfmeSinkA::bfmeAccept(BfmeFlagTarget *target)
{
	if (!target->bfmeSlot4())
	{
		{
			BfmeAcceptFrame frame;
			frame.m_bfmePair.m_bfmeFirst = true;
			frame.m_bfmePair.m_bfmeSecond = true;
			target->bfmeDescribe(&frame.m_bfmePair);
			target->bfmeSlot22(this);
			target->bfmeSlot27((float *)&m_bfmeCellSize);
			target->bfmeSlot27((float *)&m_bfmeCellSizeInv);

			target->bfmeSlot30(&m_bfmeWidth);
			target->bfmeSlot30(&m_bfmeHeight);

			frame.m_bfmeScratch = 0;
			target->bfmeSlot29(&frame.m_bfmeScratch);
		}

		if (target->bfmeSlot1())
		{
			delete[] m_bfmeCells;
			m_bfmeCells = new BfmeCellFC[m_bfmeWidth * m_bfmeHeight];
		}

		BfmeCellFC *cell = m_bfmeCells;
		unsigned int scratch = 0;
		for (; scratch < (unsigned int)m_bfmeHeight; ++scratch)
		{
			for (unsigned int x = 0; x < (unsigned int)m_bfmeWidth;
				++x, ++cell)
			{
				cell->bfmeSeed(*reinterpret_cast<Xfer *>(target));
			}
		}
	}
	else
	{
		unsigned int scratch = 0;
		unsigned int y = 0;
		if (y < (unsigned int)m_bfmeHeight)
		{
			do
			{
				unsigned int width = (unsigned int)m_bfmeWidth;
				unsigned char *cells =
					reinterpret_cast<unsigned char *>(m_bfmeCells);
				unsigned int offset = width;
				offset *= y;
				unsigned char *rowData = cells + offset * 8;
				unsigned int rowLength = width << 3;
				scratch += CRC_Memory(
					rowData,
					rowLength,
					0);
				++y;
			}
			while (y < (unsigned int)m_bfmeHeight);
		}
		target->bfmeSlot29(&scratch);
	}

	if (target->bfmeSlot1())
		reinterpret_cast<Gen_008812D0 *>(this)->bfmeVisitCells();
}

// WorldBuilder xfer.h:525 checks numBytes against sizeof(T) here.
// The game build forwards the byte count directly to virtual slot 9.
Xfer &Rva00881C30(Xfer &xfer, void *data, unsigned int numBytes)
{
    return xfer.XferRawBytes(data, numBytes);
}

// The editor member wrapper passes its receiver as the first argument
// of the helper above. The game inlines the helper and tail-dispatches.
class Rva00881C50
{
public:
    Xfer &invoke(void *data, unsigned int numBytes);
};

Xfer &Rva00881C50::invoke(void *data, unsigned int numBytes)
{
    return Rva00881C30(*reinterpret_cast<Xfer *>(this), data, numBytes);
}

void BfmeCellFC::bfmeSeed(Xfer &xfer)
{
    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;

    xfer == version;
    xfer == m_bfmeKind;
    Rva00881C30(xfer, &m_bfmeValue, sizeof(m_bfmeValue));
}
