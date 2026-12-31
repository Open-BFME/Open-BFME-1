// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /MD /EHsc /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/asciistring8 /Igame/Libraries/Source/WWVegas /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"



void __cdecl operator delete(void *) throw();
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE 1
#include "WWMath/matrix3d.h"
#include "WW3D2/RendObj.h"
#include <algorithm>
#include <bitset>
#include <map>
#include <set>
#include <vector>

// TU-local wide model of BFME's reference-counted narrow string: the copy
// constructor (0x00887B60), set (0x00887C90), concat (0x00887D60) and the
// private releaseBuffer (0x00887940) stay out of line; the destructor, str()
// and the one-character concat inline, as every retail call site shows.
template <typename T> struct Rva007739F0StringData
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;

public:
	void set(const StringBase<T> &src);
	void concat(const T *str, int len);
	void toLower();
	Bool isNone() const;
	Bool isEmpty() const;

private:
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase<T> &src);
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();

	Rva007739F0StringData<T> *m_data;
};

class AsciiString : public StringBase<char>
{
public:
	AsciiString() {}
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &that) : StringBase<char>(that) {}
	~AsciiString() {}

	AsciiString &operator=(const AsciiString &that)
	{
		StringBase<char>::set(that);
		return *this;
	}

	bool hasNoText() const { return !m_data || m_data->m_length == 0; }
	void format(AsciiString format, ...);

	const char *str() const
	{
		return m_data ? m_data->m_text : "";
	}

	void concat(char c) { StringBase<char>::concat(&c, 1); }
	void concat(const char *s, int len);

	int compare(const AsciiString &s) const
	{
		int thatLen = s.m_data ? s.m_data->m_length : 0;
		const char *thatData = s.m_data ? &s.m_data->m_text[0] : (const char *)"";
		int thisLen = m_data ? m_data->m_length : 0;
		const char *thisData = m_data ? &m_data->m_text[0] : (const char *)"";
		int n = thisLen < thatLen ? thisLen : thatLen;
		int c = memcmp(thisData, thatData, n);
		return c != 0 ? c : thisLen - thatLen;
	}

	friend bool operator<(const AsciiString &left, const AsciiString &right);
};

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

class Debug
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual Debug &operator<<(const char *text);
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C(int report);

	class Format
	{
	public:
		explicit Format(const char *format, ...);

	private:
		char m_buffer[512];
	};
};

Debug &operator<<(Debug &debug, const StringBase<char> &text);

class BfmeAwakenDebug
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual Debug *slot6C(int first, int second);
};

extern void *g_Rva00F36E5C; // VA 01336E5C debug manager cell (data_rows.csv owner)
#define TheBfmeAwakenDebug (static_cast<BfmeAwakenDebug *>(g_Rva00F36E5C))
extern void _bfme_debugRecordCallsite(int kind);
extern bool _bfme_debugReportingEnabled(void);

Bool Render_Obj_Exists(const char *name);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride(void) const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

private:
	Overridable *m_nextOverride;
};

// The template view this body reads: an AsciiString at +0x20 (unwitnessed).
struct Rva007739F0TemplateView
{
	unsigned char m_unmodelled00[0x20];
	AsciiString m_name20;
};

// Drawable: template at +0x04, status word at +0x110 (witnessed m_status).
class Drawable
{
public:
	const Rva007739F0TemplateView *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const Rva007739F0TemplateView *)m_template->getFinalOverride();
	}

	UnsignedInt getStatusBits() const { return m_status; }

private:
	void *m_vtable;
	const Overridable *m_template;
	unsigned char m_unmodelled008[0x108];
	UnsignedInt m_status;
};

class GameLODManager
{
public:
	Int getValue16C4() const { return m_value16C4; }

private:
	unsigned char m_unmodelled0000[0x16c4];
	Int m_value16C4;
};

extern GameLODManager *TheGameLODManager;

// 0x0075B4A0: the level-of-detail suffix kind for a drawable (2, 1 or 0);
// status bit 0x20 forces the low kind and reports it through forcedLow.
// Defined here, out of line, as in retail: the caller below keeps the
// drawable pointer in EDX across the call because this body leaves EDX alone,
// and validateCachedBones does the same with the animation list.
// ?rva0075B4A0@@YAHPBVDrawable@@PA_N@Z
Int rva0075B4A0(const Drawable *drawable, Bool *forcedLow)
{
	Int level = TheGameLODManager->getValue16C4();
	if (level != 4 && drawable && (drawable->getStatusBits() & 0x20))
	{
		if (forcedLow)
			*forcedLow = true;
		level = 1;
	}

	switch (level)
	{
	case 0:
	case 1:
		return 2;
	case 2:
		return 1;
	case 3:
	case 4:
		return 0;
	}
	return 0;
}

