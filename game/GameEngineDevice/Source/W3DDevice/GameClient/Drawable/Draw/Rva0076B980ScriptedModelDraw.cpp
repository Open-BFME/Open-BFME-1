// cl: /D_STLP_USE_STATIC_LIB /DNDEBUG /DWIN32 /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

// Open-BFME: W3DScriptedModelDraw's replaceModelConditionState, retail RVA
// 0x0076B980, 953 bytes, RET 12.  It is slot 19 of the ObjectDrawInterface
// table at +0x0C of the object, so the receiver is that subobject: the module
// data pointer is at this-8 and the full object at this-12.  See
// identity_evidence/0076b980-scriptedmodel-condition.md.  The names are
// address-derived because the thunk table's link order contradicts the
// interface name.

#include "Lib/BaseType.h"
#include "Common/BitFlags.h"
#include <set>

typedef BitFlags<304> ModelStateFlags;
typedef BitFlags<117> ModelStateFlagsZH;
template <> BitFlags<304>::BitFlags(BogusInitType, Int, Int, Int, Int, Int);

// Callee 0x001C2870.  Its body is visible here as retail had it: the
// compiler then knows that the two flag sets it compares do not escape.
class ModelConditionFlags
{
public:
	Bool operator!=(const ModelConditionFlags &other) const;

private:
	__forceinline Bool equals(const ModelConditionFlags *other) const
	{
		for (UnsignedInt i = 0; i < 10; ++i)
		{
			if (m_bits[i] != other->m_bits[i])
				return false;
		}
		return true;
	}
	UnsignedInt m_bits[10];
};

inline __declspec(noinline) Bool ModelConditionFlags::operator!=(const ModelConditionFlags &other) const
{
	return !equals(&other);
}

// Callee 0x00208350.
class BfmeBitsNB
{
public:
	void bfmeAndWith(const BfmeBitsNB *other);
};

// Callee 0x0041CE70.
class Drawable
{
public:
	void clearAndSetModelConditionFlags(const ModelStateFlagsZH &clear, const ModelStateFlagsZH &set);
};

struct ModelConditionInfo;

// Callee 0x005C1FB0, and the shared null system at 0x005CFF50.
class ParticleSystem
{
public:
	void destroy();
};
ParticleSystem *emptyParticleSystem();

extern "C" void __identifier( "?bfmeLeaveZK@BfmeNodeZK@@QAEXXZ" )() throw( ... );
// Callee 0x005C2240: unlinks the handle from its system.
class ParticleSystemFieldClearShim
{
public:
	__forceinline void clear(  )
	{
		union { void (*symbol)(); void (ParticleSystemFieldClearShim::*member)(  ); } call;
		call.symbol = &__identifier( "?bfmeLeaveZK@BfmeNodeZK@@QAEXXZ" );
		(this->*call.member)(  );
	}
};

class Rva0076B980ParticleHandle
{
public:
	ParticleSystem *get() const { return m_system ? m_system : emptyParticleSystem(); }
	void clear() { ((ParticleSystemFieldClearShim *)this)->clear(); }

	ParticleSystem *m_system;
	void *m_next;
	void *m_prev;
};

// Callee 0x0076B800.
struct State0076B800;
class Select0076B800
{
public:
	Bool select(State0076B800 *state, Bool force, Int arg);
};

class W3DModelDrawModuleData
{
public:
	const ModelConditionInfo *findBestInfo(const ModelStateFlagsZH &c) const;
	const ModelConditionInfo *rva00765DC0(const ModelStateFlagsZH &c) const;
	const ModelStateFlags &getConditionMask() const { return m_conditionMask; }

	unsigned char m_pad00[0xB4];
	ModelStateFlags m_conditionMask;		// +0xB4
	unsigned char m_padDC[0x10B - 0xDC];
	Bool field10B;
	unsigned char m_pad10C[0x133 - 0x10C];
	Bool field133;
};

template <int N> class Rva0076B980Slots : public Rva0076B980Slots<N - 1>
{
public:
	virtual void slot(char (*)[N]) = 0;
};
template <> class Rva0076B980Slots<0>
{
};

class Rva0076B980Client : public Rva0076B980Slots<11>
{
public:
	virtual Drawable *findDrawableByID(UnsignedInt id) = 0;	// +0x2C
};
class GameClient;
extern GameClient *TheGameClient;

