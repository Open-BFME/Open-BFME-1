// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ?method@Rva00372FA0Owner@@QAEHPBXH_N@Z
//
// Retail 0x00372FA0, 181 bytes (RET 0xC at +0xB2, INT3 from +0xB5).
//
// Owner: ILT 0x0000983B jumps here. The matched callers
// ScriptActions::doBuildBaseBuilding and doBuildBaseBuildingInSlot
// (ScriptActionsBuildBase.cpp) and Rva002FE590ScriptActions::apply
// (Rva002FE590CastleBuild.cpp) call it with ecx = the module that
// Object::findModule returns for nameToKey("CastleBehavior"). Nothing names
// the method. The body keeps the established bank name; Rva00372FA0Owner is
// the CastleBehavior view below.
//
// It picks the ObjectID vector at +0xB8, or the one at +0xDC when the dword at
// +0xCC of the first argument has its sign bit set (the destructor 0x003728E0
// frees vectors at both offsets; CastleBehaviorRva00371B00.cpp walks them).
// Index -2 offers every ID to the helper Rva00372E40 until one returns
// non-zero; any other index is clamped to the vector and tried once.
// The word at +0xA0 is forwarded as the helper's first argument.
//
// Shape ported from Open-BFME-2 e2e99959950e Rva003980BF::rva003980BF
// (Code/GameEngine/Source/Common/Rva003980BFSelect.cpp, BFME 2 retail
// 0x003980BF); the offsets, the range test and the callee are BFME 1's, read
// from retail. The block-scope ID local before each helper call keeps the ID
// in EAX and the +0xA0 word in EDX at both call sites, as retail does.
//
// Callees (tools/callees.py): Rva00372E40 via ILT 0x000386FE (x2).

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <vector>

typedef int ObjectID;

int Rva00372E40(void *unused, int id, const void *cArg, bool flag);

// The CastleBehavior members this body reads, as CastleBehaviorRva00371B00.cpp
// declares them.
class Rva00372FA0Owner
{
public:
	int method(const void *whatToBuild, int which, bool flag);

private:
	unsigned char m_unmodelled00[0xA0];
	ObjectID m_objectID;
	unsigned char m_unmodelledA4[0xB8 - 0xA4];
	_STL::vector<ObjectID> m_objectIDsB8;
	unsigned char m_unmodelledC4[0xDC - 0xC4];
	_STL::vector<ObjectID> m_objectIDsDC;
};

int Rva00372FA0Owner::method(const void *whatToBuild, int which, bool flag)
{
	if (whatToBuild == 0)
		return 0;
	const _STL::vector<ObjectID> *ids = &m_objectIDsB8;
	if ((*(const unsigned int *)((const char *)whatToBuild + 0xCC) & 0x80000000u) != 0)
		ids = &m_objectIDsDC;
	if (which == -2)
	{
		for (_STL::vector<ObjectID>::const_iterator it = ids->begin(); it != ids->end(); ++it)
		{
			ObjectID id = *it;
			int result = Rva00372E40((void *)m_objectID, id, whatToBuild, flag);
			if (result != 0)
				return result;
		}
	}
	else if (ids->size() > 0)
	{
		int index = which;
		if (index > ids->size() - 1)
			index = ids->size() - 1;
		else if (index < 0)
			index = 0;
		ObjectID id = (*ids)[index];
		int result = Rva00372E40((void *)m_objectID, id, whatToBuild, flag);
		if (result != 0)
			return result;
	}
	return 0;
}
