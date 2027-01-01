// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// The INI `ModifierList` block parser -- what a Leadership/attribute-bonus mod
// edits. The block registry read out of the exe (docs/ini_schema.md) roots the
// keyword `ModifierList` at this function, 0x0036B7C0, and the block has no
// FieldParse table of its own: it allocates the definition, takes the block
// name as its first token, keys it through TheNameKeyGenerator, then hands the
// rest of the body to INI::initFromINI with the definition's own field table.
//
// The definition class it allocates is the one whose reset/primaryValueFor/
// secondaryValueFor bodies are already matched as AttributeModifierDefinition
// (Rva00369860Reset.cpp). It keeps its address-derived name here because the
// ctor pin and the STLport insertion pin in targets/game/reverse/symbols.csv spell it that
// way; renaming it is a separate change across both translation units.

#include <vector>

struct FieldParse;

#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextToken( const char *separators = 0 );
	void initFromINI( void *object, const FieldParse *fields );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/NameKeyGenerator.h
// NameKeyType is an enum upstream, not a typedef for int: the enum is part of
// the return type's mangling (?AW4NameKeyType@@), so `int` here mangles to
// ?nameToKey@NameKeyGenerator@@QAEHPBD@Z and can never link against the real
// body at 0x0008FFC0.  Same underlying type, same code.
#include "../../../Include/Common/NameKeyType.h"





class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

extern NameKeyGenerator *TheNameKeyGenerator;

extern "C" void __identifier( "?m@Gen_00369fc0@@QAEIXZ" )() throw( ... );
class Rva00369860State
{
public:
	Rva00369860State();

	char m_unreconstructed00[ 0x10 ];
	AsciiString m_name;
	int m_nameKey;
	char m_unreconstructed18[ 0x78 ];
};

class Rva00369860Registry
{
public:
	void rva0036B770( Rva00369860State *state );

	char m_unreconstructed00[ 8 ];
	std::vector<Rva00369860State *> m_states;
};

// Retail 0x0036B770: append a definition.
void Rva00369860Registry::rva0036B770( Rva00369860State *state )
{
	m_states.push_back( state );
}

// Retail 0x012f07e4: use the existing data owner; retain the local pointee view.
extern class AttributeModifierDefinitionStore *TheAttributeModifierDefinitionStore;

void parseModifierListDefinition( INI *ini )
{
	register Rva00369860State *state = new Rva00369860State;
	const FieldParse *fields = ((const FieldParse *(*)())&__identifier( "?m@Gen_00369fc0@@QAEIXZ" ))();
	const char *name = ini->getNextToken( 0 );

	{
		AsciiString stateName( name );
		state->m_name = stateName;
	}
	{
		AsciiString nameForKey( name );
		state->m_nameKey = TheNameKeyGenerator->nameToKey( nameForKey.str() );
	}

	ini->initFromINI( state, fields );
	reinterpret_cast<Rva00369860Registry *>(TheAttributeModifierDefinitionStore)->rva0036B770( state );
}