// 0x00761D20: the model name with its level-of-detail suffix ("M" for kind
// 1, "L" for kind 2); a negative kind returns the name unchanged.
// ?rva00761D20@@YA?AVAsciiString@@ABV1@H@Z
AsciiString rva00761D20(const AsciiString &name, Int kind)
{
	if (kind < 0)
		return name;

	AsciiString result = name;
	switch (kind)
	{
	case 1:
		result.concat("M", 1);
		break;
	case 2:
		result.concat("L", 1);
		break;
	}
	return result;
}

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
// Retail 0x0076D850, 909 bytes: W3DModelDraw's public-bone name resolver.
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



class HAnimClass;
RenderObjClass *Create_Render_Obj(const char *name, float scale, int color);
extern bool Fast_Slerp_Use_Inline;

// The tree member the retail linker kept for this map's clear().
struct Gen_t_007682d0_p12cd { int a[3]; Gen_t_007682d0_p12cd(); Gen_t_007682d0_p12cd(const Gen_t_007682d0_p12cd &); ~Gen_t_007682d0_p12cd(); };
typedef std::pair<const int, Gen_t_007682d0_p12cd> KeptPair;
typedef std::_Rb_tree<int, KeptPair, std::_Select1st<KeptPair>, std::less<int>, std::allocator<KeptPair> > KeptTree;
namespace _STL { template <> void KeptTree::clear(); }

class Rva007657F0
{
public:
	HAnimClass *resolve(const AsciiString &prefix, bool numbered, int number);
};

// Retail 0x00762380: the model name for a choice number.
class Gen_00762380
{
public:
	AsciiString method(int index) const;
};

class BoneAnimView
{
public:
	virtual void Delete_This();
	virtual void s01(); virtual void s02(); virtual void s03();
	virtual int Get_Num_Frames();
	void Add_Ref() { NumRefs++; }
	void Release_Ref() { NumRefs--; if (NumRefs == 0) Delete_This(); }
	int NumRefs;
};

struct BoneDrawableInfo
{
	int m_shroudStatusObjectID;
	const Drawable *m_drawable;
};

#define S(n) virtual void s##n();
class BoneRenderObjView
{
public:
	virtual void Delete_This();
	S(01) S(02)
	virtual int Class_ID() const;
	S(04) S(05) S(06) S(07) S(08) S(09) S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
	virtual void Validate_Transform() const;
	virtual void Set_Transform(const Matrix3D &m);
	S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37)
	S(38) S(39) S(40) S(41) S(42) S(43)
	virtual void Set_Animation(BoneAnimView *motion, float frame, int mode);
	S(45) S(46) S(47) S(48) S(49) S(50) S(51) S(52) S(53) S(54) S(55) S(56) S(57) S(58) S(59) S(60) S(61)
	S(62) S(63) S(64) S(65) S(66) S(67) S(68) S(69) S(70) S(71) S(72) S(73) S(74) S(75) S(76) S(77)
	S(78) S(79) S(80) S(81) S(82) S(83) S(84) S(85)
	virtual BoneDrawableInfo *Get_User_Data();
	S(87) S(88) S(89) S(90) S(91) S(92) S(93) S(94) S(95) S(96) S(97) S(98) S(99) S(100) S(101) S(102) S(103)
	S(104) S(105) S(106) S(107) S(108) S(109) S(110) S(111) S(112) S(113) S(114) S(115) S(116) S(117)
	S(118) S(119) S(120) S(121) S(122) S(123) S(124) S(125) S(126) S(127) S(128) S(129)
	virtual void Set_Animation_Frame_Rate_Multiplier(float multiplier);
	virtual BoneAnimView *Peek_Animation_And_Info(float &frame, int &numFrames, int &mode, float &mult);

	const Matrix3D &Get_Transform() const { Validate_Transform(); return Transform; }
	void Release_Ref() { NumRefs--; if (NumRefs == 0) Delete_This(); }

	int NumRefs;
	char m_pad08[0x18 - 0x08];
	Matrix3D Transform;
};
#undef S

struct Rva000C2A10Object
{
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13();
	virtual Rva000C2A10Object &operator<<(const char *text);
	virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18();
	virtual void CrashDone(int mode);
	Rva000C2A10Object *virtualDispatch(void *argument);
};
class BfmeDebugManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void SkipNext();
	virtual void slot25(); virtual void slot26();
	virtual Rva000C2A10Object &CrashBegin(const char *file, int line);
};
#define theDebugManager ((BfmeDebugManager *)g_Rva00F36E5C)

