// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// readable body of ??0TexBufferClass@@: game/Libraries/Source/WWVegas/WW3D2/meshmatdesc.cpp

#include <string.h>

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GTexBufferClass@@UAEPAXI@Z" )() throw( ... );

class ShareBufferClassBase
{
public:
	ShareBufferClassBase(int count, const char *name, int flags);
	virtual ~ShareBufferClassBase();

protected:
	int field04;
	int field08;
	void *Array;
	int Count;
public:
	BFME_TABLE_BASE
	virtual void shareBufferClassBaseSlot01() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/meshmatdesc.h
class TexBufferClass : public ShareBufferClassBase
{
public:
	TexBufferClass(int count, const char *name);
public:
	BFME_TABLE_SLOT( shareBufferClassBaseSlot01, ShareBufferClassBase, "??_GTexBufferClass@@UAEPAXI@Z" )
};

// ??0TexBufferClass@@QAE@HPBD@Z
TexBufferClass::TexBufferClass(int count, const char *name)
	: ShareBufferClassBase(count, name, 0)
{
	memset(Array, 0, (unsigned)Count * 4u);
}
