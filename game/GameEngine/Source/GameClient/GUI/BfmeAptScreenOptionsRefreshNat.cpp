// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// stlport
// BfmeAptScreenOptions::_bfme_refreshNat, retail 0x00560030, 466 bytes. The
// already matched constructor at 0x00563370 binds thunk 0x00032768 to the
// selector string "AptOptions::RefreshNat", and that thunk jumps to this body.
// The logic is the Generals firewall detection from WOLWelcomeMenu.cpp run to
// completion in one call: init detects, the update loop spins on
// behaviorDetectionUpdate, and the result goes into the screen's own
// OptionPreferences map at this+0x264 under the two keys writeFirewallBehavior
// uses. Retail calls getFirewallBehavior twice rather than reading the global
// back, and it never writes m_firewallPortAllocationDelta.

#include <map>

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
template <typename T> class StringBase
{
	friend class AsciiString;

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();
public:
	void set( const StringBase<T> &other );
private:

	void *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}

	void format( AsciiString format, ... );

	AsciiString &operator=( const AsciiString &other )
	{
		// 0x00887C90
		StringBase<char>::set( other );
		return *this;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()( const AsciiString &left, const AsciiString &right ) const;
};
}

// Named class, not the template: every emitted copy of the template's index
// differs from retail 0x0007DF70, so the call goes through the pinned name.
class PreferenceMap
{
public:
	AsciiString &operator[](const AsciiString &key);

private:
	void *m_header;
	unsigned int m_size;
	unsigned int m_allocator;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/FirewallHelper.h
class FirewallHelperClass
{
public:
	enum tFirewallBehaviorType
	{
		FIREWALL_TYPE_UNKNOWN = 0
	};

	virtual ~FirewallHelperClass();

	void flagNeedToRefresh( bool refresh );
	bool detectFirewall( void );
	bool behaviorDetectionUpdate( void );
	tFirewallBehaviorType getFirewallBehavior( void );
	short getSourcePortAllocationDelta( void );
	void writeFirewallBehavior( void );
};

FirewallHelperClass *createFirewallHelper( void );

struct Rva006C9270GlobalData
{
	unsigned char m_head[ 0xb14 ];
	int m_firewallBehavior;								///< retail this+0xb14
};

extern FirewallHelperClass *TheFirewallHelper;
class GlobalData;								///< retail pointee at 0x012ED5C8
extern GlobalData *TheWritableGlobalData;		///< retail [0x012ED5C8]

// Options.apt screen, retail object 0x310 bytes. Only the OptionPreferences
// member matters here; its map base sits four bytes past the preferences
// vtable pointer.
class BfmeAptScreenOptions
{
public:
	void _bfme_refreshNat( const char *name );

private:
	unsigned char m_unmodelled_00[ 0x264 ];				///< retail this+0x00
	PreferenceMap m_prefs;								///< retail this+0x264
};

// ?_bfme_refreshNat@BfmeAptScreenOptions@@QAEXPBD@Z
void BfmeAptScreenOptions::_bfme_refreshNat( const char *name )
{
	(void)name;

	if ( TheFirewallHelper == 0 )
	{
		TheFirewallHelper = createFirewallHelper();
	}
	TheFirewallHelper->flagNeedToRefresh( true );
	if ( TheFirewallHelper->detectFirewall() == true )
	{
		delete TheFirewallHelper;
		TheFirewallHelper = 0;
	}

	if ( TheFirewallHelper != 0 )
	{
		while ( !TheFirewallHelper->behaviorDetectionUpdate() )
		{
		}

		((Rva006C9270GlobalData *)TheWritableGlobalData)->m_firewallBehavior = TheFirewallHelper->getFirewallBehavior();

		AsciiString numstr;
		numstr.format( AsciiString( "%d" ), TheFirewallHelper->getFirewallBehavior() );
		m_prefs[ AsciiString( "FirewallBehavior" ) ] = numstr;

		numstr.format( AsciiString( "%d" ), TheFirewallHelper->getSourcePortAllocationDelta() );
		m_prefs[ AsciiString( "FirewallPortAllocationDelta" ) ] = numstr;

		TheFirewallHelper->writeFirewallBehavior();
		TheFirewallHelper->flagNeedToRefresh( false );
		delete TheFirewallHelper;
		TheFirewallHelper = 0;
	}

	if ( TheFirewallHelper != 0 )
	{
		delete TheFirewallHelper;
		TheFirewallHelper = 0;
	}
}

// 0x0003E6DA (ILT, body 0x0007DF70): the string map index 0x0007DF70, reached through its jump.
#pragma comment(linker, "/alternatename:??APreferenceMap@@QAEAAVAsciiString@@ABV1@@Z=??A?$map@VAsciiString@@V1@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@QAEAAVAsciiString@@ABV2@@Z")