static __forceinline Rva000C2A10Object &reportMissingModel(const char *format, const char *name)
{
	Rva000C2A10Object &out = theDebugManager->CrashBegin(0, 0);
	return *out.virtualDispatch(&Debug::Format(format, name));
}

#define DEBUG_REPORT(report) \
	(_bfme_debugReportingEnabled() ? (_bfme_debugRecordCallsite(1), theDebugManager->SkipNext(), (report).CrashDone(2)) : (void)0)

struct BoneGameLogicView { char m_pad00[0x6b]; bool m_flag6B; };
struct BoneGameStateView { char m_pad00[0x54]; bool m_flag54; };
struct BoneGlobalDataView
{
	char m_pad000[0xC44];
	std::vector<AsciiString> m_standardPublicBones;
};
class GameLogic;
class GameState;
class GlobalData;
extern GameLogic *TheGameLogic;
extern GameState *TheGameState;
extern GlobalData *TheWritableGlobalData;

static __forceinline bool isDrawableDataLoaded()
{
	return (TheGameLogic && ((BoneGameLogicView *)TheGameLogic)->m_flag6B) ||
		(TheGameState && ((BoneGameStateView *)TheGameState)->m_flag54);
}

struct AnimationInfo007657F0
{
	char m_pad00[8];
	AsciiString m_name;
	char m_pad0C[0x38 - 0x0C];
};

struct BoneCacheState
{
	char m_pad00[0x2C];
	std::vector<AnimationInfo007657F0> m_animations;
	char m_pad38[0x3C - 0x38];
	int m_pristineFrame;
	char m_pad40[0x70 - 0x40];
	PristineBoneInfoMap m_pristineBones;
	char m_pad7C[0xAC - 0x70 - sizeof(PristineBoneInfoMap)];
	unsigned char m_validStuff;
};

enum { PRISTINE_BONES_VALID = 0x01, CLASSID_HLOD = 0x19 };

class Rva0076DCC0Owner : public Gen_00762380
{
public:
	void validateCachedBones(BoneRenderObjView *robj, float scale, BoneCacheState *state, int which);

	char m_pad00[0x34];
	AsciiString m_animPrefix;
	char m_pad38[0x40 - 0x38];
	std::vector<AsciiString> m_publicBones;
};

