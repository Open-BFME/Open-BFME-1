// cl: /DNDEBUG /MD /EHs-c-
// Thirteen OptionPreferences boolean getters, all one skeleton:
//
//     Bool OptionPreferences::getX(void)
//     {
//         it = find("<KEY>");
//         if (it == end())  return localGlobalData()-><byte at OFFSET>;
//         return <compare>(it->second.str(), "yes") == 0;
//     }
//
// This is the shape already landed for getLanguageFilter at 0x00091B40; these
// thirteen are its siblings, and the KEY STRING NAMES EACH ONE.  The key is
// pushed as a literal into a four-byte local built by an explicit init call and
// torn down by an explicit destroy call, because retail reserves exactly four
// bytes with `push ecx` and a real AsciiString destructor would want an unwind
// frame these functions do not have.  The map pointer is formed AFTER the key is
// built -- retail keeps plain `this` in esi across the constructor and only then
// does `add esi,4` -- and `it == end()` is the compare against the dword at the
// map's offset 0, its header node.  Every exit is a single byte: the miss path
// reads one byte out of the global at 0x012ED5C8 and the hit path ends in a
// set-on-equal, so the return type is Bool and nothing here touches the FPU.
//
// THE FAMILY SPLITS ON WHICH COMPARE THE SOURCE CALLED, and the split is not
// cosmetic.  Six rows compare with `strcmp`, which MSVC expands INLINE to a
// four-byte `repe cmpsb` (terminator included) ending `sete al` -- 101 bytes.
// Seven compare case-insensitively, which is not an intrinsic, so they end in
// `ff 15` through the import slot at 0x0135933C -- already identified in the
// ledger as `_strcmpi` -- followed by `neg/sbb/inc`, the compiler's way of
// spelling `== 0` on a value it did not produce: 102 bytes.  The extra byte is
// the indirect call form, which is why the declaration below carries
// `__declspec(dllimport)`: without it the call assembles as a direct REL32 and
// the body is one byte short.
//
// TWO AXES BESIDES THE COMPARE: the key literal and the byte offset into the
// global, and every row has its own pair.  The offsets fall in two clusters --
// 0x1B to 0x8C for the case-insensitive rows and 0xA75 to 0xC09 for the strcmp
// rows -- which is consistent with two different regions of the global being
// read by two different groups of settings, and is noted rather than relied on.
//
// The map, node and string shims reuse the names an earlier CustomMatchPreferences
// conversion pinned rather than restating the _Rb_tree and StringBase template
// names.  The global is a DIR32 operand and costs no pin, so only the byte it
// reads is modelled and its structure is not asserted.

typedef unsigned char Bool;   ///< a byte, not bool: retail never zero-extends the result

extern "C" int __cdecl strcmp( const char *a, const char *b );
extern "C" __declspec( dllimport ) int __cdecl _strcmpi( const char *a, const char *b );
extern "C" __declspec( dllimport ) int __cdecl atoi( const char *text );
extern "C" __declspec( dllimport ) double __cdecl atof( const char *text );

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

// Only the single byte each getter reads is reconstructed; no field layout is
// asserted, because nothing outside these bodies attests one.
struct R4GlobalDataShim { unsigned char m_bytes[ 0x1000 ]; };
// Retail's writable GlobalData global lives at 0x012ED5C8 and is declared with
// EA's own GlobalData type; the shim above is cast back at each use.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
static inline R4GlobalDataShim *localGlobalData() { return (R4GlobalDataShim *)TheWritableGlobalData; }

struct R4AudioSettingsShim
{
	unsigned char m_bytes[ 0x8c ];
	float m_ambientVolume;
	float m_movieVolume;
};

class AudioManager
{
public:
	R4AudioSettingsShim *getAudioSettings( void )
	{
		typedef R4AudioSettingsShim *(__fastcall *Getter)( AudioManager * );
		return ( (Getter)m_vtable[ 72 ] )( this );
	}

private:
	void **m_vtable;
};

extern AudioManager *TheAudio;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UserPreferences.h
class OptionPreferences
{
public:
	Bool getAnisotropicTextureFiltering( void );
	Bool getTerrainLighting( void );
	Bool getSmoothWaterBorder( void );
	Bool getUseHighQualityVideo( void );
	Bool get3DShadows( void );
	Bool get2DShadows( void );
	Bool getGrassDrawSkip( void );
	Bool getTurnOffMessengerInGame( void );
	Bool getDoubleClickGuard( void );
	Bool getAllHealthBars( void );
	Bool getUnitDecals( void );
	Bool getRefreshNet( void );
	Bool getDisplayForeignLanguage( void );
	Bool getSendDelay( void );
	Bool getUseEAX3( void );
	Bool getAlternateMouseSetup( void );
	float getBrightness( void );
	float getMovieVolume( void );
	float getAmbientVolume( void );
};

