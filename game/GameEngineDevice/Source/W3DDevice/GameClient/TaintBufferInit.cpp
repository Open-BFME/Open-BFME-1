// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00727050: initialize the BFME taint/shroud cell buffers.
//
// TaintBuffer is a descriptive name, not a recovered EA one.  What the exe
// proves is the subject: the GlobalData FieldParse table at 0x00C77018 maps the
// INI keys TaintOn to +0xCF5, TaintAlpha to +0xCA0 and TaintColor to +0xC88
// (targets/game/reverse/field_names.csv), every body in this family gates on TheWritableGlobalData
// ->m_taintOn, TaintBuffer::init drives TheTaintManager -- the literal at 0x79060 --
// and the shaders it feeds are shaders\terraintaint.pso and terraintaint2.pso.
// The object itself is the render-side cell buffer for that overlay: a cell grid
// sized from WorldHeightMap, a destination texture it reacquires, and a dirty-cell
// set, which is the same shape W3DShroud has for the shroud.  No __FILE__ literal
// reaches this code run, so the retail class name is still unknown.

#include <string.h>

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern "C" __declspec(dllimport) double __cdecl ceil(double value);
extern "C" __declspec(dllimport) double __cdecl floor(double value);

__forceinline Real bfmeFloatCeil27050(Real value)
{
	return (Real)ceil((double)value);
}

__forceinline Real bfmeFloatFloor27050(Real value)
{
	return (Real)floor((double)value);
}

__forceinline long bfmeFloatToLong27050(Real value)
{
	long result;
	__asm
	{
		fld [value]
		fistp [result]
	}
	return result;
}

void *__cdecl operator new[](unsigned int size);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GlobalData.h
class GlobalData
{
public:
	unsigned char m_pad00[0xCA0];
	unsigned char m_taintAlpha;
	unsigned char m_padCA1[0xCF5 - 0xCA1];
	unsigned char m_taintOn;
};

