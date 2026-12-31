// Retail installs 0x010FA338 here, the vtable the ledger records as
// ??_7WinInstanceData@@6B@ and which WinInstanceData.cpp defines (its
// constructor at 0x00499B40 is the only other installer). The local name has
// to be that one, not a private placeholder.
extern "C" const char __identifier("??_7WinInstanceData@@6B@")[];

// Retail's global at 0x012F12CC is EA's DisplayStringManager; defined once in
// GameClient/DisplayStringManager.cpp.  The local view below only exists to spell
// the slots this TU calls, so every use casts.
class DisplayStringManager;

// The four small members are strings; each is released through 0x00887940.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Rva0048EC80Manager
{
public:
	virtual void bfmeSlot00EAZ();
	virtual void bfmeSlot01EAZ();
	virtual void bfmeSlot02EAZ();
	virtual void bfmeSlot03EAZ();
	virtual void bfmeSlot04EAZ();
	virtual void bfmeSlot05EAZ();
	virtual void bfmeSlot06EAZ();
	virtual void bfmeSlot07EAZ();
	virtual void bfmeSlot08EAZ();
	virtual void bfmeSlot09EAZ();
	virtual void bfmeReleaseEAZ(void *item);
};

extern DisplayStringManager *TheDisplayStringManager;

class BfmeHostEAZ
{
public:
	~BfmeHostEAZ();

	void *volatile m_bfmeVftEAZ;
	unsigned char m_bfmeHeadEAZ[0x184];
	AsciiString m_bfmeS0EAZ;
	AsciiString m_bfmeS1EAZ;
	AsciiString m_bfmeS2EAZ;
	AsciiString m_bfmeS3EAZ;
	int m_bfmePadEAZ;
	void *m_bfmeAEAZ;
	void *m_bfmeBEAZ;
	int m_bfmeCEAZ;
};

BfmeHostEAZ::~BfmeHostEAZ()
{
	m_bfmeVftEAZ = (void *)__identifier("??_7WinInstanceData@@6B@");

	void *a = *(void *volatile *)&m_bfmeAEAZ;

	if (a != 0)
		((Rva0048EC80Manager *)TheDisplayStringManager)->bfmeReleaseEAZ(a);

	if (m_bfmeBEAZ != 0)
		((Rva0048EC80Manager *)TheDisplayStringManager)->bfmeReleaseEAZ(m_bfmeBEAZ);

	m_bfmeCEAZ = 0;
}
