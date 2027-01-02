// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/shims/moduledata /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
//
// The LivingWorldPlayerArmy block -- BFME-only, like everything Living World.
//
// The global is named the same way INILivingWorld.cpp names its own:
// GameEngine::init passes the literal "TheLivingWorldCampaignManager"
// immediately before pushing 0x012F1024, and the ledger already carries the
// initSubsystem<LivingWorldCampaignManager> instantiation, so the class has a
// real name.
//
// The relocation-named constructor and its Snapshot vtable recover the record
// identity. The field table fixes the named offsets; the destructor and vector
// erase target account for every non-trivial member in the 0x58-byte record.
#include "PreRTS.h"
#include "Common/INI.h"
#include "../../../Include/Common/bfme_table_slot.h"

// A slot the reference class declares with an Xfer argument.
#define BFME_TABLE_SLOT_XFER( METHOD, BASE, SYMBOL )                          \
	virtual void METHOD( Xfer *xfer )                                         \
	{                                                                         \
		struct __single_inheritance Body {};                                  \
		union { void (*symbol)(); void (Body::*member)( Xfer * ); } call;     \
		call.symbol = &__identifier( SYMBOL );                                \
		(reinterpret_cast<Body *>(BASE::tableSelf())->*call.member)( xfer );  \
	}
#include <vector>

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

inline Snapshot::~Snapshot()
{
}

class LivingWorldPlayerArmy;

class LivingWorldArmy
{
public:
	LivingWorldArmy( const LivingWorldArmy &other );
	virtual ~LivingWorldArmy();
	void replenish( LivingWorldPlayerArmy *playerArmy );
	AsciiString getName() const { return *reinterpret_cast<const AsciiString *>( reinterpret_cast<const char *>( this ) + 4 ); }
	Int getCount() const { return *reinterpret_cast<const Int *>( reinterpret_cast<const char *>( this ) + 0x34 ); }

private:
	char m_unmodelled04[ 0x2C ];
	std::vector<LivingWorldArmy> m_armies;
	char m_unmodelled3C[ 0x78 ];
};

// Retail's table at 0x010E8F38: deleting destructor, an empty body, a constant
// getter, and xfer in the fourth slot. The reference Snapshot starts with crc,
// so the first three slots are filled here under the names it declares.
extern "C" void __identifier( "??_GLivingWorldPlayerArmy@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00360A10Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00362bd0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@LivingWorldPlayerArmy@@UAEXPAVXfer@@@Z" )() throw( ... );
class LivingWorldPlayerArmy;
namespace _STL
{
	// The range destroy comes from LivingWorldPlayerArmyVectorRangeErase.cpp's copy.
	template <> void _Destroy<LivingWorldPlayerArmy *>(LivingWorldPlayerArmy *, LivingWorldPlayerArmy *);
}

class LivingWorldPlayerArmy : public Snapshot
{
public:
	LivingWorldPlayerArmy();
	LivingWorldPlayerArmy( const LivingWorldPlayerArmy &other );
	~LivingWorldPlayerArmy();
	void clearArmies();
	Int currentCommandPoints() const;
	// Takes the index by int * -- PAH in its own mangled name -- not Int *.
	LivingWorldArmy *findArmy( const AsciiString &name, int *outIndex );
	AsciiString getName() { return m_name; }

	static const FieldParse m_fieldParseTable[];

	Int m_index;
	Bool m_isActive;
	AsciiString m_name;
	AsciiString m_faction;
	AsciiString m_icon;
	UnsignedInt m_color;
	UnsignedInt m_nightColor;
	Int m_startingCommandPoints;
	Int m_unmodelled24;
	Int m_unmodelled28;
	Int m_unmodelled2C;
	std::vector<LivingWorldArmy> m_armies;
	Int m_unmodelled3C;
	Int m_unmodelled40;
	Int m_survivalThreshold;
	AsciiString m_displayNameTag;
	Bool m_unmodelled4C;
	Int m_minCommandPoints;
	AsciiString m_replenishArmyName;

