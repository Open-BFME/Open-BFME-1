// ?rva00374420Update@Gen_00374420@@QAEXPAURva003720F0Context@@0@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/sweep /Iinputs/reference/shims/namekeygenerator /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x00374420, 386B. No caller/vtable proves the enclosing class's own
// identity (a CastleBehavior-shaped neighbourhood, but this+0xa0 and
// this+0xc4/+0xc8 do not match the CastleBehavior::m_pendingObjectID layout
// already witnessed at +0x14 in CastleBehaviorIsPendingObjectUnavailable.cpp,
// so it is a different/larger class). Everything else is proven: the
// nameToKey("CastleMemberBehavior") static-key cache is the same idiom
// landed in CastleMemberBehaviorFind.cpp; the inline hash_map bucket walk
// over TheBfmeGameLogic's object registry matches GameLogicFindObjectByID.cpp
// byte-for-byte (same STLport hash_map<ObjectID,Object*> instantiation,
// node layout next@0/key@4/value@8); and the per-object action block calls
// Object::clearAndSetModelConditionFlags (ILT 0x95ED), a vtable-slot-0x28
// Drawable accessor, Drawable::applyPendingModelConditionFlags(false),
// Object::findModule with the
// cached key, and Rva003720F0Owner::update (the SAME real landed method as
// Rva003720F0AudioRefresh.cpp) forwarding this function's own two Context*
// parameters -- so the found CastleMemberBehavior module shares that
// update(Context*, Context*) entry point. Address-derived owner name kept
// per naming rules.

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
// Same VC7.1 placement-new guard as sweep/PreRTS.h.
#define __PLACEMENT_VEC_NEW_INLINE
#include "Common/NameKeyGenerator.h"
#include <hash_map>
#include <vector>


class BfmeX1011;
class BfmeLook1011
{
public:
	BfmeX1011 *bfmeFind1011(int id);
};
class GameLogic;
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class Module;
class Drawable
{
	friend class Gen_00374420;
	void applyPendingModelConditionFlags(bool immediate);
};

struct Rva003720F0Context;
class Rva003720F0Owner
{
public:
	void update(Rva003720F0Context *previous, Rva003720F0Context *current);
};

// vtable slot 0x28 (index 10) reaches a Drawable-fetch accessor.
class ObjectSlot10View
{
public:
	virtual void _pad0(void);
	virtual void _pad1(void);
	virtual void _pad2(void);
	virtual void _pad3(void);
	virtual void _pad4(void);
	virtual void _pad5(void);
	virtual void _pad6(void);
	virtual void _pad7(void);
	virtual void _pad8(void);
	virtual void _pad9(void);
	virtual Drawable *getDrawableSlot10(void);
};

// Object as this function reaches it: the hash_map's mapped_type. Same slice
// as GameLogicFindObjectByID.cpp's ObjectPtrHash value; here it is also a
// polymorphic pointer used for the vtable-0x28 call and the pinned wrappers.
template <int N> class BitFlags;
typedef BitFlags<320> ModelConditionFlags;

class Object
{
	friend class Gen_00374420;
protected:
	Module *findModule(NameKeyType key) const;
public:
	void clearAndSetModelConditionFlags(const ModelConditionFlags &clr,
		const ModelConditionFlags &set);
	void *m_vtable;
};

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>,
	_STL::equal_to<ObjectID> > ObjectPtrHash;

struct HNode { HNode *next; ObjectID key; Object *value; };
class GameLogic
{
public:
	char m_slice_pad[0xB4];
	HNode **m_begin;
	HNode **m_end;
};
static inline GameLogic *glp() { return (GameLogic *)TheBfmeGameLogic; }
static inline GameLogic *gl() { return *(GameLogic * volatile *)&TheBfmeGameLogic; }
struct HIt { HNode *n; HNode *cur; };
static inline Object *findObj(ObjectID id) {
	if (!id) return 0;
	GameLogic *g = gl();
	unsigned n = g->m_end - g->m_begin;
	HNode *first;
	for (first = glp()->m_begin[(unsigned)id % n]; first && first->key != id; first = first->next) {}
	HIt it; it.n = first;
	if (it.n == 0) return 0;
	return it.n->value;
}

class Gen_00374420
{
public:
	void rva00374420Update(Rva003720F0Context *previous,
		Rva003720F0Context *current);

private:
	unsigned char m_pad00[0xa0];
	ObjectID m_singleObjectID;
	unsigned char m_pad0a4[0xc4 - 0xa4];
	_STL::vector<ObjectID> objects;
};

// ?rva00374420Update@Gen_00374420@@QAEXPAURva003720F0Context@@0@Z
void Gen_00374420::rva00374420Update(Rva003720F0Context *previous,
	Rva003720F0Context *current)
{
	static NameKeyType key = TheNameKeyGenerator->nameToKey("CastleMemberBehavior");

 {
	Object *object = (Object *)((BfmeLook1011 *)TheBfmeGameLogic)->bfmeFind1011(
		m_singleObjectID);
	if (object)
	{
		object->clearAndSetModelConditionFlags(
			*(const ModelConditionFlags *)previous, *(const ModelConditionFlags *)current);

		reinterpret_cast<ObjectSlot10View *>(object)->getDrawableSlot10()->applyPendingModelConditionFlags(false);

		Module *module = object->findModule(key);
		if (module)
			((Rva003720F0Owner *)module)->update(previous, current);
	}

 }
 {
	for (unsigned i = 0; i < objects.size(); ++i)
	{
		Object *found=findObj(objects[i]);
        if(!found) continue;
		found->clearAndSetModelConditionFlags(
			*(const ModelConditionFlags *)previous, *(const ModelConditionFlags *)current);

		reinterpret_cast<ObjectSlot10View *>(found)->getDrawableSlot10()->applyPendingModelConditionFlags(false);

		Module *module2 = found->findModule(key);
		if (module2)
			((Rva003720F0Owner *)module2)->update(previous, current);
	}
}
}