extern GlobalData *TheWritableGlobalData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/WorldHeightMap.h
class WorldHeightMap
{
public:
	unsigned char m_pad00[8];
	int m_width;
	int m_height;
	int m_borderSize;
	unsigned char m_pad14[0x120E8 - 0x14];
	int m_drawWidth;
	int m_drawHeight;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureBaseClass
{
public:
	void Release_Ref();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/textureloader.h
class TextureLoader
{
public:
	static void Validate_Texture_Size(unsigned &width, unsigned &height);
};

// The call resolves straight to the retail body at 0x009056F0, whose one identity
// is the real ?Validate_Texture_Size@TextureLoader@@SAXAAI0@Z (game/Libraries/
// Source/WWVegas/WW3D2/TextureLoaderValidateTextureSize.cpp); the alternate name
// ?d_009056f0@@YAXXZ was the retired gen-dump scaffold for those same bytes.

void W3DRadarResetLock(void);
char bfmeUnlock1179(void);

// retail routes this call through the ILT thunk at 0x0002CFE3
extern "C" void __identifier("?fill@TaintBuffer@@QAEXE@Z")() throw(...);

class TaintBufferFillThunk
{
public:
	void fill(unsigned char alpha);
};

// retail routes this call through the ILT thunk at 0x000357D3
extern "C" void __identifier("?ReAcquireResources@TaintBuffer@@QAEEXZ")() throw(...);

class TaintBufferReAcquireThunk
{
public:
	void reacquire(void);
};

// The body this calls lives at 0x00880E30, whose one identity in the ledger is
// ?m@Gen_00880e30@@QAEXXZ, so the class and member are spelled to that name.
class Gen_00880e30
{
public:
	void m(void);
};

class TaintManager;
extern TaintManager *TheTaintManager;


class TaintBuffer
{
public:
	void init(WorldHeightMap *map, Real worldCellSizeX, Real worldCellSizeY);

private:
	int m_numCellsX;
	int m_numCellsY;
	int m_numMaxVisibleCellsX;
	int m_numMaxVisibleCellsY;
	Real m_cellWidth;
	Real m_cellHeight;
	unsigned char *m_taintData;
	void *m_dstTexture;
	int m_dstTextureWidth;
	int m_dstTextureHeight;
	unsigned char m_pad28[0x38 - 0x28];
	unsigned char *m_cellLevels;
	unsigned char *m_referenceCellLevels;
};

// ?init@TaintBuffer@@QAEXPAVWorldHeightMap@@MM@Z
void TaintBuffer::init(WorldHeightMap *map, Real worldCellSizeX,
	Real worldCellSizeY)
{
	int dstTextureWidth = 0;
	int dstTextureHeight = 0;
	// Retail calls the taint fill through the ILT thunk at 0x0002CFE3, so the
	// call target is named directly instead of through a stand-in member.
	union { void (*fn)(); void (TaintBufferFillThunk::*call)(unsigned char); }
		fillThunk = { __identifier("?fill@TaintBuffer@@QAEXE@Z") };
	union { void (*fn)(); void (TaintBufferReAcquireThunk::*call)(void); }
		reacquireThunk = { __identifier("?ReAcquireResources@TaintBuffer@@QAEEXZ") };
	m_cellWidth = worldCellSizeX;
	m_cellHeight = worldCellSizeY;

	if (map)
	{
		m_numCellsX = bfmeFloatToLong27050(bfmeFloatCeil27050(
			(Real)(map->m_width - 1 - map->m_borderSize * 2)
				/ m_cellWidth * 10.0f));
		m_numCellsY = bfmeFloatToLong27050(bfmeFloatCeil27050(
			(Real)(map->m_height - 1 - map->m_borderSize * 2)
				/ m_cellHeight * 10.0f));

		dstTextureWidth = m_numMaxVisibleCellsX =
			bfmeFloatToLong27050(bfmeFloatFloor27050(
				(Real)(map->m_drawWidth - 1) / m_cellWidth * 10.0f)) + 1;
		dstTextureHeight = m_numMaxVisibleCellsY =
			bfmeFloatToLong27050(bfmeFloatFloor27050(
				(Real)(map->m_drawHeight - 1) / m_cellHeight * 10.0f)) + 1;

		dstTextureWidth = m_numCellsX;
		dstTextureHeight = m_numCellsY;
		dstTextureWidth += 2;
		dstTextureHeight += 2;
		W3DRadarResetLock();
		TextureLoader::Validate_Texture_Size((unsigned &)dstTextureWidth, (unsigned &)dstTextureHeight);
		bfmeUnlock1179();
	}

	m_cellLevels = new unsigned char[*(volatile int *)&m_numCellsX * m_numCellsY];
	m_referenceCellLevels = new unsigned char[*(volatile int *)&m_numCellsX * m_numCellsY];
	memset(m_referenceCellLevels, 0x80, *(volatile int *)&m_numCellsX * m_numCellsY);
	memset(m_cellLevels, 0x80, *(volatile int *)&m_numCellsX * m_numCellsY);

	if (TheWritableGlobalData && TheWritableGlobalData->m_taintOn)
	{
		m_taintData = new unsigned char[*(volatile int *)&m_numCellsX * m_numCellsY * 4];
		memset(m_taintData, 0, *(volatile int *)&m_numCellsX * m_numCellsY * 4);
	}

	if (TheWritableGlobalData && TheWritableGlobalData->m_taintOn)
		(reinterpret_cast<TaintBufferFillThunk *>(this)->*fillThunk.call)(
			TheWritableGlobalData->m_taintAlpha);

	if (dstTextureWidth != m_dstTextureWidth ||
		dstTextureHeight != m_dstTextureHeight)
	{
		if (m_dstTexture)
		{
			void *&dstTexture = m_dstTexture;
			if (dstTexture)
			{
				reinterpret_cast<TextureBaseClass *>(dstTexture)->Release_Ref();
				m_dstTexture = 0;
				TheWritableGlobalData;
			}
		}
	}

		if (!m_dstTexture)
		{
			m_dstTextureWidth = dstTextureWidth;
			m_dstTextureHeight = dstTextureHeight;
			(reinterpret_cast<TaintBufferReAcquireThunk *>(this)->*reacquireThunk.call)();
		}

	if (TheWritableGlobalData && TheWritableGlobalData->m_taintOn &&
		(*reinterpret_cast<Gen_00880e30 **>(&TheTaintManager)))
		(*reinterpret_cast<Gen_00880e30 **>(&TheTaintManager))->m();
}
