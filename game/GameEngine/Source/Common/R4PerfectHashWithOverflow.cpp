// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Open-BFME5: three near-twins of Rva008A9710 (twin 0x008A9710,
// game/Libraries/Source/EA/Apt/AptStringMethodLookup.cpp). Same two-level
// gperf shape: a byte lookup table indexed by hash key either yields a
// direct wordlist index or (when negative, below -OVERN) an offset into an
// overflow run appended after the first OVERN wordlist entries, linearly
// scanned. Only the length window, MAXHASH, OVERN and the hash callee vary
// per table; the wordlist/lookup array addresses are DIR32 operands and
// cost no pin (masked like any other data relocation).

#include <string.h>

struct R4Word
{
	const char *name;
	int value;
};

#define R4_GPERF_OVERFLOW( NAME, HASHFN, WORDLIST, LOOKUP, MINLEN, MAXLEN, MAXHASH, OVERN ) \
	int HASHFN( const unsigned char *text, int length );                      \
	extern const R4Word WORDLIST[];                                           \
	extern const signed char LOOKUP[];                                        \
	const R4Word *NAME( const char *str, unsigned int len )                   \
	{                                                                         \
		if ( len <= MAXLEN && len >= MINLEN )                                 \
		{                                                                     \
			register int key = HASHFN( (const unsigned char *)str, (int)len ); \
			if ( key <= MAXHASH && key >= 0 )                                 \
			{                                                                 \
				register int index = LOOKUP[ key ];                          \
				if ( index >= 0 )                                             \
				{                                                             \
					register const char *s = WORDLIST[ index ].name;          \
					if ( *str == *s && !strcmp( str + 1, s + 1 ) )            \
						return &WORDLIST[ index ];                            \
				}                                                             \
				else if ( index < -OVERN )                                    \
				{                                                             \
					register int offset = -1 - OVERN - index;                 \
					register const R4Word *wordptr = ( WORDLIST + OVERN ) + LOOKUP[ offset ]; \
					register const R4Word *wordendptr = wordptr - LOOKUP[ offset + 1 ]; \
					while ( wordptr < wordendptr )                            \
					{                                                         \
						register const char *s = wordptr->name;               \
						if ( *str == *s && !strcmp( str + 1, s + 1 ) )        \
							return wordptr;                                   \
						wordptr++;                                            \
					}                                                         \
				}                                                             \
			}                                                                 \
		}                                                                     \
		return 0;                                                             \
	}

// retail 0x00897FD0: length [3,8], MAXHASH 0x25, overflow at 37
R4_GPERF_OVERFLOW( Rva00897FD0, bfmeSkipVF, g00897FD0words, g00897FD0lookup, 3, 8, 0x25, 37 )

// retail 0x008A3DC0: length [3,6], MAXHASH 0x31, overflow at 18
R4_GPERF_OVERFLOW( Rva008A3DC0, bfmeSkipVC, g008A3DC0words, g008A3DC0lookup, 3, 6, 0x31, 18 )

// retail 0x008B60B0: length [3,0x12], MAXHASH 0x39, overflow at 37
R4_GPERF_OVERFLOW( Rva008B60B0, bfmeSkipVH, g008B60B0words, g008B60B0lookup, 3, 0x12, 0x39, 37 )

// Globals this unit owns, read from the retail image.
// retail 0x012D5148: gperf word list of {name, value}; ends at the lookup table
extern const R4Word g00897FD0words[37];
extern "C" void * __identifier("?g00897FD0words@@3QBUR4Word@@B")[74] =
{
	(void *)"Key",
	(void *)0x4,
	(void *)"Stage",
	(void *)0x25,
	(void *)"String",
	(void *)0x24,
	(void *)"_level1",
	(void *)0x7,
	(void *)"_level10",
	(void *)0x15,
	(void *)"_level19",
	(void *)0x1E,
	(void *)"_level18",
	(void *)0x1D,
	(void *)"_level17",
	(void *)0x1C,
	(void *)"_level16",
	(void *)0x1B,
	(void *)"_level15",
	(void *)0x1A,
	(void *)"_level14",
	(void *)0x19,
	(void *)"_level13",
	(void *)0x18,
	(void *)"_level12",
	(void *)0x17,
	(void *)"_level11",
	(void *)0x16,
	(void *)"Math",
	(void *)0x5,
	(void *)"Mouse",
	(void *)0x14,
	(void *)"extern",
	(void *)0x11,
	(void *)"_level0",
	(void *)0x6,
	(void *)"this",
	(void *)0x2,
	(void *)"_root",
	(void *)0x3,
	(void *)"_level7",
	(void *)0xD,
	(void *)"_parent",
	(void *)0x10,
	(void *)"_global",
	(void *)0x13,
	(void *)"_level8",
	(void *)0xE,
	(void *)"_level2",
	(void *)0x8,
	(void *)"_level20",
	(void *)0x1F,
	(void *)"_level24",
	(void *)0x23,
	(void *)"_level23",
	(void *)0x22,
	(void *)"_level22",
	(void *)0x21,
	(void *)"_level21",
	(void *)0x20,
	(void *)"_level9",
	(void *)0xF,
	(void *)"_target",
	(void *)0x1,
	(void *)"_level3",
	(void *)0x9,
	(void *)"_level6",
	(void *)0xC,
	(void *)"_level4",
	(void *)0xA,
	(void *)"super",
	(void *)0x12,
	(void *)"_level5",
	(void *)0xB
};
// retail 0x012D5270: signed byte per hash value 0..37 (MAX_HASH_VALUE 0x25)
extern const signed char g00897FD0lookup[38];
extern "C" unsigned char __identifier("?g00897FD0lookup@@3QBCB")[38] = { 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x01, 0x02, 0x03, 0xC8, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0xDF, 0xF6, 0x17, 0xFF, 0x18, 0xBE, 0xFF, 0x1E, 0x1F, 0x20, 0xF4, 0xFB, 0x21, 0xFF, 0x22, 0xFF, 0xFF, 0x23, 0xFF, 0x24 };

