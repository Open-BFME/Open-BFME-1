// cl: /DNDEBUG /MD /EHsc
//
// WW3D FontCharsClass scalar-deleting destructor.  The matched constructor
// at 0x00940610 installs vtable 0x0113CE8C; after RefCountClass::Delete_This,
// its second slot is the deleting wrapper at 0x00940770.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GFontCharsClass@@UAEPAXI@Z" )() throw( ... );

class FontCharsClass
{
	friend void forceFontCharsClassDeletingDestructorCopy(const FontCharsClass &that);
public:
	virtual ~FontCharsClass();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( fontCharsClassSlot01, FontCharsClass, "??_GFontCharsClass@@UAEPAXI@Z" )
};


void Force_FontCharsClass_Deleting_Destructor(FontCharsClass *font)
{
	delete font;
}

// ~FontCharsClass is matched out of line (FontCharsClassDestructorBFME.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceFontCharsClassDeletingDestructorCopy(const FontCharsClass &that)
{
	FontCharsClass value(that);
}
