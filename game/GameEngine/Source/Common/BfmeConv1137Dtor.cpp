// cl: /DNDEBUG /MD /EHsc

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_006e1dd0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GMaterialPassClass@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Install_Materials@BfmeB1137@@UBEXXZ")() throw(...);
extern "C" void __identifier("?Install_Materials@MaterialPassClass@@UBEXXZ")() throw(...);
extern "C" void __identifier("?UnInstall_Materials@BfmeB1137@@UBEXXZ")() throw(...);
extern "C" void __identifier("?UnInstall_Materials@MaterialPassClass@@UBEXXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/texture.h
class TextureClass
{
public:
	void Release_Ref(void);
};

class BfmeTexHold1137
{
public:
	~BfmeTexHold1137(void)
	{
		if (m_texture)
			m_texture->Release_Ref();
	}

private:
	TextureClass *m_texture;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/matpass.h
class MaterialPassClass
{
public:
	virtual ~MaterialPassClass(void);
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, MaterialPassClass, "??_GMaterialPassClass@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, MaterialPassClass, "?Install_Materials@MaterialPassClass@@UBEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, MaterialPassClass, "?UnInstall_Materials@MaterialPassClass@@UBEXXZ" )
};

class BfmeB1137 : public MaterialPassClass
{
public:
	virtual ~BfmeB1137(void);

private:
	unsigned char m_unmodelled[0x54];
	BfmeTexHold1137 m_tex0;
	BfmeTexHold1137 m_tex1;
	BfmeTexHold1137 m_tex2;
	BfmeTexHold1137 m_tex3;
public:
	BFME_TABLE_SLOT( tableSlot01, MaterialPassClass, "??_GGen_dtor_006e1dd0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot02, MaterialPassClass, "?Install_Materials@BfmeB1137@@UBEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, MaterialPassClass, "?UnInstall_Materials@BfmeB1137@@UBEXXZ" )
};

// ??1BfmeB1137@@UAE@XZ
BfmeB1137::~BfmeB1137(void)
{
}