#define R4_PREF_BODY( GETTER, KEY, OFFSET, COMPARE )                          \
	Bool OptionPreferences::GETTER( void )                                    \
	{                                                                         \
		CustomAsciiStringShim key;                                            \
		key.init( KEY );                                                      \
		CustomPreferenceMapShim *map =                                        \
			(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );          \
		CustomMapNodeShim *node = map->find( &key );                          \
		key.destroy();                                                        \
		if ( node == map->m_header )                                          \
			return localGlobalData()->m_bytes[ OFFSET ];                          \
		CustomStringDataShim *data = node->m_value;                           \
		const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : ""; \
		return COMPARE( text, "yes" ) == 0;                                   \
	}

// 102 bytes -- case-insensitive compare through the import slot.
R4_PREF_BODY( getAnisotropicTextureFiltering, "AnisotropicTextureFiltering", 0x47, _strcmpi )
R4_PREF_BODY( getTerrainLighting,             "TerrainLighting",             0x44, _strcmpi )
R4_PREF_BODY( getSmoothWaterBorder,           "SmoothWaterBorder",           0x8C, _strcmpi )
R4_PREF_BODY( getUseHighQualityVideo,         "UseHighQualityVideo",         0x1F, _strcmpi )
R4_PREF_BODY( get3DShadows,                   "3DShadows",                   0x64, _strcmpi )
R4_PREF_BODY( get2DShadows,                   "2DShadows",                   0x65, _strcmpi )
R4_PREF_BODY( getGrassDrawSkip,               "GrassDrawSkip",               0x1B, _strcmpi )

// 101 bytes -- strcmp, expanded inline to a four-byte repe cmpsb.
R4_PREF_BODY( getTurnOffMessengerInGame,      "TurnOffMessengerInGame",      0xC05, strcmp )
R4_PREF_BODY( getDoubleClickGuard,            "DoubleClickGuard",            0xC06, strcmp )
R4_PREF_BODY( getAllHealthBars,               "AllHealthBars",               0xA8E, strcmp )
R4_PREF_BODY( getUnitDecals,                  "UnitDecals",                  0xA75, strcmp )
R4_PREF_BODY( getRefreshNet,                  "RefreshNet",                  0xC08, strcmp )
R4_PREF_BODY( getDisplayForeignLanguage,      "DisplayForeignLanguage",      0xC09, strcmp )
R4_PREF_BODY( getSendDelay,                   "SendDelay",                   0xC07, strcmp )

Bool OptionPreferences::getUseEAX3( void )
{
	CustomAsciiStringShim key;
	key.init( "UseEAX3" );
	CustomPreferenceMapShim *map =
		(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );
	CustomMapNodeShim *node = map->find( &key );
	key.destroy();
	if ( node == map->m_header )
		return 0;
	CustomStringDataShim *data = node->m_value;
	const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : "";
	return strcmp( text, "yes" ) == 0;
}

Bool OptionPreferences::getAlternateMouseSetup( void )
{
	CustomAsciiStringShim key;
	key.init( "AlternateMouseSetup" );
	CustomPreferenceMapShim *map =
		(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );
	CustomMapNodeShim *node = map->find( &key );
	key.destroy();
	if ( node == map->m_header )
		return localGlobalData()->m_bytes[ 0x60 ];
	CustomStringDataShim *data = node->m_value;
	const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : "";
	return strcmp( text, "yes" ) != 0;
}

float OptionPreferences::getBrightness( void )
{
	CustomAsciiStringShim key;
	key.init( "Brightness" );
	CustomPreferenceMapShim *map =
		(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );
	CustomMapNodeShim *node = map->find( &key );
	key.destroy();
	if ( node == map->m_header )
		return 50.0f;
	CustomStringDataShim *data = node->m_value;
	const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : "";
	float brightness = (float)atoi( text );
	return brightness;
}

#define R4_VOLUME_BODY( GETTER, KEY, FIELD )                                 \
	float OptionPreferences::GETTER( void )                                   \
	{                                                                         \
		CustomAsciiStringShim key;                                             \
		key.init( KEY );                                                       \
		CustomPreferenceMapShim *map =                                        \
			(CustomPreferenceMapShim *)( (unsigned char *)this + 4 );           \
		CustomMapNodeShim *node = map->find( &key );                           \
		key.destroy();                                                         \
		if ( node == map->m_header )                                           \
			return TheAudio->getAudioSettings()->FIELD * 100.0f;                \
		CustomStringDataShim *data = node->m_value;                            \
		const char *text = data ? (const char *)( (unsigned char *)data + 8 ) : ""; \
		float volume = (float)atof( text );                                    \
		if ( volume < 0.0f )                                                   \
			volume = 0.0f;                                                      \
		return volume;                                                         \
	}

R4_VOLUME_BODY( getMovieVolume,   "MovieVolume",   m_movieVolume )
R4_VOLUME_BODY( getAmbientVolume, "AmbientVolume", m_ambientVolume )

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?destroy@CustomAsciiStringShim@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?find@CustomPreferenceMapShim@@QAEPAUCustomMapNodeShim@@PAUCustomAsciiStringShim@@@Z=??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva00080600Value@@URva00080600KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva00080600Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva00080600Value@@@1@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?init@CustomAsciiStringShim@@QAEXPBD@Z=??0?$StringBase@D@@AAE@PBD@Z")
