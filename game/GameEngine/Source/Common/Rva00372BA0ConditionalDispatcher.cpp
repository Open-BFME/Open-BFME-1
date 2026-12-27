// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX

extern "C" void __identifier("?rva00370DE0@CastleBehavior@@QAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?bfmeRemove@Gen_00371090@@QAEXPAVBfmeKeyThing@@@Z")() throw(...);

typedef void (__stdcall *Rva00372BA0TrueHandler)(void *);

class Rva00371090Owner
{
public:
	void remove(void *value);
};

typedef void (Rva00371090Owner::*Rva00372BA0FalseHandler)(void *);

void Rva00372BA0ConditionalDispatcher(void *first, void *second, bool enabled)
{
	void *firstValue = first;
	Rva00371090Owner *secondValue = (Rva00371090Owner *)second;
	if (secondValue)
	{
		if (enabled)
		{
			void *value = firstValue;
			((Rva00372BA0TrueHandler)__identifier("?rva00370DE0@CastleBehavior@@QAEXPAVObject@@@Z"))(value);
			return;
		}

		union { void *asVoid; Rva00372BA0FalseHandler asMember; } removeCast;
		removeCast.asVoid = (void *)__identifier("?bfmeRemove@Gen_00371090@@QAEXPAVBfmeKeyThing@@@Z");
		(secondValue->*removeCast.asMember)(firstValue);
	}
}
