// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// ?flushOccludedObjectsIntoStencil@RTS3DScene@@IAEXAAVRenderInfoClass@@@Z
// Retail 0x00714810 (2290 bytes), called by RTS3DScene::Flush through ILT 0x00001299.
// Sorts the units that may be hidden by player, draws each player's units with that
// player's stencil value, draws the occluders and the remaining objects over them,
// and then fills the hidden parts with the player colors. Zero Hour's W3DScene.cpp
// has the same method; BFME 2 has it at 0x00070841 (open-bfme-2,
// RTS3DSceneFlushOccludedObjectsIntoStencil.cpp). Unlike Zero Hour, BFME handles 32
// players, draws even without occluders, gives templates three stencil bits of their
// own (+0x482, mask 0x380) and passes a stencil mask to the full-screen fill
// (Rva00711600FilterDraw). Offsets here are BFME 1's.
#define Matrix4x4 Matrix4

#include "Lib/BaseType.h"
#include "../../../../Libraries/Source/WWVegas/WW3D2/rendobj.h"
#include "WW3D2/RInfo.h"
#include "WW3D2/dx8wrapper.h"
#include "../../../../Libraries/Source/WWVegas/WW3D2/colorspace.h"

// BFME stores the mesh renderer as a pointer at 0x0134B0E8.
class DX8MeshRendererClass
{
public:
	void Flush();
};
extern DX8MeshRendererClass *TheDX8MeshRenderer;

class Player
{
public:
	Int getPlayerIndex() const { return m_playerIndex; }
	Int getPlayerColor() const { return m_color; }

private:
	char m_pad000[0x24];
	Int m_playerIndex;					// +0x24
	char m_pad028[0x1c4 - 0x28];
	Int m_color;						// +0x1C4
};

class PlayerList
{
public:
	Player *getLocalPlayer() const { return m_local; }

private:
	char m_pad000[0xc];
	Player *m_local;					// +0x0C
};
extern PlayerList *ThePlayerList;

class Object
{
public:
	Player *getControllingPlayer() const;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
	const Overridable *getFinal() const { return m_nextOverride ? m_nextOverride->getFinalOverride() : this; }

private:
	void *m_vtbl;
	Overridable *m_nextOverride;		// +0x04
};

class ThingTemplate : public Overridable
{
public:
	char m_pad008[0x482 - 8];
	UnsignedShort m_flags482;			// +0x482
};

template <class T> class OVERRIDE
{
public:
	const T *operator->() const { if( !m_overridable ) return 0; return (const T *)m_overridable->getFinal(); }
	operator const T *() const { return operator->(); }

private:
	const T *m_overridable;
};

class Drawable
{
public:
	const ThingTemplate *getTemplate() const { return m_template; }
	Object *getObject() const { return m_object; }

private:
	void *m_vtbl;
	OVERRIDE<ThingTemplate> m_template;	// +0x04
	char m_pad008[0xfc - 8];
	Object *m_object;					// +0xFC
};

struct DrawableInfo
{
	Int m_shroudStatusObjectID;
	Drawable *m_drawable;				// +0x04
	void *m_ghostObject;
	UnsignedInt m_flags;				// +0x0C

	// The three flag bits as stencil bits 4 to 6.
	static Int toStencil( Int flags ) { return ( flags >> 3 ) & 0x70; }
};

class W3DShadowManager
{
public:
	void setStencilShadowMask( Int mask ) { m_stencilShadowMask = mask; }

private:
	char m_pad000[8];
	Int m_stencilShadowMask;			// +0x08
};
extern W3DShadowManager *TheW3DShadowManager;

class GlobalData
{
public:
	char m_pad000[0x64];
	Bool m_useShadowVolumes;			// +0x64
	char m_pad065[0x70 - 0x65];
	Bool m_enableBehindBuildingMarkers;	// +0x70
	char m_pad071[0xa54 - 0x71];
	Real m_occludedLuminanceScale;		// +0xA54
};
extern GlobalData *TheWritableGlobalData;

class GameLogic
{
public:
	Bool getShowBehindBuildingMarkers() const { return m_showBehindBuildingMarkers; }

private:
	char m_pad000[0x91];
	Bool m_showBehindBuildingMarkers;	// +0x91
};
extern GameLogic *TheGameLogic;

void Rva00711600FilterDraw( UnsignedInt color, UnsignedInt stencilRef, Bool clear, UnsignedInt stencilMask );

#define MAX_PLAYER_COUNT 32
#define MAX_VISIBLE_OCCLUDED_PLAYER_OBJECTS 512

