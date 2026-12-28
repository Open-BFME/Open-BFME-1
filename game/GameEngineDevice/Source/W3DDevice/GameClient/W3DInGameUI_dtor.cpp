// cl: /DNDEBUG /MD /EHsc

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva0044B3C0@@YAXXZ")() throw(...);
extern "C" void __identifier("?init@InGameUI@@UAEXXZ")() throw(...);


class InGameUIPrimary
{
public:
	BFME_TABLE_BASE
	virtual ~InGameUIPrimary();
	BFME_TABLE_SLOT( primaryAnchor, InGameUIPrimary, "?init@InGameUI@@UAEXXZ" )

private:
	unsigned char m_unmodelled_04[4];
};

class InGameUISecondary
{
public:
	BFME_TABLE_BASE
	virtual ~InGameUISecondary();
	BFME_TABLE_SLOT( secondaryAnchor, InGameUISecondary, "?Rva0044B3C0@@YAXXZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/InGameUI.h
class InGameUI : public InGameUIPrimary, public InGameUISecondary
{
public:
	virtual ~InGameUI();
	virtual void update();					// ILT 0x0000750E
	virtual void reset();					// ILT 0x000015A5

private:
	unsigned char m_unmodelled_0C[ 0x13AC - 0x0C ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Tools/Launcher/Toolkit/Support/RefCounted.h
class RefCounted
{
public:
	virtual void Delete_This();
	Int m_refCount;

	void Release_Ref()
	{
		if( --m_refCount == 0 )
			Delete_This();
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DInGameUI.h
class W3DInGameUI : public InGameUI
{
public:
	virtual ~W3DInGameUI();
	virtual void update();
	virtual void reset();

private:
	RefCounted *m_first[ 25 ];
	RefCounted *m_second[ 25 ];
	RefCounted *m_buildingPlacementAnchor;
	RefCounted *m_buildingPlacementArrow;
};

static void releaseRef( RefCounted *&p )
{
	if( p != 0 )
	{
		p->Release_Ref();
		p = 0;
	}
}

W3DInGameUI::~W3DInGameUI()
{
	for( Int i = 0; i < 25; ++i )
	{
		releaseRef( m_first[ i ] );
		releaseRef( m_second[ i ] );
	}

	releaseRef( m_buildingPlacementAnchor );
	releaseRef( m_buildingPlacementArrow );
}

// ?update@W3DInGameUI@@UAEXXZ (retail 0x006FBFD0)
void W3DInGameUI::update()
{
	InGameUI::update();
}

// ?reset@W3DInGameUI@@UAEXXZ (retail 0x006FBFE0)
void W3DInGameUI::reset()
{
	InGameUI::reset();
}
