// cl: /DNDEBUG /MD /EHsc /O2
//
// Open-BFME5: retail 0x0018D600, 135 bytes. Dual-vtable destructor: offset 0
// is the BfmeBaseVUQ chain (own 0x0109BBF4 -> base 0x01073744 at the tail);
// offset 4 is a second, unrelated polymorphic base (0x0109BBDC) that this
// class does not override, so its vtable never changes and needs no tail
// restore. Body: query the AudioEventRTS-typed member at +0x20 through the
// matched AudioEventRTS::isCurrentlyPlaying (0x000B2370): if true, hand the int at +0x2C to the
// global AudioManager TheAudio (vtable slot 0x4C). Then release a pointer at
// +0x14 (vtable slot 0, arg true) if present. Finally the AudioEventRTS
// member at +0x20 is destroyed automatically (retail 0x00026F35) before the
// bases unwind.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?get@Rva0018D050@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?isInLanGame@GameLogic@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@TurretAI@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0018d6d0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0018d6e0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?notifyNewVictimChosen@TurretAI@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva0018C480Owner@@QAEXPAVRva0018C480Xfer@@@Z")() throw(...);

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Rva0018D600Base2
{
public:
	virtual void bfmeSlot0(void) { }
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
	virtual void table2Slot04() = 0;
};

class AudioEventRTS
{
public:
	~AudioEventRTS();                                          ///< pinned 0x00026F35
	bool isCurrentlyPlaying() const;                           ///< ILT 0x00035A5D -> 0x000B2370

private:
	unsigned int m_words[3];
};

class ClientSubsystem
{
public:
	virtual void slot00() = 0; virtual void slot04() = 0;
	virtual void slot08() = 0; virtual void slot0C() = 0;
	virtual void slot10() = 0; virtual void slot14() = 0;
	virtual void slot18() = 0; virtual void slot1C() = 0;
	virtual void slot20() = 0; virtual void slot24() = 0;
	virtual void slot28() = 0; virtual void slot2C() = 0;
	virtual void slot30() = 0; virtual void slot34() = 0;
	virtual void slot38() = 0; virtual void slot3C() = 0;
	virtual void slot40() = 0; virtual void slot44() = 0;
	virtual void slot48() = 0;
	virtual void bfmeHandOff0018D600(unsigned int value) = 0;   ///< vtable +0x4C
};

// Retail's global at 0x012ED668 is `AudioManager *TheAudio`, defined once in
// Common/Audio/GameAudio.cpp. Only the name has to be canonical for the link;
// this TU keeps its own TU-local view of the pointee and casts at the use.
class AudioManager;

extern AudioManager *TheAudio;                                   ///< retail 0x012ED668

class Rva0018D600NotifyTarget
{
public:
	virtual void notify(bool now) = 0;                         ///< vtable +0x00
};

class Rva0018D600 : public BfmeBaseVUQ, public Rva0018D600Base2
{
public:
	~Rva0018D600();

private:
	unsigned char m_pad08[0x14 - 0x8];                          ///< +0x08, untouched by this body
	Rva0018D600NotifyTarget *m_ptr14;                            ///< +0x14
	unsigned char m_pad18[0x20 - 0x18];                          ///< +0x18, untouched by this body
	AudioEventRTS m_audio;                                       ///< +0x20
	unsigned int m_at2C;                                         ///< +0x2C
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@TurretAI@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?m@Gen_0018d6e0@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?xfer@Rva0018C480Owner@@QAEXPAVRva0018C480Xfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot01, Rva0018D600Base2, "?notifyNewVictimChosen@TurretAI@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot02, Rva0018D600Base2, "?get@Rva0018D050@@QAEHH@Z" )
	BFME_TABLE_SLOT( table2Slot03, Rva0018D600Base2, "?isInLanGame@GameLogic@@QAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot04, Rva0018D600Base2, "?m@Gen_0018d6d0@@QAEHXZ" )
};

// @??1Rva0018D600@@UAE@XZ 0x0018D600
Rva0018D600::~Rva0018D600()
{
	if (m_audio.isCurrentlyPlaying())
	{
		unsigned int arg = m_at2C;
		((ClientSubsystem *)TheAudio)->bfmeHandOff0018D600(arg);
	}

	Rva0018D600NotifyTarget *ptr = m_ptr14;
	if (ptr != 0)
		ptr->notify(true);
	m_ptr14 = 0;
}