class RTS3DScene
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual const Vector3 &Get_Ambient_Light() = 0;

	void rva00713780( RenderInfoClass &rinfo, RenderObjClass *robj, Int localPlayerIndex, Bool extraPass );

protected:
	void flushOccludedObjectsIntoStencil( RenderInfoClass &rinfo );

	char m_pad004[0x878 - 4];
	RenderObjClass **m_nonOccludersOrOccludees;	// +0x878
	RenderObjClass **m_potentialOccludees;		// +0x87C
	RenderObjClass **m_potentialOccluders;		// +0x880
	Int m_numNonOccluderOrOccludee;				// +0x884
	Int m_numPotentialOccludees;				// +0x888
	Int m_numPotentialOccluders;				// +0x88C
};

#define NUMBER_PLAYER_COLOR_BITS 4

// Reverses the four low bits, so that color indices leave the low stencil bits free.
inline Int playerIndexToColorIndex( Int playerIndex )
{
	Int tmp = playerIndex;
	Int result = 0;
	Int flippedPosition;
	for( Int i = 0; i < NUMBER_PLAYER_COLOR_BITS; i++ )
	{
		flippedPosition = NUMBER_PLAYER_COLOR_BITS - 1 - i;
		if( flippedPosition > i )
			result |= ( tmp & ( 1 << i ) ) << ( flippedPosition - i );
		else
			result |= ( tmp & ( 1 << i ) ) >> ( i - flippedPosition );
	}
	return result;
}

inline Bool drawOccludedColors()
{
	return TheWritableGlobalData->m_enableBehindBuildingMarkers && TheGameLogic->getShowBehindBuildingMarkers();
}

