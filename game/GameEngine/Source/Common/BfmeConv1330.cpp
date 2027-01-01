// stlport
// Open-BFME5 conversions.

// The lookup below is GameLogic::findObjectByID; GameLogicObjectLookup.h holds
// the declaration (its body stays in Thing/GameLogicFindObjectByID.cpp).
#include "Thing/GameLogicObjectLookup.h"
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

extern "C" void __identifier( "?maxHeightAlongLine@HeightMapOwner006C6910@@QBEMPBUCoord3D@@0@Z" )() throw( ... );
class BfmeSrcUDB
{
public:
	__forceinline float bfmeCallUDB( int a, int b )
	{
		union { void (*symbol)(); float (BfmeSrcUDB::*member)( int, int ); } call;
		call.symbol = &__identifier( "?maxHeightAlongLine@HeightMapOwner006C6910@@QBEMPBUCoord3D@@0@Z" );
		return (this->*call.member)( a, b );
	}
};

// Retail 0x012f7fe0: use the existing data owner; retain the local pointee view.
extern class BaseHeightMapRenderObjClass *TheTerrainRenderObject;
extern const float g_rva01075350;

float __stdcall bfmeGoUDB(int a, int b)
{
	if (reinterpret_cast<BfmeSrcUDB *>(TheTerrainRenderObject))
		return reinterpret_cast<BfmeSrcUDB *>(TheTerrainRenderObject)->bfmeCallUDB(a, b);
	return g_rva01075350;
}

class TextureBaseClass
{
public:
	void Release_Ref();
};

class BfmeHandleCX;
extern BfmeHandleCX g_bfmeCurrentCZ;

int bfmeGoUDC(void)
{
	if ((*reinterpret_cast<TextureBaseClass **>(&g_bfmeCurrentCZ))) {
		(*reinterpret_cast<TextureBaseClass **>(&g_bfmeCurrentCZ))->Release_Ref();
		(*reinterpret_cast<TextureBaseClass **>(&g_bfmeCurrentCZ)) = 0;
	}
	return 1;
}

class BfmeThingHD
{
public:
	char *bfmeGoHD(int key);
};

class BfmeMgrUDD
{
public:
	char m_bfmePad[0x28];
	BfmeThingHD *m_bfmeSub;
};

// Retail 0x012F1028 is EA's `LivingWorldLogic *TheLivingWorldLogic`, defined
// once in game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogic.cpp.
// BfmeMgrUDD above is this TU's own view of that address, so the read casts.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

class BfmeThingUDD
{
public:
	void *bfmeGoUDD();
	char m_bfmePad[0x2c];
	int m_bfmeKey;
};

void *BfmeThingUDD::bfmeGoUDD()
{
	int k = m_bfmeKey;
	BfmeThingHD *s = ((BfmeMgrUDD *)TheLivingWorldLogic)->m_bfmeSub;
	if (s)
		return s->bfmeGoHD(k);
	return &AsciiString::TheEmptyString;
}

class BfmeRecUDE
{
public:
	virtual void bfmeV0UDE() = 0;
	virtual void bfmeV1UDE() = 0;
	virtual void bfmeV2UDE() = 0;
	virtual void bfmeV3UDE() = 0;
	virtual void bfmeV4UDE() = 0;
	virtual void bfmeV5UDE() = 0;
	virtual void bfmeV6UDE() = 0;
	virtual void bfmeV7UDE() = 0;
	virtual void bfmeV8UDE() = 0;
	virtual void bfmeV9UDE() = 0;
	virtual void *bfmeGetUDE() = 0;
};

// Retail's global at 0x012F0898 is EA's `GameLogic *TheGameLogic`, defined once
// in game/GameEngine/Source/GameLogic/System/GameLogic.cpp; Thing/GameLogicObjectLookup.h
// above already declares the real GameLogic view this TU calls through.
extern GameLogic *TheGameLogic;

class BfmeThingUDE
{
public:
	void *bfmeGoUDE();
	char m_bfmePad[0x60];
	int m_bfmeKey;
};

void *BfmeThingUDE::bfmeGoUDE()
{
	BfmeRecUDE *r = reinterpret_cast<BfmeRecUDE *>(
		TheGameLogic->findObjectByID(m_bfmeKey));
	if (r)
		return r->bfmeGetUDE();
	return 0;
}
