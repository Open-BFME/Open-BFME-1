// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00729180: W3DTerrainBackground::updateTexture. BFME returns whether
// it built the double resolution texture. Zero Hour's body has one texture per
// multiplier; here the tile keeps only the one at +0x30.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

class TextureClass
{
public:
	void Release_Ref();

	const void *const *m_vtable;
	unsigned short m_refs;
};

class ShroudFilter
{
public:
	unsigned char m_pad00[ 0x0c ];
	int m_uAddrMode;
	int m_vAddrMode;
};

class ShroudTexture
{
public:
	~ShroudTexture() { if (m_texture) m_texture->Release_Ref(); }
	ShroudTexture &operator=( const ShroudTexture &o )
	{
		if (o.m_texture)
			o.m_texture->m_refs++;
		if (m_texture)
			m_texture->Release_Ref();
		m_texture = o.m_texture;
		return *this;
	}
	void clear()
	{
		if (m_texture)
		{
			m_texture->Release_Ref();
			m_texture = 0;
		}
	}
	ShroudFilter *getFilter();

	TextureClass *m_texture;
};

class WorldHeightMap
{
public:
	ShroudTexture rva0074C4F0( int xOrigin, int yOrigin, int width, int pixelsPerGrid, int format );
};

class Gen0090DF10
{
public:
	void handle();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GlobalData.h
class GlobalData
{
public:
	unsigned char m_pad00[ 0xecc ];
	int m_ecc;
};

extern GlobalData *TheWritableGlobalData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DTerrainBackground.h
class W3DTerrainBackground
{
public:
	Bool updateTexture( void );

private:
	enum { CULL_STATUS_UNKNOWN, CULL_STATUS_VISIBLE, CULL_STATUS_INVISIBLE } m_cullStatus;
	unsigned char m_pad04[ 0x2c ];
	ShroudTexture m_terrainTexture2X;			// +0x30
	enum { TEX4X = 4, TEX2X = 2, TEX1X = 1 } m_texMultiplier;	// +0x34
	unsigned char m_pad38[ 0x08 ];
	int m_xOrigin;								// +0x40
	int m_yOrigin;								// +0x44
	int m_width;								// +0x48
	WorldHeightMap *m_map;						// +0x4c
	unsigned char m_pad50[ 0x24 ];
	Bool m_refresh;							// +0x74
};

// ?updateTexture@W3DTerrainBackground@@QAE_NXZ
Bool W3DTerrainBackground::updateTexture( void )
{
	if (m_cullStatus == CULL_STATUS_INVISIBLE)
	{
		m_terrainTexture2X.clear();
		return false;
	}
	if (m_texMultiplier == TEX4X || TheWritableGlobalData->m_ecc)
	{
		if (!m_terrainTexture2X.m_texture)
		{
			m_terrainTexture2X = m_map->rva0074C4F0( m_xOrigin, m_yOrigin, m_width, 32, 0x19 );
			m_terrainTexture2X.getFilter()->m_uAddrMode = 1;
			m_terrainTexture2X.getFilter()->m_vAddrMode = 1;
			if (m_refresh)
				reinterpret_cast<Gen0090DF10 *>( &m_terrainTexture2X )->handle();
			return true;
		}
	}
	else
	{
		m_terrainTexture2X.clear();
	}
	return false;
}