void RTS3DScene::flushOccludedObjectsIntoStencil( RenderInfoClass &rinfo )
{
	RenderObjClass *robj;
	Drawable *draw;
	RenderObjClass *playerObjects[MAX_PLAYER_COUNT][MAX_VISIBLE_OCCLUDED_PLAYER_OBJECTS];
	RenderObjClass **lastPlayerObject[MAX_PLAYER_COUNT];
	Int visiblePlayerColors[MAX_PLAYER_COUNT];
	Int numObjects;
	Vector3 hsv, rgb;
	Int i;

	if( !TheW3DShadowManager )
		return;

	Int playerColorIndex[MAX_PLAYER_COUNT];
	Int usedPlayerColorIndex = 1;
	Int numVisiblePlayerColors = 0;
	for( i = 0; i < MAX_PLAYER_COUNT; i++ )
	{
		lastPlayerObject[i] = &playerObjects[i][0];
		playerColorIndex[i] = -1;
	}

	TheW3DShadowManager->setStencilShadowMask( 0 );

	Int localPlayerIndex = ThePlayerList ? ThePlayerList->getLocalPlayer()->getPlayerIndex() : 0;

	for( Int k = 0; k < m_numPotentialOccludees; k++ )
	{
		robj = m_potentialOccludees[k];
		draw = ( (DrawableInfo *)robj->Get_User_Data() )->m_drawable;
		Object *object = draw->getObject();
		Int index = object->getControllingPlayer()->getPlayerIndex();
		if( ( lastPlayerObject[index] - &playerObjects[index][0] ) >= MAX_VISIBLE_OCCLUDED_PLAYER_OBJECTS )
			continue;
		*lastPlayerObject[index] = robj;
		lastPlayerObject[index]++;
		( (DrawableInfo *)robj->Get_User_Data() )->m_flags |= draw->getTemplate()->m_flags482 & 0x380;
	}

	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_ZENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILMASK, 0xffffffff );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILWRITEMASK, 0xffffffff );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFUNC, D3DCMP_ALWAYS );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE );

	for( i = 0; i < MAX_PLAYER_COUNT; i++ )
	{
		if( ( numObjects = lastPlayerObject[i] - &playerObjects[i][0] ) != 0 )
		{
			if( playerColorIndex[i] == -1 )
			{
				playerColorIndex[i] = playerIndexToColorIndex( usedPlayerColorIndex++ );
				draw = ( (DrawableInfo *)playerObjects[i][0]->Get_User_Data() )->m_drawable;
				Object *object = draw->getObject();
				Int color = object->getControllingPlayer()->getPlayerColor();
				RGB_To_HSV( hsv, Vector3( ( ( color >> 16 ) & 0xff ) / 255.0f, ( ( color >> 8 ) & 0xff ) / 255.0f, ( color & 0xff ) / 255.0f ) );
				hsv.Z *= TheWritableGlobalData->m_occludedLuminanceScale;
				HSV_To_RGB( rgb, hsv );
				visiblePlayerColors[numVisiblePlayerColors++] = DX8Wrapper::Convert_Color( rgb, 0.5f );
			}

			Int thisPlayerColorIndex = playerColorIndex[i];
			DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, thisPlayerColorIndex );

			RenderObjClass **renderList = &playerObjects[i][0];
			for( Int j = 0; j < numObjects; j++ )
			{
				DrawableInfo *drawInfo = (DrawableInfo *)( *renderList )->Get_User_Data();
				if( drawInfo->m_flags & 0x380 )
				{
					TheDX8MeshRenderer->Flush();
					DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, DrawableInfo::toStencil( ( (DrawableInfo *)( *renderList )->Get_User_Data() )->m_flags ) | thisPlayerColorIndex );
					rva00713780( rinfo, *renderList, localPlayerIndex, FALSE );
					TheDX8MeshRenderer->Flush();
					DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, thisPlayerColorIndex );
				}
				else
					rva00713780( rinfo, *renderList, localPlayerIndex, FALSE );
				renderList++;
			}
			TheDX8MeshRenderer->Flush();
		}
	}

	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, 0 );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILMASK, 0xffffffff );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILWRITEMASK, 0x70 );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFUNC, D3DCMP_ALWAYS );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE );

	RenderObjClass **occluderList = m_potentialOccluders;
	for( i = 0; i < m_numPotentialOccluders; i++ )
	{
		RenderObjClass *robj = *occluderList;
		UnsignedInt bits = ( (UnsignedInt)( (DrawableInfo *)robj->Get_User_Data() )->m_drawable->getTemplate()->m_flags482 >> 3 ) & 0x70;
		if( bits )
		{
			TheDX8MeshRenderer->Flush();
			DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, bits );
			rva00713780( rinfo, robj, localPlayerIndex, FALSE );
			TheDX8MeshRenderer->Flush();
			DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, 0 );
		}
		else
			rva00713780( rinfo, *occluderList, localPlayerIndex, FALSE );
		occluderList++;
	}
	TheDX8MeshRenderer->Flush();

	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_ZENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, 0x80808080 );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILMASK, 0xffffffff );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILWRITEMASK, 0x808080f0 );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFUNC, D3DCMP_ALWAYS );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE );

	RenderObjClass **nonOccluderOrOccludeeList = m_nonOccludersOrOccludees;
	for( i = 0; i < m_numNonOccluderOrOccludee; i++ )
	{
		RenderObjClass *robj = *nonOccluderOrOccludeeList;
		UnsignedInt bits = ( (UnsignedInt)( (DrawableInfo *)robj->Get_User_Data() )->m_drawable->getTemplate()->m_flags482 >> 3 ) & 0x70;
		if( bits )
		{
			TheDX8MeshRenderer->Flush();
			DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, bits | 0x80808080 );
			rva00713780( rinfo, robj, localPlayerIndex, FALSE );
			TheDX8MeshRenderer->Flush();
			DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, 0x80808080 );
		}
		else
			rva00713780( rinfo, *nonOccluderOrOccludeeList, localPlayerIndex, FALSE );
		nonOccluderOrOccludeeList++;
	}
	TheDX8MeshRenderer->Flush();
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, TRUE );

	Int usedPlayerColorBits = 0;
	for( i = 0; i < numVisiblePlayerColors; i++ )
	{
		Int color = visiblePlayerColors[i];
		Int stencilRef = playerIndexToColorIndex( i + 1 ) | 0x80;
		if( drawOccludedColors() )
			Rva00711600FilterDraw( color, stencilRef, FALSE, 0x8f );
		usedPlayerColorBits |= stencilRef;
	}

	TheW3DShadowManager->setStencilShadowMask( usedPlayerColorBits );
	if( TheWritableGlobalData->m_useShadowVolumes )
	{
		if( usedPlayerColorBits == 0 )
			TheW3DShadowManager->setStencilShadowMask( 0x80808080 );
		if( drawOccludedColors() )
			Rva00711600FilterDraw( 0, 0x80808080, TRUE, 0xffffffff );
		else
			Rva00711600FilterDraw( 0, 0, TRUE, 0xffffffff );
		TheW3DShadowManager->setStencilShadowMask( 0x80808080 );
	}
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, FALSE );

	DX8Wrapper::Set_DX8_Render_State( D3DRS_AMBIENT, DX8Wrapper::Convert_Color( Get_Ambient_Light(), 0.0f ) );
}