// retail 0x012D53C8, read from the retail image.
extern const R4Word g008A3DC0words[18];
extern "C" void * __identifier("?g008A3DC0words@@3QBUR4Word@@B")[36] =
{
	(void *)"pow", (void *)0xF,
	(void *)"floor", (void *)0xD,
	(void *)"cos", (void *)0x2,
	(void *)"ceil", (void *)0xB,
	(void *)"round", (void *)0x4,
	(void *)"exp", (void *)0xC,
	(void *)"random", (void *)0x10,
	(void *)"max", (void *)0x6,
	(void *)"sqrt", (void *)0x11,
	(void *)"abs", (void *)0x7,
	(void *)"acos", (void *)0x8,
	(void *)"sin", (void *)0x1,
	(void *)"atan2", (void *)0x3,
	(void *)"log", (void *)0xE,
	(void *)"min", (void *)0x5,
	(void *)"tan", (void *)0x12,
	(void *)"asin", (void *)0x9,
	(void *)"atan", (void *)0xA,
};

// retail 0x012D5730, read from the retail image.
extern const R4Word g008B60B0words[37];
extern "C" void * __identifier("?g008B60B0words@@3QBUR4Word@@B")[74] =
{
	(void *)"UTC", (void *)0x25,
	(void *)"setHours", (void *)0x16,
	(void *)"setMinutes", (void *)0x18,
	(void *)"setSeconds", (void *)0x1A,
	(void *)"setUTCHours", (void *)0x1E,
	(void *)"setYear", (void *)0x23,
	(void *)"setUTCMinutes", (void *)0x20,
	(void *)"setUTCSeconds", (void *)0x22,
	(void *)"setMilliseconds", (void *)0x17,
	(void *)"setFullYear", (void *)0x15,
	(void *)"setUTCMilliseconds", (void *)0x1F,
	(void *)"setUTCFullYear", (void *)0x1D,
	(void *)"getDay", (void *)0x2,
	(void *)"getHours", (void *)0x4,
	(void *)"getUTCDay", (void *)0xC,
	(void *)"getMinutes", (void *)0x6,
	(void *)"getSeconds", (void *)0x8,
	(void *)"getUTCHours", (void *)0xE,
	(void *)"getYear", (void *)0x13,
	(void *)"getUTCMinutes", (void *)0x10,
	(void *)"getUTCSeconds", (void *)0x12,
	(void *)"getMilliseconds", (void *)0x5,
	(void *)"getFullYear", (void *)0x3,
	(void *)"getUTCMilliseconds", (void *)0xF,
	(void *)"getUTCFullYear", (void *)0xD,
	(void *)"setDate", (void *)0x14,
	(void *)"setTime", (void *)0x1B,
	(void *)"setMonth", (void *)0x19,
	(void *)"setUTCDate", (void *)0x1C,
	(void *)"setUTCMonth", (void *)0x21,
	(void *)"toString", (void *)0x24,
	(void *)"getDate", (void *)0x1,
	(void *)"getTime", (void *)0x9,
	(void *)"getMonth", (void *)0x7,
	(void *)"getUTCDate", (void *)0xB,
	(void *)"getUTCMonth", (void *)0x11,
	(void *)"getTimezoneOffset", (void *)0xA,
};

// retail 0x012D5458
extern const signed char g008A3DC0lookup[50];
extern "C" unsigned char __identifier("?g008A3DC0lookup@@3QBCB")[50] = { 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x01, 0xFF, 0xFF, 0x02, 0x03, 0x04, 0xFF, 0xFF, 0x05, 0xFF, 0xFF, 0x06, 0xFF, 0x07, 0x08, 0xFF, 0xFF, 0xFF, 0x09, 0x0A, 0xFF, 0xFF, 0xFF, 0x0B, 0xFF, 0x0C, 0xFF, 0xFF, 0x0D, 0xFF, 0xFF, 0xFF, 0xFF, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF, 0xFF, 0xFE, 0xFE, 0xBE };

// retail 0x012D5858
extern const signed char g008B60B0lookup[58];
extern "C" unsigned char __identifier("?g008B60B0lookup@@3QBCB")[58] = { 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xDD, 0xFE, 0x01, 0xFF, 0xD4, 0x04, 0x05, 0xAC, 0xFF, 0x08, 0x09, 0xFF, 0x0A, 0x0B, 0xFF, 0x0C, 0xFF, 0x0D, 0x0E, 0xAE, 0x11, 0x12, 0xB7, 0xFF, 0x15, 0x16, 0xFF, 0x17, 0x18, 0xEE, 0xFE, 0xB0, 0x1B, 0xFF, 0x1C, 0x1D, 0xF4, 0xFE, 0xEA, 0xFE, 0xE1, 0xFE, 0x1E, 0xFF, 0xFA, 0xFE, 0xA8, 0x21, 0xFF, 0x22, 0x23, 0x24 };
