// cl: /DNDEBUG /MD /EHsc
// readable body of ??1HeightMapRenderObjClass@@UAE@XZ: game/GameEngineDevice/Source/W3DDevice/GameClient/HeightMap.cpp
// Open-BFME5: lift HeightMapRenderObjClass destructor to standalone C++.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?ReAcquireResources@BaseHeightMapRenderObjClass@@UAEXXZ")() throw(...);

class HeightMapRenderObjClass;

class HeightMapBaseAtZero
{
public:
	virtual ~HeightMapBaseAtZero();

private:
	unsigned int m_pad;
};

class HeightMapBaseAtEight
{
public:
	virtual ~HeightMapBaseAtEight();

private:
	unsigned char m_pad[0xbc];
};

class HeightMapBaseAtC8
{
public:
	virtual ~HeightMapBaseAtC8();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
};

class HeightMapBaseAtCC
{
public:
	virtual ~HeightMapBaseAtCC();
};

class BaseHeightMapRenderObjClass : public HeightMapBaseAtZero,
	public HeightMapBaseAtEight,
	public HeightMapBaseAtC8,
	public HeightMapBaseAtCC
{
public:
	virtual ~BaseHeightMapRenderObjClass();
};

extern HeightMapRenderObjClass *TheHeightMap;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/HeightMap.h
class HeightMapRenderObjClass : public BaseHeightMapRenderObjClass
{
public:
	virtual ~HeightMapRenderObjClass();
	virtual int freeMapResources();
	BFME_TABLE_SLOT( tableSlot01, HeightMapBaseAtC8, "?ReAcquireResources@BaseHeightMapRenderObjClass@@UAEXXZ" )
};

// ??1HeightMapRenderObjClass@@UAE@XZ
HeightMapRenderObjClass::~HeightMapRenderObjClass()
{
	freeMapResources();
	TheHeightMap = 0;
}
