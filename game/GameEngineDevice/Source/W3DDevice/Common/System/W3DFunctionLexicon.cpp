// Open-BFME: the W3D function-lexicon constructor at retail 0x006C05D0.
// The reference class derives directly from FunctionLexicon and adds no
// members; its empty constructor therefore only calls the base constructor
// and installs the W3D vftable.

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// Keep this ABI view TU-local.  The W3D header is not on the BFME build
// profile's include path. This partial polymorphic view supplies the base
// constructor and the named W3D vtable needed by this constructor; it does
// not describe the complete virtual interface.
class FunctionLexicon
{
public:

	FunctionLexicon( void );
	virtual ~FunctionLexicon( void );
	virtual void init( void );
	virtual void postProcessLoad( void );
	virtual void reset( void );
	virtual void update( void );
	virtual void draw( void );
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot06, FunctionLexicon, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, FunctionLexicon, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, FunctionLexicon, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class W3DFunctionLexicon : public FunctionLexicon
{
public:

	W3DFunctionLexicon( void );
	virtual ~W3DFunctionLexicon( void );
	virtual void init( void );
	virtual void reset( void );
	virtual void update( void );
};

W3DFunctionLexicon::W3DFunctionLexicon( void )
{
}

// Retail 0x006C0650: extend-base reset, a lone tail jump to FunctionLexicon::reset
// (ILT 0x000097A0); ilt_oracle CONFIRMED the name at the vtable ILT 0x0002ABB7.
void W3DFunctionLexicon::reset( void )
{
	FunctionLexicon::reset();
}
