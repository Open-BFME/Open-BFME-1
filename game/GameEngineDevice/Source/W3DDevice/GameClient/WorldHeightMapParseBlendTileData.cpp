// cl: /O2 /MD /EHsc /DNDEBUG /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include <string.h>
#include <vector>
#include <algorithm>

// WorldHeightMap::parseBlendTileData, retail 0x0074F1F0: reads the terrain's
// texture indices, passability bits, texture classes, blend tiles and cliff
// mappings from a map file, for every chunk version up to 15. A version 1 map
// is reduced to half its size at the end. The statements follow Open BFME 2's
// function (0x000B1173) and the class layout its offsets; this game also calls
// the engine's message pump between the sections.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

#include "ascii_string.h"

class DataChunkInput
{
public:
	int readInt();
	float readReal();
	char readByte();
	AsciiString readAsciiString();
	void readArrayOfBytes(char *ptr, int len);
};

struct DataChunkInfo
{
	char m_header[8];
	unsigned short version;
};

struct GlobalData
{
	char m_padding[0x40];
	int m_use3WayTerrainBlends;
};
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")

class GameEngine
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void serviceWindowsOS();
};
extern GameEngine *TheGameEngine;

inline void serviceWindowsOS()
{
	Sleep( 0 );
	if( TheGameEngine )
		TheGameEngine->serviceWindowsOS();
}

class Rva0074E620
{
public:
	void method(unsigned int count, unsigned char value);
	char *begin() { return (char *)m_start; }
	unsigned char *m_start;
	unsigned char *m_finish;
	unsigned char *m_endOfStorage;
};

struct Gen_t_0074e320_p16pod
{
	int blendNdx;
	unsigned char horiz;
	unsigned char vert;
	unsigned char rightDiagonal;
	unsigned char leftDiagonal;
	unsigned char inverted;
	unsigned char longDiagonal;
	int customBlendEdgeClass;
};

struct Rva0074F1F0CliffInfo
{
	float u0, v0, u1, v1, u2, v2, u3, v3;
	bool flip;
	bool mutant;
	short tileIndex;
};

class BfmeSubAJK : public _STL::vector<Rva0074F1F0CliffInfo>
{
public:
	void bfmeInitJK(int count);
	void resize(unsigned int count) { bfmeInitJK( count ); }
};

struct TXTextureClass
{
	int globalTextureClass;
	int firstTile;
	int numTiles;
	int width;
	int isBlendEdgeTile;
	AsciiString name;
	char m_pad18[0x10];
};

class TileData;

class BfmeGridWM
{
public:
	void walk();
};

class WorldHeightMap
{
protected:
	bool parseBlendTileData(DataChunkInput &file, DataChunkInfo *info);
	void readTexClass(TXTextureClass *textureClass, TileData **tiles);

	char m_base[8];
	int m_width;
	int m_height;
	int m_borderSize;
	char m_boundaries[12];
	int m_dataSize;
	unsigned char *m_data;
	Rva0074E620 m_vector28;
	int m_flipStateWidth;
	Rva0074E620 m_vector38;
	Rva0074E620 m_vector44;
	Rva0074E620 m_vector50;
	Rva0074E620 m_vector5c;
	Rva0074E620 m_vector68;
	Rva0074E620 m_vector74;
	Rva0074E620 m_vector80;
	short *m_tileNdxes;
	int *m_blendTileNdxes;
	int *m_cliffInfoNdxes;
	int *m_extraBlendTileNdxes;
	int m_numBitmapTiles;
	int m_numEdgeTiles;
	TileData *m_sourceTiles[0x1000];
	TileData *m_edgeTiles[0x1000];
	_STL::vector<Gen_t_0074e320_p16pod> m_blendedTiles;
	BfmeSubAJK m_cliffInfo;
	int m_numTextureClasses;
	TXTextureClass m_textureClasses[0x200];
	int m_numEdgeTextureClasses;
	TXTextureClass m_edgeTextureClasses[0x200];
};

