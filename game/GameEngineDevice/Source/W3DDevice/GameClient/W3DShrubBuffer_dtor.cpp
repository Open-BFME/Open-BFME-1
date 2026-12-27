// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// W3DShrubBuffer destructor, retail 0x007206E0: clearAllTrees (0x0071C7E0), freeTreeBuffers
// (0x0071C2D0), then the members at +0x1450 to +0x1E3914 unwind in reverse order.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureBaseClass
{
public:
	void Release_Ref(void);
};

class Rva007206E0TextureRef
{
public:
	Rva007206E0TextureRef(void) : m_p(0) {}
	~Rva007206E0TextureRef(void)
	{
		if (m_p)
			m_p->Release_Ref();
	}

	TextureBaseClass *m_p;
};

// The BFME reset-list object is 0x28 bytes here.  Its destructor is the
// already matched 0x0094CDF0 body; the larger opaque tail preserves the
// W3DShrubBuffer offsets without inventing its node representation.
class Gen_uwm_0094cdf0
{
public:
	~Gen_uwm_0094cdf0(void);

private:
	unsigned char m_body[0x28];
};

// The tree-type element destructor is reached through the existing ILT at
// 0x00432CF9 (which targets the matched 0x0071EA00 destructor).
class TTreeType
{
public:
	~TTreeType(void);

private:
	unsigned char m_body[0x5C];
};

#include "../../../../GameEngine/Source/Common/System/snapshot.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DTreeBuffer.h
class W3DShrubBuffer : public Snapshot
{
public:
	virtual ~W3DShrubBuffer(void);
	void clearAllTrees(void);
	void freeTreeBuffers(void);

protected:
	virtual void LoadPostProcess(void);
	virtual const char *GetSnapshotName(void);
	virtual void DoXfer(Xfer &xfer);

private:
	unsigned char m_pad0004[0x1450 - 4];
	Rva007206E0TextureRef m_texture1450;
	Rva007206E0TextureRef m_texture1454;
	Gen_uwm_0094cdf0 m_resetList1458;
	Gen_uwm_0094cdf0 m_resetList1480;
	unsigned char m_pad14A8[0x1E1CCC - 0x14A8];
	bool m_flag1E1CCC;
	bool m_flag1E1CCD;
	unsigned char m_pad1E1CCE[3];
	bool m_flag1E1CD1;
	unsigned char m_pad1E1CD2[2];
	TTreeType m_treeTypes[64];
	unsigned char m_pad1E33D4[0x1E3914 - 0x1E33D4];
	Rva007206E0TextureRef m_treeTexture;
	unsigned char m_pad1E3918[4];
	bool m_flag1E391C;
};

// The 64-element m_treeTypes array is destroyed through the CRT array-dtor
// helper, which takes the ELEMENT DESTRUCTOR'S ADDRESS as a 32-bit immediate
// (`push offset ??1TTreeType@@QAE@XZ; push 40h; push 5Ch; lea; push; call
// ??_M@YGXPAXIHP6EX0@Z@Z`, at +0x4b and again in the funclet).  The compiler
// always materialises that address from the element type's own mangled
// destructor name, so no clean C++ can make it the ILT at 0x00432CF9, and the
// alternate name stays.  Removing it would need a hand-written push of the
// thunk plus a call to the CRT helper, which no declaration can name.
#pragma comment(linker, "/alternatename:??1TTreeType@@QAE@XZ=?j_00032cf9@@YAXXZ")
// ??1W3DShrubBuffer@@UAE@XZ
extern "C" void __identifier("?freeTreeBuffers@W3DShrubBuffer@@QAEXXZ")() throw(...);

W3DShrubBuffer::~W3DShrubBuffer(void)
{
	clearAllTrees();
	((void (__fastcall *)(W3DShrubBuffer *))__identifier("?freeTreeBuffers@W3DShrubBuffer@@QAEXXZ"))(this);
}

// Slots 1 and 2 of the table at VA 0x01120F94; identity_evidence/010a1678-four-snapshot-tables.md.
void W3DShrubBuffer::LoadPostProcess()
{
	m_flag1E1CD1 = true;
	m_flag1E391C = true;
	m_flag1E1CCC = true;
	m_flag1E1CCD = true;
}

const char *W3DShrubBuffer::GetSnapshotName()
{
	return "W3DShrubBuffer";
}
