// cl: /DNDEBUG /MD /EHs-c-
//
// Near-twin of R4OptionPreferencesBoolGetters.cpp's get2DShadows (0x000912B0):
// same OptionPreferences boolean-getter skeleton, case-insensitive compare
// branch (102 bytes). Key literal "ShowProps" (read at retail 0x00C76A78,
// same rdata block as "GrassDrawSkip"), byte offset 0x18 into TheGlobalData.

typedef unsigned char Bool;   ///< a byte, not bool: retail never zero-extends the result

extern "C" __declspec( dllimport ) int __cdecl _strcmpi( const char *a, const char *b );

struct CustomAsciiStringShim
{
	void *m_data;
	void init( const char *s );                     ///< body at 0x00888BC0
	void destroy( void );                           ///< body at 0x00887940
};

struct CustomStringDataShim
{
	unsigned char m_header[ 8 ];                    ///< characters follow at +8
};

struct CustomMapNodeShim
{
	unsigned char m_unreconstructed_00[ 0x14 ];
	CustomStringDataShim *m_value;                  ///< retail node+0x14
};

struct CustomPreferenceMapShim
{
	CustomMapNodeShim *m_header;                    ///< doubles as the end sentinel
	CustomMapNodeShim *find( CustomAsciiStringShim *key );   ///< ILT thunk at 0x0000AEAC
};

// The global at retail [0x012ED5C8] is Common/GlobalData.cpp's
// GlobalData *TheWritableGlobalData; only the byte this getter reads is known,
// so the reference takes its canonical type and the shim view is cast in.
struct R4GlobalDataShim { unsigned char m_bytes[ 0x1000 ]; };
class GlobalData;
extern GlobalData *TheWritableGlobalData;          ///< retail [0x012ED5C8]

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class OptionPreferences
{
public:
	Bool getShowProps( void );
};

Bool OptionPreferences::getShowProps( void )
{
	CustomAsciiStringShim key;
	key.init( "ShowProps" );
	CustomPreferenceMapShim *map =
		(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );
	CustomMapNodeShim *node = map->find( &key );
	key.destroy();
	if ( node == map->m_header )
		return ( (R4GlobalDataShim *)TheWritableGlobalData )->m_bytes[ 0x18 ];
	CustomStringDataShim *data = node->m_value;
	const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : "";
	return _strcmpi( text, "yes" ) == 0;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?destroy@CustomAsciiStringShim@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?find@CustomPreferenceMapShim@@QAEPAUCustomMapNodeShim@@PAUCustomAsciiStringShim@@@Z=??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva00080600Value@@URva00080600KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva00080600Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva00080600Value@@@1@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?init@CustomAsciiStringShim@@QAEXPBD@Z=??0?$StringBase@D@@AAE@PBD@Z")
