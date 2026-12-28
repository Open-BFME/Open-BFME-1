// cl: /O2 /Ob0

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?ReAcquireResources@SmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?ReAcquireResources@W3DSmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?ReleaseResources@SmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?ReleaseResources@W3DSmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?init@SmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?init@W3DSmudgeManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@SmudgeManager@@UAEXXZ")() throw(...);

class SmudgeManager
{
public:
	SmudgeManager();
	virtual void handle();

private:
	char m_pad[0x20];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, SmudgeManager, "?init@SmudgeManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, SmudgeManager, "?reset@SmudgeManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, SmudgeManager, "?ReleaseResources@SmudgeManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SmudgeManager, "?ReAcquireResources@SmudgeManager@@UAEXXZ" )
};

// Native W3DSmudge.cpp owns this base-interface singleton. Retail terrain init
// stores the constructed W3DSmudgeManager at VA 0x012F9D88 (RVA 0x00730716);
// resource callers dispatch through its base slots +0x0C and +0x10.
SmudgeManager *TheSmudgeManager = 0;

class W3DSmudgeManager : public SmudgeManager
{
	void *m_smudgeGroup;
	void *m_posBuffer;
	void *m_RGBABuffer;
	void *m_sizeBuffer;
	void *m_indexBuffer;
	int m_backBufferWidth;
	int m_backBufferHeight;
	unsigned int m_probeColor;

public:
	W3DSmudgeManager();
	BFME_TABLE_SLOT( tableSlot01, SmudgeManager, "?init@W3DSmudgeManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, SmudgeManager, "?ReleaseResources@W3DSmudgeManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SmudgeManager, "?ReAcquireResources@W3DSmudgeManager@@UAEXXZ" )
};

W3DSmudgeManager::W3DSmudgeManager()
{
	m_smudgeGroup = 0;
	m_posBuffer = 0;
	m_RGBABuffer = 0;
	m_sizeBuffer = 0;
	m_indexBuffer = 0;
	m_backBufferWidth = 0;
	m_backBufferHeight = 0;
	m_probeColor = 0x00FFEEDD;
}