// Retail 0x0076DCC0, 1666 bytes: Zero Hour's ModelConditionInfo::
// validateCachedBones, which BFME moved to the owner of the model names and gave
// the condition state as an argument. It poses the model (made here if the
// caller has none) in its pristine frame and records where the public bones of
// the game data and of the owner are, then restores the transform and the
// animation. The names are not cached before the level or the saved game is
// loaded. The statement order follows the Open BFME 2 twin
// (Rva000BE245ValidateCachedBones.cpp); offsets, slots and callees are BFME 1's.
//
// It lives in this file because retail compiled it with rva0075B4A0 and the
// static doSingleBoneName: it keeps a pointer in EDX across the first and hands
// the second its render object in ECX.
void Rva0076DCC0Owner::validateCachedBones(BoneRenderObjView *robj, float scale, BoneCacheState *state, int which)
{
	if (state == 0 || (state->m_validStuff & PRISTINE_BONES_VALID))
		return;

	if (!isDrawableDataLoaded())
	{
		((KeptTree *)&state->m_pristineBones)->clear();
		state->m_validStuff &= ~PRISTINE_BONES_VALID;
		return;
	}

	setFPMode();

	PristineBoneInfoMap *bones = &state->m_pristineBones;
	((KeptTree *)bones)->clear();
	state->m_validStuff |= PRISTINE_BONES_VALID;

	bool tossRobj = false;
	if (robj == 0)
	{
		if (method(which).hasNoText())
			return;

		robj = (BoneRenderObjView *)Create_Render_Obj(method(which).str(), scale, 0);
		if (robj == 0)
		{
			DEBUG_REPORT(reportMissingModel("ASSET ERROR: Model %s not found!\n", method(which).str()));
			return;
		}
		tossRobj = true;
	}

	Matrix3D originalTransform = robj->Get_Transform();
	BoneRenderObjView *hlod = 0;
	BoneAnimView *curAnim = 0;
	int numFrames = 0;
	float frame = 0.0f;
	int mode = 0;
	float mult = 1.0f;

	if (robj->Class_ID() == CLASSID_HLOD)
	{
		hlod = robj;
		curAnim = hlod->Peek_Animation_And_Info(frame, numFrames, mode, mult);
	}

	BoneAnimView *animToUse;
	if (state->m_animations.size() > 0)
	{
		animToUse = (BoneAnimView *)((Rva007657F0 *)&state->m_animations.front())->resolve(m_animPrefix, false, 0);
		if (animToUse == 0)
		{
			BoneDrawableInfo *info = robj->Get_User_Data();
			const Drawable *draw = info ? info->m_drawable : 0;
			animToUse = (BoneAnimView *)((Rva007657F0 *)&state->m_animations.front())->resolve(m_animPrefix, true, rva0075B4A0(draw, 0));
			if (animToUse == 0)
			{
				DEBUG_REPORT(theDebugManager->CrashBegin(0, 0)
					<< "Animation " << state->m_animations.front().m_name.str()
					<< " in " << method(which).str() << " not found.\n");
				goto anim_done;
			}
		}
	}
	else
	{
		animToUse = curAnim;
		if (animToUse == 0)
			goto anim_done;
		animToUse->Add_Ref();
	}

	{
		int whichFrame = state->m_pristineFrame;
		whichFrame = std::min(animToUse->Get_Num_Frames() - 1, whichFrame);
		robj->Set_Animation(animToUse, whichFrame, 0);
		animToUse->Release_Ref();
	}
anim_done:

	Fast_Slerp_Use_Inline = true;
	Matrix3D tmp(true);
	tmp.Scale(scale);
	robj->Set_Transform(tmp);

	if (TheWritableGlobalData)
	{
		for (std::vector<AsciiString>::const_iterator it = ((const BoneGlobalDataView *)TheWritableGlobalData)->m_standardPublicBones.begin();
			it != ((const BoneGlobalDataView *)TheWritableGlobalData)->m_standardPublicBones.end(); ++it)
		{
			doSingleBoneName((RenderObjClass *)robj, *it, *bones);
		}
	}

	for (std::vector<AsciiString>::const_iterator it = m_publicBones.begin(); it != m_publicBones.end(); ++it)
	{
		if (!doSingleBoneName((RenderObjClass *)robj, *it, *bones))
		{
			DEBUG_REPORT(theDebugManager->CrashBegin(0, 0)
				<< "A bone named '" << it->str()
				<< "' is needed in model " << method(which).str()
				<< " but it's not there.\nThis is either an art error (missing bone) or a design error (INI references the wrong bone).\n");
		}
	}

	Fast_Slerp_Use_Inline = false;
	robj->Set_Transform(originalTransform);
	if (curAnim != 0 && hlod != 0)
	{
		robj->Set_Animation(curAnim, frame, mode);
		hlod->Set_Animation_Frame_Rate_Multiplier(mult);
	}

	if (tossRobj)
		robj->Release_Ref();
}

// The module data flags this body reads (unwitnessed offsets).
struct Rva007739F0Data
{
	unsigned char m_unmodelled000[0x108];
	Bool m_flag108;
	Bool m_flag109;
	Bool m_flag10A;
	Bool m_flag10B;
};

// ZH ModelState.h ModelConditionFlagType, the bits this body tests.
enum
{
	MODELCONDITION_DAMAGED = 3,
	MODELCONDITION_REALLY_DAMAGED = 4,
	MODELCONDITION_RUBBLE = 5,
	MODELCONDITION_NIGHT = 7,
	MODELCONDITION_SNOW = 8
};

// ModelConditionFlags as ZH's BitFlags wrapper over a bitset: test() is an
// inline bit read.
template <size_t NUMBITS> class BitFlags
{
public:
	Bool test(Int i) const { return m_bits.test(i); }

private:
	_STL::bitset<NUMBITS> m_bits;
};
typedef BitFlags<304> Rva007739F0ConditionFlags;

// The draw module that owns the resolver: module data at +0x04 and the
// drawable at +0x08 (the ZH DrawableModule layout), a suffix kind at +0xA0
// and 304-bit model condition flags at +0x148. Its class is not proven, so
// it keeps the address.
class Rva007739F0Owner
{
public:
	AsciiString resolveModelVariant007739F0(const AsciiString &modelName);

private:
	void *m_vtable;
	const Rva007739F0Data *m_data;
	const Drawable *m_drawable;
	unsigned char m_unmodelled00C[0x94];
	Int m_kindA0;
	unsigned char m_unmodelled0A4[0xa4];
	Rva007739F0ConditionFlags m_conditions148;
};

