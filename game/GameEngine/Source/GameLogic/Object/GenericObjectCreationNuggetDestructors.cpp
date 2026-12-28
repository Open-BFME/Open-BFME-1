// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Complete destructor 0x001D8220 also emits protected scalar wrapper 0x001D81F0.
// Constructor 0x001D7D70, the parser, and named asset methods establish class
// identity; wrapper ILT 0x0004706E reaches this complete teardown.

#include "ascii_string.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeGoCV@BfmeThingCV@@QAEXHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva001D63B0@@QBEXPBVObject@@0I@Z" )() throw( ... );
extern "C" void __identifier( "?buildVector@Rva001D8850Owner@@QAEXPAURva001D8850Subject@@PAXH@Z" )() throw( ... );
extern "C" void __identifier( "?createAndMove@ObjectCreation001DA4B0@@QAEXPAVObject@@PBVCoord3D@@1H@Z" )() throw( ... );
extern "C" void __identifier( "?GetAssetList@GenericObjectCreationNugget@@QBEXAAVAssetList@@PAX@Z" )() throw( ... );

class GenericObjectCreationNuggetNames
{
private:
	void *m_begin;
	void *m_end;
	void *m_capacity;

public:
	~GenericObjectCreationNuggetNames();
};

class GenericObjectCreationNuggetAnimSets
{
private:
	void *m_begin;
	void *m_end;
	void *m_capacity;

public:
	~GenericObjectCreationNuggetAnimSets();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
private:
	unsigned char m_data[0xb4];

public:
	// Non-virtual local view: retail encodes the ILT at 0x00026F35,
	// which the ledger names ??1AudioEventRTS@@QAE@XZ for the body at
	// 0x000B31F0. The vptr the virtual spelling added is folded back
	// into the padding so the layout is unchanged.
	~AudioEventRTS();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ObjectCreationList.h
class ObjectCreationNugget
{
public:
	virtual ~ObjectCreationNugget() {}
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( objectCreationNuggetSlot01, ObjectCreationNugget, "?bfmeGoCV@BfmeThingCV@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( objectCreationNuggetSlot02, ObjectCreationNugget, "?method@Rva001D63B0@@QBEXPBVObject@@0I@Z" )
	virtual void objectCreationNuggetSlot03() = 0;
	virtual void objectCreationNuggetSlot04() = 0;
};

class GenericObjectCreationNugget : public ObjectCreationNugget
{
private:
	GenericObjectCreationNuggetNames m_names;
	AsciiString m_putInContainer;
	GenericObjectCreationNuggetAnimSets m_animSets;
	void *m_fxFinal;
	AsciiString m_particleSysName;
	unsigned char m_data[0x58];
	AsciiString m_fadeSoundName;
	unsigned char m_tail[0x10];
	AudioEventRTS m_bounceSound;

public:
	virtual ~GenericObjectCreationNugget();
public:
	BFME_TABLE_SLOT( objectCreationNuggetSlot02, ObjectCreationNugget, "?buildVector@Rva001D8850Owner@@QAEXPAURva001D8850Subject@@PAXH@Z" )
	BFME_TABLE_SLOT( objectCreationNuggetSlot03, ObjectCreationNugget, "?createAndMove@ObjectCreation001DA4B0@@QAEXPAVObject@@PBVCoord3D@@1H@Z" )
	BFME_TABLE_SLOT( objectCreationNuggetSlot04, ObjectCreationNugget, "?GetAssetList@GenericObjectCreationNugget@@QBEXAAVAssetList@@PAX@Z" )
};

// ??1GenericObjectCreationNugget@@UAE@XZ
GenericObjectCreationNugget::~GenericObjectCreationNugget()
{
}
