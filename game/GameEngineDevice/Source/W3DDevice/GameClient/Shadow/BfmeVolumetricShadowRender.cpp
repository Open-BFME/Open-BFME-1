// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
#include "dx8wrapper.h"


typedef int Bool;

#define FALSE 0
#define TRUE 1

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/frustum.h
class FrustumClass
{
};



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/aabox.h
#include "../../../../../Libraries/Source/WWVegas/WWMath/aabox.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/BaseHeightMap.h
class BaseHeightMapRenderObjClass
{
public:
	bool getMaximumVisibleBox(const FrustumClass &frustum,
		AABoxClass *box, bool ignoreMaxHeight);
};

extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
extern const FrustumClass *shadowCameraFrustum;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GlobalData.h
class GlobalData
{
	unsigned char m_unreconstructed_000[0x64];

public:
	unsigned char m_useShadowVolumes;
};

extern GlobalData *TheWritableGlobalData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DVolumetricShadow.h
extern "C" void __identifier("?bfmeIntersectsVisibleBounds@W3DVolumetricShadow@@QBEHABUAABoxClass@@@Z")() throw(...);
extern "C" void __identifier("?bfmeIntersectsVisibleBounds@W3DVolumetricShadow@@QBE_NABUAABoxClass@@@Z")() throw(...);
class W3DVolumetricShadow
{
public:
	__forceinline bool intersectsVisibleBounds(const AABoxClass &box) const
	{
		union { void (*symbol)(); bool (W3DVolumetricShadow::*member)(const AABoxClass &) const; } call;
		call.symbol = &__identifier("?bfmeIntersectsVisibleBounds@W3DVolumetricShadow@@QBEHABUAABoxClass@@@Z");
		return (this->*call.member)(box);
	}
	void updateShadowState();
	__forceinline bool bfmeIntersectsVisibleBounds(const AABoxClass &box) const
	{
		union { void (*symbol)(); bool (W3DVolumetricShadow::*member)(const AABoxClass &) const; } call;
		call.symbol = &__identifier("?bfmeIntersectsVisibleBounds@W3DVolumetricShadow@@QBE_NABUAABoxClass@@@Z");
		return (this->*call.member)(box);
	}

	void *m_vtable;
	unsigned char m_isEnabled;
	unsigned char m_isInvisibleEnabled;
	unsigned char m_unreconstructed_006[0x66];
	W3DVolumetricShadow *m_next;
	W3DVolumetricShadow *m_bufferNext;
};



typedef long (__stdcall *BfmeSetRenderState)(IDirect3DDevice8 *, unsigned, unsigned);

class W3DRadarFormatCaps
{
	unsigned char m_unreconstructed_000[0x90];

public:
	unsigned m_caps;
};

extern "C" class DX8Caps *__identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A");
#define TheW3DRadarFormatCaps (*(W3DRadarFormatCaps **)&__identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A"))
extern Vector3 ShadowCameraPosition;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DVolumetricShadow.h
extern "C" void __identifier("?setVolumetricShadowStencil@@YGXH@Z")() throw(...);
class W3DVolumetricShadowManager
{
public:
	__forceinline void setShadowStencil(Bool frontFace)
	{
		union { void (*symbol)(); void (W3DVolumetricShadowManager::*member)(Bool); } call;
		call.symbol = &__identifier("?setVolumetricShadowStencil@@YGXH@Z");
		(this->*call.member)(frontFace);
	}
	void renderShadows(void);

private:
	unsigned char m_bfmeBufferFields[8];
	W3DVolumetricShadow *m_shadowList;
	void *m_dynamicShadowVolumesToRender;
};

struct BfmeVolumetricShadowBufferOwner
{
	void buildBuffer();
	void renderBuffer();
};

class BfmeVolumetricShadowBufferLocks
{
public:
	void setupRenderState();
	void drawAndRelease(int frontFace);
};

void W3DVolumetricShadowManager::renderShadows(void)
{
	AABoxClass bbox;

	TheTerrainRenderObject->getMaximumVisibleBox(*shadowCameraFrustum,
		&bbox, TRUE);
	bool setupDone = false;

	if (TheWritableGlobalData->m_useShadowVolumes)
	{
		W3DVolumetricShadow *shadow = m_shadowList;
		W3DVolumetricShadow *bufferedShadow = 0;
		bool stencilDone = false;

		if (shadow)
		{
		for (; shadow; shadow = shadow->m_next)
			{
				if (shadow->m_isEnabled && !shadow->m_isInvisibleEnabled)
				{
					if (shadow->intersectsVisibleBounds(bbox))
					{
						shadow->updateShadowState();
						if (shadow->bfmeIntersectsVisibleBounds(*(const AABoxClass *)&ShadowCameraPosition))
						{
							shadow->m_bufferNext = bufferedShadow;
							bufferedShadow = shadow;
						}
						else
						{
							if (!setupDone)
							{
								setupDone = TRUE;
								reinterpret_cast<BfmeVolumetricShadowBufferLocks *>(this)->setupRenderState();
							}
							if (!stencilDone)
							{
								stencilDone = TRUE;
								setShadowStencil(FALSE);
							}
							reinterpret_cast<BfmeVolumetricShadowBufferOwner *>(shadow)->buildBuffer();
						}
					}
				}
		}
		}

		if (m_dynamicShadowVolumesToRender)
			reinterpret_cast<BfmeVolumetricShadowBufferLocks *>(this)->drawAndRelease(FALSE);

		if (bufferedShadow)
			{
				if (!setupDone)
				{
					setupDone = TRUE;
					reinterpret_cast<BfmeVolumetricShadowBufferLocks *>(this)->setupRenderState();
				}
				setShadowStencil(TRUE);
				for (shadow = bufferedShadow; shadow; shadow = shadow->m_bufferNext)
					reinterpret_cast<BfmeVolumetricShadowBufferOwner *>(shadow)->renderBuffer();

				if (m_dynamicShadowVolumesToRender)
					reinterpret_cast<BfmeVolumetricShadowBufferLocks *>(this)->drawAndRelease(TRUE);
			}
	}

	if (TheW3DRadarFormatCaps->m_caps & 0x100)
	{
		IDirect3DDevice8 *device = DX8Wrapper::_Get_D3D_Device8();
		(*(BfmeSetRenderState **)device)[57](device, 0xB9, 0);
	}
}