class Rva0076B980Primary : public Rva0076B980Slots<61>
{
public:
	virtual void slotF4(const ModelConditionInfo *info, Bool changed, const ModelConditionInfo *state) = 0;
};

static inline const ModelStateFlagsZH &asZH(const ModelStateFlags &flags)
{
	return (const ModelStateFlagsZH &)flags;
}

static __forceinline void andFlags(ModelStateFlags &flags, const ModelStateFlags &mask)
{
	((BfmeBitsNB *)&flags)->bfmeAndWith((const BfmeBitsNB *)&mask);
}

static __forceinline void andFlagsInline(ModelStateFlags &flags, const ModelStateFlags &mask)
{
	*(std::bitset<304> *)&flags &= *(const std::bitset<304> *)&mask;
}

static __forceinline Bool isAnySet(const ModelStateFlags &flags)
{
	const UnsignedInt *words = (const UnsignedInt *)&flags;
	UnsignedInt i = 0;
	do
	{
		if (words[i])
			return true;
		++i;
	} while (i < 10);
	return false;
}

class Rva0076B980ScriptedModelDraw
{
public:
	void rva0076B980(const ModelStateFlags &c, Bool force, Int arg3);

private:
	const W3DModelDrawModuleData *getData() const { return *(const W3DModelDrawModuleData **)((char *)this - 8); }
	Rva0076B980Primary *getPrimary() { return (Rva0076B980Primary *)((char *)this - 12); }

	unsigned char m_pad00[8];
	const ModelConditionInfo *field08;
	Rva0076B980ParticleHandle field0C;
	unsigned char m_pad18[0x58 - 0x18];
	Bool field58;
	unsigned char m_pad59[0x80 - 0x59];
	std::set<UnsignedInt> field7C;
	unsigned char m_pad8C[0x94 - 0x8C];
	void *field94;
	unsigned char m_pad98[0x13C - 0x98];
	ModelStateFlags field13C;
	unsigned char m_pad164[3];
	Bool field167;
	const ModelConditionInfo *field168;
	unsigned char m_pad16C[0x224 - 0x16C];
	Bool field224;
};

void Rva0076B980ScriptedModelDraw::rva0076B980(const ModelStateFlags &c, Bool force, Int arg3)
{
	const W3DModelDrawModuleData *data = getData();
	if (data->field133 && field94)
		return;

	const ModelStateFlags &conditionMask = data->getConditionMask();
	if (isAnySet(conditionMask) && !field7C.empty())
	{
		ModelStateFlags set(c);
		andFlags(set, conditionMask);
		ModelStateFlags clear(c);
		clear.flip();
		andFlags(clear, conditionMask);
		for (std::set<UnsignedInt>::iterator it = field7C.begin(); it != field7C.end(); ++it)
		{
			Drawable *drawable = ((Rva0076B980Client *)TheGameClient)->findDrawableByID(*it);
			if (drawable)
				drawable->clearAndSetModelConditionFlags(asZH(clear), asZH(set));
		}
	}

	const ModelConditionInfo *best = getData()->findBestInfo(asZH(c));
	bool changed = force;
	if (!changed && data->field10B)
	{
		ModelStateFlags mask(ModelStateFlags::kInit, 3, 4, 5, 7, 8);
		ModelStateFlags old = field13C;
		andFlagsInline(old, mask);
		ModelStateFlags current = c;
		andFlagsInline(current, mask);
		if ((const ModelConditionFlags &)current != (const ModelConditionFlags &)old)
			changed = true;
	}
	field13C = c;
	field58 = !c.test(7);

	const ModelConditionInfo *state = getData()->rva00765DC0(asZH(c));
	if (field167 && field08 && state == field168)
	{
		state = field08;
	}
	else
	{
		field167 = false;
		field168 = 0;
	}

	if (!c.test(228) && field0C.m_system)
	{
		field0C.get()->destroy();
		field0C.clear();
	}
	if (best)
		getPrimary()->slotF4(best, changed, state);
	if (state)
	{
		field224 = false;
		((Select0076B800 *)getPrimary())->select((State0076B800 *)state, force, arg3);
	}
}
