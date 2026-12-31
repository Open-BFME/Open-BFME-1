// cl: /Igame/Libraries/Source/WWVegas/WWLib
// BaseHeightMapRenderObjClass::ParseEnvironmentData, retail 0x00749C20.
// The BEnvironmentData registration at 0x0074B09E passes thunk 0x00008706,
// which targets this callback.  Retail reads the terrain floats, force flag,
// macro texture name, and default texture name into the BaseHeightMap layout.

#include "../../../../GameEngine/Include/Common/ScalarTypes/Real.h"
typedef unsigned char Byte;
#include "../../../../GameEngine/Include/Common/ScalarTypes/Bool.h"

#include "../../../../Libraries/Source/string/StringBase.h"

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class DataChunkInput
{
public:
	// Returns AsciiString through the hidden return pointer.  Retail copy-
	// initialises the local straight from that pointer (no default
	// constructor runs), which no call through a member-pointer typedef
	// reproduces: a raw/out-pointer call default-constructs the local and
	// emits two extra zero stores, and a plain union member cannot be passed
	// by value (C2621).  So this one call keeps its linker mapping.
	AsciiString bfmeReadAsciiString();
};

struct DataChunkInfo
{
	char m_padding[8];
	unsigned short version;
};

class BaseHeightMapRenderObjClass
{
public:
	static Bool ParseEnvironmentData(DataChunkInput &file, DataChunkInfo *info, void *userData);

	char m_padding00[0x3018];
	Real m_environmentFirst;
	Real m_environmentSecond;
	char m_padding3020[0x4c];
	Bool m_environmentForce;
	char m_padding306d[3];
	AsciiString m_macroTextureName;
	AsciiString m_defaultTextureName;
};

extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

// Retail calls go through incremental-link thunks; call those directly.
extern "C" void __identifier("?readReal@DataChunkInput@@QAEMXZ")() throw(...);
extern "C" void __identifier("?readByte@DataChunkInput@@QAEDXZ")() throw(...);

extern "C" void __identifier("?updateMacroTexture@BaseHeightMapRenderObjClass@@QAEXVAsciiString@@_N@Z")() throw(...);
extern "C" void __identifier("?updateTexture@Gen006CBA30Owner@@QAEXVUnicodeString@@@Z")() throw(...);

#pragma comment(linker, "/alternatename:?bfmeReadAsciiString@DataChunkInput@@QAE?AVAsciiString@@XZ=?readAsciiString@DataChunkInput@@QAE?AVAsciiString@@XZ")

Bool BaseHeightMapRenderObjClass::ParseEnvironmentData(
	DataChunkInput &file, DataChunkInfo *info, void *userData)
{
	typedef Real (DataChunkInput::*ReadReal)();
	typedef Byte (DataChunkInput::*ReadByte)();
	typedef void (BaseHeightMapRenderObjClass::*UpdateMacroTexture)(AsciiString, Bool);
	typedef void (BaseHeightMapRenderObjClass::*UpdateTexture)(AsciiString);
	union { void (*fn)(); ReadReal call; } readReal = { __identifier("?readReal@DataChunkInput@@QAEMXZ") };
	union { void (*fn)(); ReadByte call; } readByte = { __identifier("?readByte@DataChunkInput@@QAEDXZ") };
	union { void (*fn)(); UpdateMacroTexture call; } updateMacroTexture = { __identifier("?updateMacroTexture@BaseHeightMapRenderObjClass@@QAEXVAsciiString@@_N@Z") };
	union { void (*fn)(); UpdateTexture call; } updateTexture = { __identifier("?updateTexture@Gen006CBA30Owner@@QAEXVUnicodeString@@@Z") };

	Bool force = false;
	Real first = TheTerrainRenderObject->m_environmentFirst;
	Real second = TheTerrainRenderObject->m_environmentSecond;

	if (info->version >= 3)
	{
		first = (file.*readReal.call)();
		second = (file.*readReal.call)();
	}

	TheTerrainRenderObject->m_environmentFirst = first;
	TheTerrainRenderObject->m_environmentSecond = second;

	if (info->version >= 2)
		force = (file.*readByte.call)();

	AsciiString textureName = file.bfmeReadAsciiString();
	(TheTerrainRenderObject->*updateMacroTexture.call)(textureName, force);
	textureName = file.bfmeReadAsciiString();
	(TheTerrainRenderObject->*updateTexture.call)(textureName);
	return true;
}
