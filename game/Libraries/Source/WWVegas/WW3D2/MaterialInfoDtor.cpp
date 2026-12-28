// cl: /DNDEBUG /MD /EHsc
// BFME MaterialInfoClass destructor at 0x00930F60 / 175 bytes.
// Layout/vtable identities follow MaterialInfoClassCtor.cpp. Free releases
// materials first, then owned texture cells and vertex-pointer storage unwind.
// Nonthrowing array deallocation removes the spurious EH state before the
// final POD vector cleanup; TextureClass::Release_Ref can still unwind.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??8?$VectorClass@PAVPrototypeClass@@@@UBE_NABV0@@Z")() throw(...);
extern "C" void __identifier("?ID@?$VectorClass@PAVFontCharsBuffer@@@@UAEHPBQAVFontCharsBuffer@@@Z")() throw(...);
extern "C" void __identifier("?ID@?$VectorClass@PAVPrototypeClass@@@@UAEHABQAVPrototypeClass@@@Z")() throw(...);
extern "C" void __identifier("?Resize@?$VectorClass@VBfmeHandleCX@@@@UAE_NHPBVBfmeHandleCX@@@Z")() throw(...);
extern "C" void __identifier("?bfmeClearUHA@BfmeThingUHA@@QAEXXZ")() throw(...);

class VertexMaterialClass;
extern "C" const void *__identifier("??_7?$VectorClass@PAVVertexMaterialClass@@@@6B@")[];
void __cdecl operator delete[](void *) throw();

class TextureClass
{
public:
	void Release_Ref();
};

template <class T>
class RefCountPtr
{
public:
	RefCountPtr() : Referent(0) {}
	~RefCountPtr()
	{
		if (Referent != 0)
		{
			Referent->Release_Ref();
		}
	}

private:
	T *Referent;
};

typedef RefCountPtr<TextureClass> TextureVectorCell;

class TextureVectorBaseCtorShim
{
public:
	__declspec(noinline) TextureVectorBaseCtorShim(int, TextureVectorCell const *);
	virtual ~TextureVectorBaseCtorShim() {
  if(Vector && IsAllocated) { delete[] Vector; Vector=0; }
  IsAllocated=false;
  VectorMax=0;
 }
 TextureVectorBaseCtorShim &operator=(const TextureVectorBaseCtorShim &);

private:
	TextureVectorCell *Vector;
	int VectorMax;
	bool IsValid;
	bool IsAllocated;
	bool VectorClassPad[2];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, TextureVectorBaseCtorShim, "??8?$VectorClass@PAVPrototypeClass@@@@UBE_NABV0@@Z" )
	BFME_TABLE_SLOT( tableSlot02, TextureVectorBaseCtorShim, "?Resize@?$VectorClass@VBfmeHandleCX@@@@UAE_NHPBVBfmeHandleCX@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, TextureVectorBaseCtorShim, "?bfmeClearUHA@BfmeThingUHA@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, TextureVectorBaseCtorShim, "?ID@?$VectorClass@PAVPrototypeClass@@@@UAEHABQAVPrototypeClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, TextureVectorBaseCtorShim, "?ID@?$VectorClass@PAVFontCharsBuffer@@@@UAEHPBQAVFontCharsBuffer@@@Z" )
};

class MaterialVector {
public:
 ~MaterialVector() {
  Vtable=(unsigned)__identifier("??_7?$VectorClass@PAVVertexMaterialClass@@@@6B@");
  if(Vector && IsAllocated) { delete[] Vector; Vector=0; }
  IsAllocated=false;
  VectorMax=0;
 }
private:
 unsigned Vtable; VertexMaterialClass **Vector; int VectorMax;
 bool IsValid, IsAllocated; char pad[2]; int ActiveCount, GrowthStep;
};

class TextureVector : public TextureVectorBaseCtorShim
{
public:
private:
	int ActiveCount, GrowthStep;
};

class RefCountClass
{
public:
	RefCountClass() : Count(1) {}
	virtual void Delete_This() { delete this; }

protected:
	virtual ~RefCountClass() {}

private:
	int Count;
};

class MaterialInfoClass : public RefCountClass
{
public:
	MaterialInfoClass(const MaterialInfoClass &);
private:
 void Free();
public:
	virtual ~MaterialInfoClass();

private:
	MaterialVector VertexMaterials;
	TextureVector Textures;
};

MaterialInfoClass::~MaterialInfoClass()
{
 Free();
}

void Force_MaterialInfoClass_Deleting_Destructor(MaterialInfoClass *material_info)
{
	delete material_info;
}
