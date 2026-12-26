// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
#include "dx8wrapper.h"

// Retail 0x00904BE0 creates a D3D texture for the 0x0090C2F0 texture object.
// The caller supplies the D3D pool and usage values after normalizing its
// public mode flags.  The error report uses the BFME index-buffer debug stream.

struct Rva00904BE0Texture;

extern void _bfme_debugRecordCallsite(int kind);

class Rva00904BE0Message
{
public:
	virtual Rva00904BE0Message *slot00(void *value);
	virtual void slot04(void);
	virtual void slot08(void);
	virtual void slot0c(void);
	virtual void slot10(void);
	virtual void slot14(void);
	virtual void slot18(void);
	virtual void slot1c(void);
	virtual void slot20(void);
	virtual void slot24(void);
	virtual void slot28(void);
	virtual void slot2c(void);
	virtual void slot30(void);
	virtual void slot34(void);
	virtual Rva00904BE0Message *slot38(const void *value);
	virtual void slot3c(void);
	virtual void slot40(void);
	virtual void slot44(void);
	virtual void slot48(void);
	virtual void slot4c(int value);
};

struct Rva00889690Obj
{
public:
	virtual void slot00(void);
	virtual void slot04(void);
	virtual void slot08(void);
	virtual void slot0c(void);
	virtual void slot10(void);
	virtual void slot14(void);
	virtual void slot18(void);
	virtual void slot1c(void);
	virtual void slot20(void);
	virtual void slot24(void);
	virtual void slot28(void);
	virtual void slot2c(void);
	virtual void slot30(void);
	virtual void slot34(void);
	virtual void slot38(void);
	virtual void slot3c(void);
	virtual void slot40(void);
	virtual void slot44(void);
	virtual void slot48(void);
	virtual void slot4c(void);
	virtual void slot50(void);
	virtual void slot54(void);
	virtual void slot58(void);
	virtual void slot5c(void);
	virtual void slot60(void);
	virtual void slot64(void);
	virtual void slot68(void);
	virtual Rva00904BE0Message *slot6c(int first, int second);
};

// Retail 0x01336E5C is ?g_Rva00F36E5C@@3PAXA (data_rows.csv,
// debug/Rva00F36E5C.cpp); g_rva00889690 was only a pin.
extern void *g_Rva00F36E5C;
#define g_rva00889690 ( *(Rva00889690Obj **)&g_Rva00F36E5C )

static __forceinline void Rva00904BE0Report(long result)
{
	if (result != 0)
	{
		_bfme_debugRecordCallsite(1);
		g_rva00889690->slot60();
		g_rva00889690->slot6c(0, 0)
			->slot38("DX8 error ")
			->slot00((void *)result)
			->slot4c(1);
	}
}

Rva00904BE0Texture *Rva00904BE0CreateTexture(
	unsigned width,
	unsigned height,
	unsigned format,
	unsigned mip_levels,
	unsigned pool,
	unsigned usage)
{
	IDirect3DTexture8 *texture = 0;

	if (usage == D3DUSAGE_RENDERTARGET)
	{
		long result = D3DXCreateTexture(
			DX8Wrapper::_Get_D3D_Device8(),
			width,
			height,
			mip_levels,
			D3DUSAGE_RENDERTARGET,
			static_cast<D3DFORMAT>(format),
			static_cast<D3DPOOL>(pool),
			&texture);
		if (result < 0)
			return 0;
		if (result == 0)
			return reinterpret_cast<Rva00904BE0Texture *>(texture);
		Rva00904BE0Report(result);
	}
	else
	{
		if (pool == D3DPOOL_MANAGED && usage == D3DUSAGE_DYNAMIC)
			usage = 0;

		long result = D3DXCreateTexture(
			DX8Wrapper::_Get_D3D_Device8(),
			width,
			height,
			mip_levels,
			usage,
			static_cast<D3DFORMAT>(format),
			static_cast<D3DPOOL>(pool),
			&texture);
		if (result == 0)
			return reinterpret_cast<Rva00904BE0Texture *>(texture);
		Rva00904BE0Report(result);
	}

	return reinterpret_cast<Rva00904BE0Texture *>(texture);
}
