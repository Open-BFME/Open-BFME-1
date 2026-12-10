class BfmeDynBufXZ
{
public:
	virtual void bfmeDropXZ();

	int m_bfmeRefsXZ;
};

class BFMEVertexFVFInfo
{
public:
	void Rva00964150(unsigned int fvf, unsigned int vertex_size);

	unsigned char m_bfmePadXZ[0x40];
};

// The six 15-entry tables are rowed in data_rows.csv: BfmeDynamicDX8VertexBuffer
// (0x01346754), BfmeDynamicFVFTable (.rdata 0x0113BD28) and BfmeDynamicDX8VertexBufferSize
// (0x013467B4) and BfmeDynamicVBSlots (0x013467F0) in DynamicVBAccessClassDeinitBFME.cpp,
// BfmeDynamicDX8VertexBufferInUse (0x01346740) and ...Offset (0x01346794) in
// BoxDynamicVBAccessClassDestructor.cpp. The old spellings stay as this TU's views.
class BfmeDX8VertexBuffer;
extern BfmeDX8VertexBuffer *BfmeDynamicDX8VertexBuffer[];
extern const unsigned int BfmeDynamicFVFTable[];
extern bool BfmeDynamicDX8VertexBufferInUse[];
extern unsigned short BfmeDynamicDX8VertexBufferSize[];
extern unsigned short BfmeDynamicDX8VertexBufferOffset[];
extern BFMEVertexFVFInfo BfmeDynamicVBSlots[];
#define _bfmeDynBufXZ ((BfmeDynBufXZ **)BfmeDynamicDX8VertexBuffer)
#define _bfmeDynFvfXZ BfmeDynamicFVFTable
#define _bfmeDynInUseXZ BfmeDynamicDX8VertexBufferInUse
#define _bfmeDynSizeXZ BfmeDynamicDX8VertexBufferSize
#define _bfmeDynOffsetXZ BfmeDynamicDX8VertexBufferOffset
#define _bfmeDynElemXZ BfmeDynamicVBSlots

void bfmeResetDynXZ()
{
	int i;

	// Retail iterates 15 elements: 0x013467F0 through the exclusive end
	// 0x01346BB0 in 0x40-byte steps.
	for (i = 0; i < 15; i++)
	{
		BfmeDynBufXZ *buf = _bfmeDynBufXZ[i];

		if (buf != 0)
		{
			if (--buf->m_bfmeRefsXZ == 0)
				buf->bfmeDropXZ();

			_bfmeDynBufXZ[i] = 0;
		}

		_bfmeDynInUseXZ[i] = 0;
		_bfmeDynSizeXZ[i] = 0x1388;
		_bfmeDynOffsetXZ[i] = 0;

		_bfmeDynElemXZ[i].Rva00964150(_bfmeDynFvfXZ[i], 0);
	}
}
