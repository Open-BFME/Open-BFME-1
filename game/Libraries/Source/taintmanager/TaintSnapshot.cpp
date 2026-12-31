// cl: /GX /Igame/GameEngine/Source/Common/System
#include "xfer.h"
#include "taintmanager_impl.h"

struct BfmeAcceptFrame
{
	Xfer::Version version;
	unsigned int m_bfmeScratch;
};

void *__cdecl operator new[](unsigned int size);
void __cdecl operator delete[](void *block);

// Retail calls BFMEComputeCRC through the ILT entry at RVA 0x0000A984.
UnsignedInt BFMEComputeCRC(const UnsignedByte *data, UnsignedInt length,
	UnsignedInt crc);

// ?bfmeAccept@BfmeSinkA@@QAEXPAVBfmeFlagTarget@@@Z
void BfmeSinkA::bfmeAccept(BfmeFlagTarget *target)
{
	Gen_008812D0 *grid = reinterpret_cast<Gen_008812D0 *>(this);
	if (!reinterpret_cast<Xfer *>(target)->IsLightCRC())
	{
		Xfer &xfer = *reinterpret_cast<Xfer *>(target);
		{
			BfmeAcceptFrame frame;
			frame.version.data[0] = 1;
			frame.version.data[1] = 1;
			xfer == frame.version;
			xfer == grid->m_region;
			xfer == grid->m_cellSize;
			xfer == grid->m_cellSizeInv;
			xfer == grid->m_width;
			xfer == grid->m_height;
			frame.m_bfmeScratch = 0;
			xfer == frame.m_bfmeScratch;
		}

		if (xfer.IsLoading())
		{
			delete[] grid->m_cells;
			grid->m_cells = new BfmeCellFC[grid->m_width * grid->m_height];
		}

		BfmeCellFC *cell = grid->m_cells;
		unsigned int scratch = 0;
		for (; scratch < (unsigned int)grid->m_height; ++scratch)
		{
			for (unsigned int x = 0; x < (unsigned int)grid->m_width;
				++x, ++cell)
			{
				cell->bfmeSeed(xfer);
			}
		}
	}
	else
	{
		Xfer &xfer = *reinterpret_cast<Xfer *>(target);
		unsigned int scratch = 0;
		unsigned int y = 0;
		if (y < (unsigned int)grid->m_height)
		{
			do
			{
				unsigned int width = (unsigned int)grid->m_width;
				unsigned char *cells =
					reinterpret_cast<unsigned char *>(grid->m_cells);
				unsigned int offset = width;
				offset *= y;
				unsigned char *rowData = cells + offset * sizeof(BfmeCellFC);
				unsigned int rowLength = width * sizeof(BfmeCellFC);
				scratch += BFMEComputeCRC(
					rowData,
					rowLength,
					0);
				++y;
			}
			while (y < (unsigned int)grid->m_height);
		}
		xfer == scratch;
	}

	if (reinterpret_cast<Xfer *>(target)->IsLoading())
		grid->bfmeVisitCells();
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
