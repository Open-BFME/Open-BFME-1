// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/campaignmanagerascii /Igame/GameEngine/Source /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// FILE: INILivingWorldAnimObject.cpp /////////////////////////////////////////
//
// The LivingWorldAnimObject block, retail 0x0060A3A0. BFME-only; the INI block
// table in .data names it, and the "LivingWorldAnimObject" literal sits in the
// same run as the field table this body pushes (0x01115B60).
//
// Same shape as ParseArmyIconBlock in INIArmyIcon.cpp - guard the token, look
// the record up on TheLivingWorldManager by name, hand it to initFromINI - with
// two differences: this one does not throw on a null INI, and it does not test
// the lookup's result before parsing into it.
//
// The manager keeps the stand-in class name INIArmyIcon.cpp gave it. That is
// not a claim about what BFME calls it; it is so the one global at 0x012F706C
// keeps one decorated name across both translation units. The record itself is
// named by its Snapshot vtable: its GetSnapshotName slot returns the adjacent
// "LivingWorldAnimObject" literal.
//
///////////////////////////////////////////////////////////////////////////////

#include <stddef.h>
#include <vector>

#include "Common/AsciiString.h"
#include "Common/System/xfer.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

struct FieldParse;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextToken( const char *seps = 0 );
	void initFromINI( void *what, const FieldParse *parseTable );

	static void parseAsciiString( INI *ini, void *instance, void *store, const void *userData );
	static void parseBool( INI *ini, void *instance, void *store, const void *userData );
	static void parseReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseCoord3D( INI *ini, void *instance, void *store, const void *userData );
};

typedef void (*INIFieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
#include "../../../Include/Common/FieldParse.h"

#include "../../../../Libraries/Source/WWVegas/WWMath/coord3d.h"

extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class __declspec(novtable) SnapshotView
{
public:
	SnapshotView() {}
	virtual ~SnapshotView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer( Xfer &xfer ) = 0;
};

class LivingWorldAnimObject : public SnapshotView
{
public:
	LivingWorldAnimObject( const AsciiString &name );
	virtual ~LivingWorldAnimObject();
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName() { return "LivingWorldAnimObject"; }
	virtual void DoXfer( Xfer &xfer );
	static const FieldParse m_fieldParseTable[];		// 0x01115B60

private:
	int m_zero04;
	int m_zero08;
	AsciiString m_model;
	bool m_hasAnim;
	bool m_xfer;
	unsigned char m_pad12[ 2 ];
	float m_orientAngle;
	AsciiString m_name;
	Coord3DBase m_position;
};

class BfmeLivingWorldManagerIcons
{
public:
	LivingWorldAnimObject *findAnimObject( const AsciiString &name );

private:
	char m_unmodelled[ 0x258 ];
	std::vector<LivingWorldAnimObject *> m_animObjects;
};

// The global at 0x012F706C is EA's `LivingWorldManager *TheLivingWorldManager`
// (data_rows.csv row ?TheLivingWorldManager@@3PAVLivingWorldManager@@A), defined
// once in LivingWorldManager.cpp. This TU keeps its own view class, whose
// findAnimObject body is a matched retail function, and reaches it through a
// cast, so only the global's spelling is shared.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;		// 0x012F706C

static inline BfmeLivingWorldManagerIcons *livingWorldManager()
{
	return (BfmeLivingWorldManagerIcons *)TheLivingWorldManager;
}

// Retail .rdata 0x01115B60 (128 bytes), the table parseLivingWorldAnimObject
// pushes: seven entries and a zero terminator, read from the image. "Xfer"
// appears twice in retail. "Frame" is a parseReal into the field at +0x08.
const FieldParse LivingWorldAnimObject::m_fieldParseTable[] =
{
	{ "Model",			INI::parseAsciiString,	0,	offsetof( LivingWorldAnimObject, m_model ) },
	{ "Pos",			INI::parseCoord3D,		0,	offsetof( LivingWorldAnimObject, m_position ) },
	{ "Frame",			INI::parseReal,			0,	offsetof( LivingWorldAnimObject, m_zero08 ) },
	{ "HasAnim",		INI::parseBool,			0,	offsetof( LivingWorldAnimObject, m_hasAnim ) },
	{ "Xfer",			INI::parseBool,			0,	offsetof( LivingWorldAnimObject, m_xfer ) },
	{ "Xfer",			INI::parseBool,			0,	offsetof( LivingWorldAnimObject, m_xfer ) },
	{ "OrientAngle",	INI::parseReal,			0,	offsetof( LivingWorldAnimObject, m_orientAngle ) },
	{ 0,				0,						0,	0 }
};

LivingWorldAnimObject::LivingWorldAnimObject( const AsciiString &name ) :
	m_hasAnim( false ),
	m_xfer( false ),
	m_orientAngle( 0 ),
	m_name( name )
{
	m_zero04 = 0;
	m_zero08 = 0;
}

LivingWorldAnimObject::~LivingWorldAnimObject()
{
}

void LivingWorldAnimObject::LoadPostProcess()
{
}

void LivingWorldAnimObject::DoXfer( Xfer &xfer )
{
	xfer == m_name;
	xfer == m_position;
}

LivingWorldAnimObject *BfmeLivingWorldManagerIcons::findAnimObject(
	const AsciiString &name )
{
	LivingWorldAnimObject *object = new LivingWorldAnimObject( name );
	m_animObjects.push_back( object );
	return object;
}

// ?parseLivingWorldAnimObject@@YAXPAVINI@@@Z
void parseLivingWorldAnimObject( INI *ini )
{
	const char *token = ini->getNextToken();
	if( !token )
		return;

	LivingWorldAnimObject *object = livingWorldManager()->findAnimObject( AsciiString( token ) );

	ini->initFromINI( object, LivingWorldAnimObject::m_fieldParseTable );
}