// Retail 0x007739F0 (1310 B), called through ILTs from 0x00778590 and
// 0x00755F70. It resolves the render-object name a draw module should load:
// the model name with its level-of-detail suffix (reporting once per name a
// model that has to fall back to low detail, and once per name a missing low
// detail model, which falls back to the plain name), then, when the module
// data asks for it, the first existing "_[n][d|e|r][s]" variant for the
// current model conditions (NIGHT, DAMAGED / REALLY_DAMAGED / RUBBLE, SNOW;
// the bit numbers are ZH's ModelConditionFlagType order). The flags must be a
// real bitset behind BitFlags::test: a plain word, bitfields or a hand-written
// test let MSVC fold adjacent bit tests into one mask.
// ?resolveModelVariant007739F0@Rva007739F0Owner@@QAE?AVAsciiString@@ABV2@@Z
AsciiString Rva007739F0Owner::resolveModelVariant007739F0(const AsciiString &modelName)
{
	AsciiString name = modelName;
	const Rva007739F0Data *data = m_data;
	Bool forcedLow = false;
	Int kind = rva0075B4A0(m_drawable, &forcedLow);

	if (data->m_flag109 || forcedLow)
		name = rva00761D20(modelName, kind);
	else if (data->m_flag108)
		name = rva00761D20(modelName,
			(m_drawable && (m_drawable->getStatusBits() & 0x20)) ? 2 : m_kindA0);

	if (!data->m_flag109 && forcedLow)
	{
		static _STL::set<AsciiString> s_reportedStaticLOD;
		_STL::set<AsciiString>::iterator found = s_reportedStaticLOD.find(name);
			if (found == s_reportedStaticLOD.end())
		{
			s_reportedStaticLOD.insert(name);
			if (_bfme_debugReportingEnabled())
			{
				_bfme_debugRecordCallsite(1);
				TheBfmeAwakenDebug->slot60();
				(*TheBfmeAwakenDebug->slot6C(0, 0) << name
					<< " INI setting required: Model "
					<< m_drawable->getTemplate()->m_name20
					<< " does not have StaticModelLODMode = Yes entry... Please correct this. Still attempting low detail use.")
					.slot4C(2);
			}
		}
	}

	if (!Render_Obj_Exists(name.str()))
	{
		if (forcedLow)
		{
			static _STL::set<AsciiString> s_reportedMissing;
			_STL::set<AsciiString>::iterator found = s_reportedMissing.find(name);
			if (found == s_reportedMissing.end())
			{
				s_reportedMissing.insert(name);
				if (_bfme_debugReportingEnabled())
				{
					_bfme_debugRecordCallsite(1);
					TheBfmeAwakenDebug->slot60();
					(*TheBfmeAwakenDebug->slot6C(0, 0) << name
						<< " MISSING: Model " << m_drawable->getTemplate()->m_name20
						<< " requires low detail model " << name
						<< " but doesn't exist, so using regular model " << modelName
						<< ". Please add this model for horde performance reasons.")
						.slot4C(2);
				}
			}
		}
		name = modelName;
	}

	if (data->m_flag10B)
	{
		Bool snow = m_conditions148.test(MODELCONDITION_SNOW);
		Bool night = m_conditions148.test(MODELCONDITION_NIGHT);
		if (!m_conditions148.test(MODELCONDITION_RUBBLE)
			&& !m_conditions148.test(MODELCONDITION_REALLY_DAMAGED)
			&& !m_conditions148.test(MODELCONDITION_DAMAGED)
			&& !night && !snow)
			return name;

		for (Int damage = 3; damage >= 0; --damage)
		{
			switch (damage)
			{
			case 3:
				if (!m_conditions148.test(MODELCONDITION_RUBBLE))
					continue;
				break;
			case 2:
				if (!m_conditions148.test(MODELCONDITION_REALLY_DAMAGED)
					&& !m_conditions148.test(MODELCONDITION_RUBBLE))
					continue;
				break;
			case 1:
				if (!m_conditions148.test(MODELCONDITION_REALLY_DAMAGED)
					&& !m_conditions148.test(MODELCONDITION_DAMAGED)
					&& !m_conditions148.test(MODELCONDITION_RUBBLE))
					continue;
				break;
			}

			for (Int n = 1; n >= 0; --n)
			{
				if (n && !night)
					continue;
				for (Int s = 1; s >= 0; --s)
				{
					if (s && !snow)
						continue;

					AsciiString candidate = name;
					candidate.concat('_');
					if (n)
						candidate.concat('n');
					switch (damage)
					{
					case 1:
						candidate.concat('d');
						break;
					case 2:
						candidate.concat('e');
						break;
					case 3:
						candidate.concat('r');
						break;
					}
					if (s)
						candidate.concat('s');
					if (Render_Obj_Exists(candidate.str()))
						return candidate;
				}
			}
		}
	}
	return name;
}
