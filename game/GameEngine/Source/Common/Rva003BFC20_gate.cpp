// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// LivingWorldLogic::LoadPostProcess, retail 0x003BFC20, 92 bytes: slot 1 of the
// Snapshot table 0x010EDBC8, so it is entered with the Snapshot base at +8.

#include "ascii_string.h"
typedef bool Bool;
#include "../../../Libraries/Source/subsystem/SubsystemInterface.h"
#include "GameEngine/Source/Common/System/snapshot.h"

class Glo012F1024Type
{
public:
	void step();
};

// Retail's global at 0x012F1024 is EA's LivingWorldCampaignManager singleton,
// defined once in GameEngine/Source/GameLogic/LivingWorld/
// LivingWorldCampaignManager.cpp, so this reference carries that canonical type
// (class, not struct); the local view above is cast in at the one use.
class LivingWorldCampaignManager;

extern LivingWorldCampaignManager *TheLivingWorldCampaignManager;

// ILTs 0x00040016 and 0x0002DE89 reach the matched Glo012F1028Sub
// bodies at 0x003CAD90 and 0x003CAD20.
class Glo012F1028Sub
{
public:
	virtual void vslot0();
	virtual void vslot1();
	void refresh003CAD90();
	void bfmeNotify();
};

// ILT 0x0000A754 reaches the matched niladic member at 0x003BEC30.
class Rva003BEED0
{
public:
	void finish();
};

class LivingWorldLogic : public SubsystemInterface, public Snapshot
{
public:
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual const char *GetSnapshotName();
	virtual void LoadPostProcess();
	virtual void DoXfer(Xfer &xfer);

private:
	char m_pad0C[ 0x28 - 0x0C ];
	Glo012F1028Sub *m_at28;
	char m_pad2C[ 0x45 - 0x2C ];
	bool m_at45;
	char m_pad46[ 0x78 - 0x46 ];
	bool m_at78;
	char m_pad79[ 0x80 - 0x79 ];
	bool m_at80;
	char m_pad81[ 0xC8 - 0x81 ];
	bool m_atC8;
	char m_padC9[ 0xCC - 0xC9 ];
	int m_atCC;
};

// ?LoadPostProcess@LivingWorldLogic@@UAEXXZ
void LivingWorldLogic::LoadPostProcess()
{
	if( !m_at45 )
		return;
	m_at28->vslot1();
	m_at28->refresh003CAD90();
	m_at28->bfmeNotify();
	if( !m_at78 )
		return;
	LivingWorldLogic *self = this;
	if( self->m_at80 )
	{
		((Glo012F1024Type *)TheLivingWorldCampaignManager)->step();
		((Rva003BEED0 *)self)->finish();
	}
	self->m_at78 = false;
	self->m_atC8 = true;
	self->m_atCC = 0x78;
}
