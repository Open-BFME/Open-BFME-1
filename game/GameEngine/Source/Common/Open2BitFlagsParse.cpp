// cl: /DNDEBUG /MD /EHsc
//
// Six more instances of the BitFlags token loop already landed at 0x001EB490
// (game/GameEngine/Source/Common/BitFlagsParseFromINI.cpp).  All seven bodies
// normalise identically once relocation slots are blanked, and the only slot
// that differs is the per-instantiation routine each one hands its token to --
// 0x00049A2B for the landed one, and the six below.  Everything else, the
// token loop, the description building and the early exit, is the same code.
//
// The bit COUNT is not recoverable from these bytes -- the flag array is never
// touched here -- so each instantiation is named after its address rather than
// given an invented width.

#include "../../Include/Common/ScalarTypes.h"


extern "C" unsigned int __cdecl strlen( const char *text );
#pragma intrinsic(strlen)

// Retail calls StringBase<char>::releaseBuffer (0x00887940) and ::concat (0x00887D60)
// directly; there are no AsciiString copies.
template <class T> class StringBase
{
	friend class AsciiString;

public:
	void concat(const T *text, Int length);

private:
	void releaseBuffer();
};

// This unit's string view emits inline copies that differ from the copies the
// link keeps; rename them so they do not compete.
#define isNotEmpty isNotEmpty_LocalView
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : private StringBase<char>
{
public:
	using StringBase<char>::releaseBuffer;
	using StringBase<char>::concat;
	void concatText_LocalView( const char *text )
	{
		concat( text, text ? strlen( text ) : 0 );
	}

	Bool isNotEmpty() const
	{
		return m_data != 0 && m_data->length != 0;
	}

private:
	struct Data
	{
		Int referenceCount;
		unsigned short length;
		unsigned short capacity;
	};

	Data *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextTokenOrNull( const char *seps = 0 );	// retail 0x008509C0
};

// ---------------------------------------------------------------------------
// 0x001292C0 -- token loop over the routine at ILT 0x0003D3B1.

class Rva00128510BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags1292C0
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags1292C0@@QAEXPAVINI@@PAVAsciiString@@@Z 0x001292C0
void Open2Flags1292C0::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva00128510BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}

// ---------------------------------------------------------------------------
// 0x00142D20 -- token loop over the routine at ILT 0x0004A7AF.

class Rva00141320BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags142D20
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags142D20@@QAEXPAVINI@@PAVAsciiString@@@Z 0x00142D20
void Open2Flags142D20::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva00141320BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}

// ---------------------------------------------------------------------------
// 0x00204A80 -- token loop over the routine at ILT 0x0003D68B.

class Rva00204770BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags204A80
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags204A80@@QAEXPAVINI@@PAVAsciiString@@@Z 0x00204A80
void Open2Flags204A80::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva00204770BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}

// ---------------------------------------------------------------------------
// 0x0029CE10 -- token loop over the routine at ILT 0x00006F78.

class Rva0029C7B0BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags29CE10
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags29CE10@@QAEXPAVINI@@PAVAsciiString@@@Z 0x0029CE10
void Open2Flags29CE10::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva0029C7B0BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}

// ---------------------------------------------------------------------------
// 0x00369790 -- token loop over the routine at ILT 0x0002E893.

class Rva00368EA0BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags369790
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags369790@@QAEXPAVINI@@PAVAsciiString@@@Z 0x00369790
void Open2Flags369790::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva00368EA0BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}

// ---------------------------------------------------------------------------
// 0x0061CC40 -- token loop over the routine at ILT 0x000341FD.

class Rva0061C870BitFlagsParser
{
public:
	Bool parseToken( const char *token, Bool *foundNormal, Bool *foundAddOrSub );
};

class Open2Flags61CC40
{
public:
	void parse( INI *ini, AsciiString *description );

private:
	unsigned int m_bits[ 1 ];
};

// @?parse@Open2Flags61CC40@@QAEXPAVINI@@PAVAsciiString@@@Z 0x0061CC40
void Open2Flags61CC40::parse( INI *ini, AsciiString *description )
{
	if( description )
		description->releaseBuffer();

	Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for( const char *token = ini->getNextTokenOrNull(); token != 0; token = ini->getNextTokenOrNull() )
	{
		if( description )
		{
			if( description->isNotEmpty() )
				description->concat( " ", 1 );
			description->concatText_LocalView( token );
		}

		if( !( (Rva0061C870BitFlagsParser *)this )->parseToken( token, &foundNormal, &foundAddOrSub ) )
			break;
	}
}
