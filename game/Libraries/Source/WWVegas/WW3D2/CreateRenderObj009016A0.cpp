// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep
// stlport
// Retail 0x009016A0 (1107 bytes), called by Create_Render_Obj at 0x00901F80 and by
// 0x00778590. Looks up the prototype of a render object by its lower-case name and
// creates an instance. A scale, a color, texture replacements or excluded parts get
// a prototype of their own, made once under a name that spells them out. BFME 2 has
// the same function as RenderAsset::CreateRenderObj at 0x0013682B (open-bfme-2,
// WW3D2/RenderAssetParseBFME2.cpp); the BFME 1 sibling is at 0x00901B00.
#include <string.h>
#include "texture.h"
#include <string>
#include <vector>

// Retail calls the string destructor through ILT 0x0001642D.
namespace _STL { template <> basic_string<char, char_traits<char>, allocator<char> >::~basic_string(); }

class RenderObjClass;
class BfmeThingVGK { public: void bfmeGoVGK(const char *); };
class Prototype00901B00 {
public:
 virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
 virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
 virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
 virtual void s30(); virtual void s34(); virtual void s38();
 virtual BfmeThingVGK *create();
};
class Rva009EBCE0AssetReference {
public:
 Prototype00901B00 *m_object;
 ~Rva009EBCE0AssetReference() { if (m_object) ((TextureBaseClass *)m_object)->Release_Ref(); }
};
extern Rva009EBCE0AssetReference Rva009EBCE0_GetPrototype(const char *);
class Gen008FF1B0 {
public:
 Gen008FF1B0(void *);
 ~Gen008FF1B0() { if (m_object) ((TextureBaseClass *)m_object)->Release_Ref(); }
 void assign(const Rva009EBCE0AssetReference &r) { bfmeInit((void *)&r); }
 Prototype00901B00 *m_object;
private:
 Gen008FF1B0 *bfmeInit(void *);
};
extern void j_0000b109();
class Rva00900FF0VecOfVec;
static __forceinline void destroyVec00901B00(Rva00900FF0VecOfVec &value);
class Rva00900FF0VecOfVec {
public:
 Rva00900FF0VecOfVec() : m_start(0),m_finish(0),m_end(0) {}
 Rva00900FF0VecOfVec(const Rva00900FF0VecOfVec &);
 ~Rva00900FF0VecOfVec() { destroyVec00901B00(*this); }
 char *m_start,*m_finish,*m_end;
};
static __forceinline void destroyVec00901B00(Rva00900FF0VecOfVec &value)
{
 typedef void (Rva00900FF0VecOfVec::*Operation)();
 union { void *address; Operation method; } call;
 call.address = reinterpret_cast<void *>(j_0000b109);
 (value.*call.method)();
}
class Rva00900FF0 {
public:
 Rva00900FF0(const char *,const char *,int,int,Rva00900FF0VecOfVec,Rva00900FF0VecOfVec,Rva00900FF0VecOfVec,int);
 char m_00[0x74];
};
struct StrView008FED30 { char *start,*finish; };
extern void Munge_Render_Obj_Name(char *,const char *,float,int,StrView008FED30 *,StrView008FED30 *,int) throw();
extern bool Render_Obj_Exists(const char *);
extern void Add_Prototype(void *);
// ?g_012D6DA8@@3_NA: retail 0x012D6DA8 recorded as ?g_flag12D6DA8@@3_NA
extern bool g_flag12D6DA8;
inline float abs00901B00(float x) { *(unsigned *)&x &= 0x7fffffff; return x; }
typedef _STL::vector<_STL::string> StringVector;

RenderObjClass *Rva009016A0(const char *name, float scale, int color,
	StringVector &textures, StringVector &replacements, StringVector &excluded, int extra)
{
	if (!name || *name == '#')
		return 0;

	char lowered[2048];
	strcpy(lowered, name);
	_strlwr(lowered);
	Gen008FF1B0 prototype((void *)&Rva009EBCE0_GetPrototype(lowered));
	if (!prototype.m_object)
		return 0;

	if (!g_flag12D6DA8)
		color = 0;
	bool scaled = abs00901B00(scale - 1.0f) > 0.01f;
	bool colored = (color & 0xffffff) != 0;
	if (!scaled && !colored && textures.empty() && replacements.empty())
		return (RenderObjClass *)prototype.m_object->create();

	_STL::string replacementNames;
	_STL::string excludedNames;
	for (unsigned int i = 0; i < replacements.size(); i++)
	{
		replacementNames += replacements[i].c_str();
		replacementNames += "&";
	}
	for (unsigned int j = 0; j < excluded.size(); j++)
	{
		excludedNames += excluded[j].c_str();
		excludedNames += "&";
	}

	char modified[2048];
	Munge_Render_Obj_Name(modified, name, scale, color, (StrView008FED30 *)&replacementNames,
		(StrView008FED30 *)&excludedNames, extra);
	if (!Render_Obj_Exists(modified))
		Add_Prototype(new Rva00900FF0(modified, name, *(int *)&scale, color,
			(Rva00900FF0VecOfVec &)textures, (Rva00900FF0VecOfVec &)replacements,
			(Rva00900FF0VecOfVec &)excluded, extra));
	prototype.assign(Rva009EBCE0_GetPrototype(modified));
	if (prototype.m_object)
	{
		BfmeThingVGK *result = prototype.m_object->create();
		if (result)
		{
			result->bfmeGoVGK(name);
			return (RenderObjClass *)result;
		}
	}
	return 0;
}
