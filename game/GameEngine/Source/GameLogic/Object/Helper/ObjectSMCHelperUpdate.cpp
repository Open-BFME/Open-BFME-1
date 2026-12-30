// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB
// stlport
// The constructor at 0x001C54A0 installs 0x002571F0 in the
// ObjectSMCHelper UpdateModuleInterface vtable at 0x0109EAEC.
// The timer list at +0x20 and the framesUntilNext call tie this body to that class.

#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <bitset>

#include "../../../../Include/Common/ScalarTypes.h"

class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




class UpdateModule
{
public:
	virtual void updateModuleAnchor();

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	void *m_moduleData;
	Object *m_object;
};

class ObjectHelper : public UpdateModule
{
protected:
	virtual ~ObjectHelper();
};

class BehaviorModuleInterface
{
public:
	virtual void behaviorModuleInterfaceAnchor();
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update();
};

class ModelConditionFlags
{
public:
	// No inline test() member: other TUs' views emit their own
	// ?test@ModelConditionFlags@@QBE_NH@Z COMDATs, none with a retail address.
	friend bool smcHelperTestCondition(const ModelConditionFlags &flags, int condition)
	{
		return flags.m_bits._Unchecked_test(condition);
	}

	void reset(int condition)
	{
		m_bits._Unchecked_reset(condition);
	}

private:
	_STL::bitset<320> m_bits;
};

#define BFME_HAVE_MODELCONDITIONFLAGS
#define OBJECT_TU_MEMBERS \
	void notifyModelConditionChanged();
#include "../object.h"

struct Rva002571A0Elem
{
	UnsignedInt m_condition;
	UnsignedInt m_frame;
};

struct Rva002571A0Node
{
	Rva002571A0Node *m_next;
	Rva002571A0Node *m_previous;
	Rva002571A0Elem m_value;
};

class Rva002571A0List
{
public:
	Rva002571A0Node *sentinel() const
	{
		return m_node;
	}

private:
	Rva002571A0Node *m_node;
};

class ObjectSMCHelper : public ObjectHelper,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update();

private:
	unsigned char m_padding[0xc];
	Rva002571A0List m_timers;
};

class GameLogicFrameSource
{
private:
	unsigned char m_padding[0x3c];

public:
	UnsignedInt m_frame;
};

class GameLogic;
extern GameLogic *TheGameLogic;
static inline GameLogicFrameSource *TheBfmeGameLogicView() { return (GameLogicFrameSource *)TheGameLogic; }

// Retail ILT thunks: 0x00007D74 carries ObjectSMCHelper::framesUntilNext and
// 0x0002191D carries Object::notifyModelConditionChanged.
extern "C" void __identifier("?framesUntilNext@ObjectSMCHelper@@AAEHXZ")();
extern "C" void __identifier("?notifyModelConditionChanged@Object@@QAEXXZ")();

template <bool threads, int instance>
class BfmeNodeAllocator
{
public:
	static void __cdecl deallocate(void *node, UnsignedInt bytes);
};

// _STL::__node_alloc<threads, inst>::_M_deallocate is already declared by the
// vendored STLport header <stl/_alloc.h> that <bitset> pulls in, with a
// size_t byte count and with no friend able to reach it from this TU, so the
// retail private-static `int` spelling cannot be respelled here.
#pragma comment(linker, "/alternatename:?deallocate@?$BfmeNodeAllocator@$00$0A@@@SAXPAXI@Z=?_M_deallocate@?$__node_alloc@$00$0A@@_STL@@CAXPAXI@Z")

UpdateSleepTime ObjectSMCHelper::update()
{
	UnsignedInt frame = TheBfmeGameLogicView()->m_frame;
	Rva002571A0Node *node = m_timers.sentinel()->m_next;
	// Both thunks take their receiver in ECX. Spelled __fastcall over the
	// receiver, the constant target folds into retail's direct tail E9; the
	// equivalent pointer-to-member union call leaves the result dropped and
	// jumps through EAX instead.
	typedef int (__fastcall *FramesUntilNext)(ObjectSMCHelper *);
	FramesUntilNext framesUntilNextThunk = (FramesUntilNext)__identifier("?framesUntilNext@ObjectSMCHelper@@AAEHXZ");
	typedef void (Object::*NotifyModelConditionChanged)() const;
	union
	{
		void (*fn)();
		NotifyModelConditionChanged call;
	} u_notifyModelConditionChanged = { __identifier("?notifyModelConditionChanged@Object@@QAEXXZ") };
	while (node != m_timers.sentinel())
	{
		UnsignedInt endFrame = node->m_value.m_frame;
		int condition = node->m_value.m_condition;
		Rva002571A0Node *old = node;
		node = node->m_next;
		if (frame <= endFrame)
		{
			continue;
		}
		{
			Object *object = m_object;
			if (smcHelperTestCondition(object->m_modelConditionFlags, condition))
			{
				object->m_modelConditionFlags.reset(condition);
				(object->*u_notifyModelConditionChanged.call)();
			}

			Rva002571A0Node *next = old->m_next;
			Rva002571A0Node *previous = old->m_previous;
			previous->m_next = next;
			next->m_previous = previous;
			BfmeNodeAllocator<true, 0>::deallocate(old, 0x10);
		}
	}
	return (UpdateSleepTime)framesUntilNextThunk(this);
}
