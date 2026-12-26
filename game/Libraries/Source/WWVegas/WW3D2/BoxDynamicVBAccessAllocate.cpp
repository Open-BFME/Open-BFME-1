// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
#include "dx8vertexbuffer.h"
#include "dx8wrapper.h"

// BoxDynamicVBAccessClass DX8 per-slot allocator at retail RVA 0091F5B0
// (384 bytes). The matched constructor at RVA 0091F730 calls this when
// type == 2; the sorting-array path is owned by
// BoxDynamicVBAccess_AllocateSorting.cpp at RVA 0091F040.
// BFME 1 allocates 32 bytes and writes the start flag at +0x18.
typedef char CheckBoxVertexBufferSize[sizeof(DX8VertexBufferClass) == 0x20 ? 1 : -1];

class BfmeDynamicVertexBuffer
{
public:
	virtual void Delete_This(void);
	int m_bfmeNumRefs;

	void Add_Ref(void)
	{
		++m_bfmeNumRefs;
	}

	void Release_Ref(void)
	{
		--m_bfmeNumRefs;
		if (m_bfmeNumRefs == 0)
			Delete_This();
	}
};

// The existing 15-slot array uses this view of each buffer.
class BfmeDX8VertexBuffer : public BfmeDynamicVertexBuffer
{
public:
	int m_bfme08;
	int m_bfme0C;
	int m_bfme10;
	int m_bfme14;
	unsigned char m_startFlag;
	unsigned char m_bfmePad[7];
};

extern bool BfmeDynamicDX8VertexBufferInUse[];
extern unsigned short BfmeDynamicDX8VertexBufferOffset[];
extern unsigned short BfmeDynamicDX8VertexBufferSize[];
extern BfmeDX8VertexBuffer *BfmeDynamicDX8VertexBuffer[];
extern const unsigned BfmeDynamicFVFTable[];


class BoxDynamicVBAccessClass
{
	void *m_unused;
	unsigned m_type;
	int m_index;
	int m_start;
	unsigned short m_vertexCount;
	unsigned short m_vertexBufferOffset;
	BfmeDynamicVertexBuffer *m_vertexBuffer;

	void bfmeAllocateSorting();
};

// The sorting-array path at RVA 0091F040 is owned by
// BoxDynamicVBAccess_AllocateSorting.cpp.

void BoxDynamicVBAccessClass::bfmeAllocateSorting()
{
	BfmeDynamicDX8VertexBufferInUse[m_index] = 1;
	if (m_vertexCount > BfmeDynamicDX8VertexBufferSize[m_index])
	{
		BfmeDX8VertexBuffer *buffer = BfmeDynamicDX8VertexBuffer[m_index];
		if (buffer != 0)
		{
			buffer->Release_Ref();
			BfmeDynamicDX8VertexBuffer[m_index] = 0;
		}
		BfmeDynamicDX8VertexBufferSize[m_index] = m_vertexCount;
		if (BfmeDynamicDX8VertexBufferSize[m_index] < 0x1388)
			BfmeDynamicDX8VertexBufferSize[m_index] = 0x1388;
	}
	if (BfmeDynamicDX8VertexBuffer[m_index] == 0)
	{
		DX8VertexBufferClass::UsageType usage = DX8VertexBufferClass::USAGE_DYNAMIC;
		// Retail reads the N-patch flag at +0x13B. The shared caps view uses +0xDF.
		if (reinterpret_cast<const unsigned char *>(DX8Wrapper::Get_Current_Caps())[0x13B])
			usage = (DX8VertexBufferClass::UsageType)(usage | DX8VertexBufferClass::USAGE_NPATCHES);
		BfmeDynamicDX8VertexBuffer[m_index] =
			reinterpret_cast<BfmeDX8VertexBuffer *>(new DX8VertexBufferClass(
				BfmeDynamicFVFTable[m_index],
				BfmeDynamicDX8VertexBufferSize[m_index],
				usage,
				0));
		BfmeDynamicDX8VertexBufferOffset[m_index] = 0;
	}
	BfmeDynamicDX8VertexBuffer[m_index]->m_startFlag = (unsigned char)(m_start != 0);
	if ((unsigned)m_vertexCount + BfmeDynamicDX8VertexBufferOffset[m_index] > BfmeDynamicDX8VertexBufferSize[m_index])
		BfmeDynamicDX8VertexBufferOffset[m_index] = 0;
	if (BfmeDynamicDX8VertexBuffer[m_index] != 0)
		BfmeDynamicDX8VertexBuffer[m_index]->Add_Ref();
	if (m_vertexBuffer != 0)
		m_vertexBuffer->Release_Ref();
	m_vertexBuffer = BfmeDynamicDX8VertexBuffer[m_index];
	m_vertexBufferOffset = BfmeDynamicDX8VertexBufferOffset[m_index];
}