	BFME_TABLE_BASE
protected:
	BFME_TABLE_SLOT_XFER( crc, LivingWorldPlayerArmy, "??_GLivingWorldPlayerArmy@@QAEPAXI@Z" )
	BFME_TABLE_SLOT_XFER( xfer, LivingWorldPlayerArmy, "?Rva00360A10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( loadPostProcess, LivingWorldPlayerArmy, "?m@Gen_00362bd0@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, LivingWorldPlayerArmy, "?xfer@LivingWorldPlayerArmy@@UAEXPAVXfer@@@Z" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate
{
public:
	Int getCommandPointCost() const { return m_commandPointCost; }

private:
	char m_unmodelled[ 0x4B4 ];
	Int m_commandPointCost;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingFactory.h
class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate( const AsciiString &name );
};

class ThingFactory;
extern ThingFactory *TheThingFactory;
#define TheThingFactory ((BfmeThingFactory *)TheThingFactory)

void LivingWorldArmy::replenish( LivingWorldPlayerArmy *playerArmy )
{
	for( UnsignedInt i = 0; i < m_armies.size(); ++i )
		playerArmy->m_armies.push_back( m_armies[ i ] );
}

Int LivingWorldPlayerArmy::currentCommandPoints() const
{
	Int commandPoints = 0;
	for( UnsignedInt i = 0; i < m_armies.size(); ++i )
	{
		const LivingWorldArmy &army = m_armies[ i ];
		const ThingTemplate *thingTemplate = TheThingFactory->findTemplate( army.getName() );
		if( thingTemplate )
			commandPoints += thingTemplate->getCommandPointCost() * army.getCount();
	}

	return commandPoints;
}

LivingWorldPlayerArmy::LivingWorldPlayerArmy() :
	m_index( 0 ),
	m_isActive( false ),
	m_name( AsciiString::TheEmptyString ),
	m_faction( AsciiString::TheEmptyString ),
	m_icon( AsciiString::TheEmptyString ),
	m_startingCommandPoints( 1 ),
	m_unmodelled24( 0 ),
	m_unmodelled28( 0 ),
	m_unmodelled2C( 0 ),
	m_survivalThreshold( 0 ),
	m_unmodelled4C( false ),
	m_minCommandPoints( 0 )
{
	m_armies.clear();
	m_color = 0xFF000000;
	m_nightColor = 0xFF000000;
	m_unmodelled3C = 0;
	m_unmodelled40 = 0;
}

LivingWorldPlayerArmy::LivingWorldPlayerArmy( const LivingWorldPlayerArmy &other ) :
	m_index( other.m_index ),
	m_isActive( other.m_isActive ),
	m_name( other.m_name ),
	m_faction( other.m_faction ),
	m_icon( other.m_icon ),
	m_color( other.m_color ),
	m_nightColor( other.m_nightColor ),
	m_startingCommandPoints( other.m_startingCommandPoints ),
	m_unmodelled24( other.m_unmodelled24 ),
	m_unmodelled28( other.m_unmodelled28 ),
	m_unmodelled2C( other.m_unmodelled2C ),
	m_armies( other.m_armies ),
	m_unmodelled3C( other.m_unmodelled3C ),
	m_unmodelled40( other.m_unmodelled40 ),
	m_survivalThreshold( other.m_survivalThreshold ),
	m_displayNameTag( other.m_displayNameTag ),
	m_unmodelled4C( other.m_unmodelled4C ),
	m_minCommandPoints( other.m_minCommandPoints ),
	m_replenishArmyName( other.m_replenishArmyName )
{
}

LivingWorldPlayerArmy::~LivingWorldPlayerArmy()
{
}

void LivingWorldPlayerArmy::clearArmies()
{
	m_armies.clear();
	m_isActive = false;
}

class BfmeLivingWorldPlayerArmyCollection
{
public:
	void clearModeFourArmies();

private:
	char m_unmodelled[ 0x18 ];
	std::vector<LivingWorldPlayerArmy> m_playerArmies;
};

void BfmeLivingWorldPlayerArmyCollection::clearModeFourArmies()
{
	for( UnsignedInt i = 0; i < m_playerArmies.size(); ++i )
	{
		if( m_playerArmies[ i ].m_startingCommandPoints == 4 )
			m_playerArmies[ i ].clearArmies();
	}
}

class BfmeLivingWorldCampaignManager
{
public:
	void addPlayerArmy( LivingWorldPlayerArmy *army );
	LivingWorldArmy *findArmy( const AsciiString &name );

private:
	char m_unmodelled[ 0x20 ];
	std::vector<LivingWorldPlayerArmy> m_playerArmies;
};

// Retail 0x012F1024: use the existing data owner; retain the local pointee view.
extern class LivingWorldCampaignManager *TheLivingWorldCampaignManager;	// 0x012F1024

void BfmeLivingWorldCampaignManager::addPlayerArmy( LivingWorldPlayerArmy *army )
{
	m_playerArmies.push_back( *army );
	m_playerArmies.back().m_index = m_playerArmies.size() - 1;
}

// The player army's own findArmy, placed beside the campaign manager's so the
// two are not mistaken for one: this one searches a single army list and can
// report the index, the one below searches the manager's player armies.
LivingWorldArmy *LivingWorldPlayerArmy::findArmy(const AsciiString &name, int *outIndex)
{
	for (unsigned i = 0; i < m_armies.size(); ++i)
	{
		AsciiString current = m_armies[i].getName();
		if (current.compare(name) == 0)
		{
			if (outIndex)
				*outIndex = (int)i;
			return &m_armies[i];
		}
	}
	return 0;
}

LivingWorldArmy *BfmeLivingWorldCampaignManager::findArmy( const AsciiString &name )
{
	for( UnsignedInt i = 0; i < m_playerArmies.size(); ++i )
	{
		if( m_playerArmies[ i ].getName().compare( name ) == 0 )
			return reinterpret_cast<LivingWorldArmy *>( &m_playerArmies[ i ] );
	}

	return NULL;
}

// ?parseLivingWorldPlayerArmy@@YAXPAVINI@@@Z
void parseLivingWorldPlayerArmy( INI *ini )
{
	if( !reinterpret_cast<BfmeLivingWorldCampaignManager *>(TheLivingWorldCampaignManager) )
		return;

	LivingWorldPlayerArmy army;

	ini->initFromINI( &army, LivingWorldPlayerArmy::m_fieldParseTable );

	reinterpret_cast<BfmeLivingWorldCampaignManager *>(TheLivingWorldCampaignManager)->addPlayerArmy( &army );
}

// The table this TU's matched body hands to INI::initFromINI, at retail
// .rdata VA 0x010E90A8: 8 FieldParse entries
// (keyword pointer, decorated parser, userData, field offset) closed by the
// all-zero 16-byte terminator, 144 B in all.  The ArmyEntry
// keyword goes through the ILT stub 0x0002446F; the rest are INI parsers.

extern "C" void __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0002446f@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );

const FieldParse LivingWorldPlayerArmy::m_fieldParseTable[] =
{
	{ "Name", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0xC },
	{ "DisplayNameTag", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x48 },
	{ "Color", __identifier( "?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x18 },
	{ "NightColor", __identifier( "?parseRGBColor@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x1C },
	{ "ArmyEntry", __identifier( "?j_0002446f@@YAXXZ" ), 0, 0x0 },
	{ "SurvivalThreshhold", __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x44 },
	{ "MinCommandPoints", __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x50 },
	{ "ReplenishArmyName", __identifier( "?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x54 },
	{ 0, 0, 0, 0 }
};