bool WorldHeightMap::parseBlendTileData(DataChunkInput &file, DataChunkInfo *info)
{
	int i, j;
	int len = file.readInt();
	if( m_dataSize != len )
		throw 0xDEAD0005;

	m_tileNdxes = new short[m_dataSize];
	m_cliffInfoNdxes = new int[m_dataSize];
	m_blendTileNdxes = new int[m_dataSize];
	m_extraBlendTileNdxes = new int[m_dataSize];

	int numBytesX = (m_width + 7) / 8;
	int numBytesY = m_height;
	m_flipStateWidth = numBytesX;
	m_vector28.method( numBytesX * numBytesY, 0 );
	m_vector38.method( numBytesX * numBytesY, 0 );
	m_vector5c.method( numBytesX * numBytesY, 0 );
	m_vector68.method( numBytesX * numBytesY, 0 );
	m_vector74.method( numBytesX * numBytesY, 0 );
	m_vector80.method( numBytesX * numBytesY, 0 );
	serviceWindowsOS();
	m_vector44.method( numBytesX * numBytesY, 0 );
	m_vector50.method( numBytesX * numBytesY, 0xff );

	file.readArrayOfBytes( (char *)m_tileNdxes, m_dataSize * sizeof( short ) );
	if( info->version >= 12 )
	{
		file.readArrayOfBytes( (char *)m_blendTileNdxes, m_dataSize * sizeof( int ) );
		file.readArrayOfBytes( (char *)m_extraBlendTileNdxes, m_dataSize * sizeof( int ) );
	}
	else
	{
		_STL::vector<short> temp( m_dataSize );
		file.readArrayOfBytes( (char *)temp.begin(), m_dataSize * sizeof( short ) );
		_STL::copy( temp.begin(), temp.end(), m_blendTileNdxes );
		if( info->version >= 6 )
		{
			file.readArrayOfBytes( (char *)temp.begin(), m_dataSize * sizeof( short ) );
			_STL::copy( temp.begin(), temp.end(), m_extraBlendTileNdxes );
		}
	}
	if( !TheWritableGlobalData->m_use3WayTerrainBlends )
		memset( m_extraBlendTileNdxes, 0, m_dataSize * sizeof( int ) );
	serviceWindowsOS();

	if( info->version >= 14 )
	{
		file.readArrayOfBytes( (char *)m_cliffInfoNdxes, m_dataSize * sizeof( int ) );
	}
	else if( info->version >= 5 )
	{
		_STL::vector<short> temp( m_dataSize );
		file.readArrayOfBytes( (char *)temp.begin(), m_dataSize * sizeof( short ) );
		_STL::copy( temp.begin(), temp.end(), m_cliffInfoNdxes );
	}
	serviceWindowsOS();

	if( info->version >= 7 )
	{
		if( info->version == 7 )
		{
			int byteWidth = (m_width + 1) / 8;
			file.readArrayOfBytes( m_vector38.begin(), m_height * byteWidth );
		}
		else
			file.readArrayOfBytes( m_vector38.begin(), m_height * m_flipStateWidth );
	}
	if( info->version < 9 )
		((BfmeGridWM *)this)->walk();
	if( info->version >= 11 )
		file.readArrayOfBytes( m_vector68.begin(), m_height * m_flipStateWidth );
	if( info->version >= 10 )
		file.readArrayOfBytes( m_vector5c.begin(), m_height * m_flipStateWidth );
	if( info->version >= 13 )
		file.readArrayOfBytes( m_vector74.begin(), m_height * m_flipStateWidth );
	if( info->version >= 15 )
		file.readArrayOfBytes( m_vector80.begin(), m_height * m_flipStateWidth );
	serviceWindowsOS();

	m_numBitmapTiles = file.readInt();
	int numBlendedTiles = file.readInt();
	int numCliffInfo = 1;
	if( info->version >= 5 )
		numCliffInfo = file.readInt();
	m_numTextureClasses = file.readInt();
	serviceWindowsOS();
	for( i = 0; i < m_numTextureClasses; ++i )
	{
		m_textureClasses[i].globalTextureClass = -1;
		m_textureClasses[i].firstTile = file.readInt();
		m_textureClasses[i].numTiles = file.readInt();
		m_textureClasses[i].width = file.readInt();
		file.readInt();
		m_textureClasses[i].name = file.readAsciiString();
		readTexClass( &m_textureClasses[i], m_sourceTiles );
	}

	m_numEdgeTextureClasses = 0;
	m_numEdgeTiles = 0;
	Sleep( 0 );
	if( info->version >= 4 )
	{
		m_numEdgeTiles = file.readInt();
		m_numEdgeTextureClasses = file.readInt();
		for( i = 0; i < m_numEdgeTextureClasses; ++i )
		{
			m_edgeTextureClasses[i].globalTextureClass = -1;
			m_edgeTextureClasses[i].firstTile = file.readInt();
			m_edgeTextureClasses[i].numTiles = file.readInt();
			m_edgeTextureClasses[i].width = file.readInt();
			m_edgeTextureClasses[i].name = file.readAsciiString();
			readTexClass( &m_edgeTextureClasses[i], m_edgeTiles );
		}
	}
	serviceWindowsOS();

	m_blendedTiles.resize( numBlendedTiles );
	for( i = 1; i < m_blendedTiles.size(); ++i )
	{
		m_blendedTiles[i].blendNdx = file.readInt();
		m_blendedTiles[i].horiz = file.readByte();
		m_blendedTiles[i].vert = file.readByte();
		m_blendedTiles[i].rightDiagonal = file.readByte();
		m_blendedTiles[i].leftDiagonal = file.readByte();
		m_blendedTiles[i].inverted = file.readByte();
		if( !TheWritableGlobalData->m_use3WayTerrainBlends )
			m_blendedTiles[i].inverted &= ~2;
		if( info->version >= 3 )
			m_blendedTiles[i].longDiagonal = file.readByte();
		else
			m_blendedTiles[i].longDiagonal = 0;
		if( info->version >= 4 )
			m_blendedTiles[i].customBlendEdgeClass = file.readInt();
		else
			m_blendedTiles[i].customBlendEdgeClass = -1;
		if( file.readInt() != 0x7ADA0000 )
			throw 0xDEAD0005;
	}
	serviceWindowsOS();

	m_cliffInfo.resize( numCliffInfo );
	if( info->version >= 5 )
	{
		for( i = 1; i < m_cliffInfo.size(); ++i )
		{
			m_cliffInfo[i].tileIndex = file.readInt();
			m_cliffInfo[i].u0 = file.readReal();
			m_cliffInfo[i].v0 = file.readReal();
			m_cliffInfo[i].u1 = file.readReal();
			m_cliffInfo[i].v1 = file.readReal();
			m_cliffInfo[i].u2 = file.readReal();
			m_cliffInfo[i].v2 = file.readReal();
			m_cliffInfo[i].u3 = file.readReal();
			m_cliffInfo[i].v3 = file.readReal();
			m_cliffInfo[i].flip = file.readByte() != 0;
			m_cliffInfo[i].mutant = file.readByte() != 0;
		}
	}

	if( info->version == 1 )
	{
		int newWidth = (m_width + 1) / 2;
		int newHeight = (m_height + 1) / 2;
		for( int i = 0; i < newHeight; ++i )
		{
			for( j = 0; j < newWidth; ++j )
			{
				m_tileNdxes[i * newWidth + j] = m_tileNdxes[2 * i * m_width + 2 * j];
				m_blendTileNdxes[i * newWidth + j] = 0;
				m_extraBlendTileNdxes[i * newWidth + j] = 0;
				m_cliffInfoNdxes[i * newWidth + j] = 0;
			}
		}
		m_blendedTiles.resize( 1 );
		m_cliffInfo.resize( 1 );
		m_width = newWidth;
		m_height = newHeight;
		m_dataSize = m_width * m_height;
	}
	return true;
}
