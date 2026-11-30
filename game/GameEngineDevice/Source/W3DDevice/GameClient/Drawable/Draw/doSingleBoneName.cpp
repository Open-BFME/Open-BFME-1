// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /MD /EHsc /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/asciistring8 /Igame/Libraries/Source/WWVegas /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// Retail 0x0076D850, 909 bytes: W3DModelDraw's public-bone name resolver.
// The BFME string wrapper is kept local: its one-pointer StringBase layout and
// releaseBuffer cleanup are the layout witnessed by the retail body.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE 1

#include "WWMath/matrix3d.h"
#include "WW3D2/RendObj.h"
#include <map>

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"


template <typename T>
struct Rva0076D850StringData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

template <typename T>
class StringBase
{
	friend class AsciiString;

private:
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase<T> &other);
	Rva0076D850StringData<T> *m_data;

public:
	void toLower();
	// Retail's own COMDAT names for these two tests: the ledger matches
	// ?isNone@?$StringBase@D@@QBE_NXZ at 0x008881A0 and
	// ?isEmpty@?$StringBase@D@@QBE_NXZ at 0x0005E4C0. Declaring them on the
	// AsciiString stand-in named two bodies retail does not hold.
	Bool isNone() const;
	Bool isEmpty() const;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other)
		: StringBase<char>(*(const StringBase<char> *)&other) {}
	~AsciiString() { releaseBuffer(); }

	const char *str() const
	{
		return m_data ? m_data->m_text : "";
	}
	void toLower() { StringBase<char>::toLower(); }
	void format(AsciiString format, ...);

protected:
	void releaseBuffer();
};

#include "../../../../../../GameEngine/Include/Common/NameKeyType.h"






class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

inline NameKeyType NAMEKEY(const AsciiString &name)
{
	return TheNameKeyGenerator->nameToKey(name.str());
}

struct PristineBoneInfo
{
	Matrix3D mtx;
	Int boneIndex;
};

typedef std::map<NameKeyType, PristineBoneInfo, std::less<NameKeyType> >
	PristineBoneInfoMap;

extern void setFPMode();

static Bool findSingleBone(RenderObjClass *robj, const AsciiString &boneName,
	Matrix3D &mtx, Int &boneIndex)
{
	const StringBase<char> *fullName = (const StringBase<char> *)&boneName;
	if (fullName->isNone() || fullName->isEmpty())
		return false;

	boneIndex = robj->Get_Bone_Index(boneName.str());
	if (boneIndex != 0)
	{
		mtx = robj->Get_Bone_Transform(boneIndex);
		return true;
	}
	else
	{
		return false;
	}
}

static Bool findSingleSubObj(RenderObjClass *robj, const AsciiString &boneName,
	Matrix3D &mtx, Int &boneIndex)
{
	const StringBase<char> *fullName = (const StringBase<char> *)&boneName;
	if (fullName->isNone() || fullName->isEmpty())
		return false;

	RenderObjClass *childObject = robj->Get_Sub_Object_By_Name(boneName.str());
	if (childObject)
	{
		mtx = childObject->Get_Transform();
		for (Int subObj = 0; subObj < robj->Get_Num_Sub_Objects(); ++subObj)
		{
			RenderObjClass *test = robj->Get_Sub_Object(subObj);
			if (test == childObject)
				boneIndex = robj->Get_Sub_Object_Bone_Index(0, subObj);
			if (test)
				test->Release_Ref();
		}
		childObject->Release_Ref();
		return true;
	}
	else
	{
		return false;
	}
}

// ?doSingleBoneName@@YA_NPAVRenderObjClass@@ABVAsciiString@@AAV?$map@W4NameKeyType@@UPristineBoneInfo@@U?$less@W4NameKeyType@@@_STL@@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@4@@_STL@@@Z
static __declspec(noinline) Bool doSingleBoneName(RenderObjClass *robj, const AsciiString &boneName,
	PristineBoneInfoMap &map)
{
	Bool foundAsBone = false;
	Bool foundAsSubObj = false;

	PristineBoneInfo info;
	AsciiString tmp;

	AsciiString boneNameTmp = boneName;
	boneNameTmp.StringBase<char>::toLower();

	setFPMode();

	if (findSingleBone(robj, boneNameTmp, info.mtx, info.boneIndex))
	{
		map[NAMEKEY(boneNameTmp)].PristineBoneInfo::PristineBoneInfo(info);
		foundAsBone = true;
	}

	for (Int i = 1; i <= 99; ++i)
	{
		tmp.format(AsciiString("%s%02d"), boneNameTmp.str(), i);
		if (findSingleBone(robj, tmp, info.mtx, info.boneIndex))
		{
			map[NAMEKEY(tmp)].PristineBoneInfo::PristineBoneInfo(info);
			foundAsBone = true;
		}
		else
		{
			break;
		}
	}

	if (!foundAsBone)
	{
		if (findSingleSubObj(robj, boneNameTmp, info.mtx, info.boneIndex))
		{
			map[NAMEKEY(boneNameTmp)].PristineBoneInfo::PristineBoneInfo(info);
			foundAsSubObj = true;
		}

		for (Int i = 1; i <= 99; ++i)
		{
			tmp.format(AsciiString("%s%02d"), boneNameTmp.str(), i);
			if (findSingleSubObj(robj, tmp, info.mtx, info.boneIndex))
			{
				map[NAMEKEY(tmp)].PristineBoneInfo::PristineBoneInfo(info);
				foundAsSubObj = true;
			}
			else
			{
				break;
			}
		}
	}

	return foundAsBone || foundAsSubObj;
}

// ?rva0076D850Anchor@@YA_NPAVRenderObjClass@@ABVAsciiString@@AAV?$map@W4NameKeyType@@UPristineBoneInfo@@U?$less@W4NameKeyType@@@_STL@@V?$allocator@U?$pair@$$CBW4NameKeyType@@UPristineBoneInfo@@@_STL@@@4@@_STL@@@Z
__declspec(noinline) Bool rva0076D850Anchor(RenderObjClass *robj,
	const AsciiString &boneName, PristineBoneInfoMap &map)
{
	return doSingleBoneName(robj, boneName, map);
}
