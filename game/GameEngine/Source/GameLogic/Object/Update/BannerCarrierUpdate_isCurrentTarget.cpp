// cl: /DNDEBUG /MD /EHsc

class BfmeTargetObject;

class BfmeStateMachine
{
public:
	BfmeTargetObject *getGoalObject();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000e570@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?getGoalObject@BfmeStateMachine@@QAEPAVBfmeTargetObject@@XZ=?getGoalObject@StateMachine@@QAEPAVObject@@XZ")
};

#define BFME_EIGHT_SLOTS(prefix) \
	virtual void prefix##0(); virtual void prefix##1(); \
	virtual void prefix##2(); virtual void prefix##3(); \
	virtual void prefix##4(); virtual void prefix##5(); \
	virtual void prefix##6(); virtual void prefix##7()

extern "C" void __identifier("?bfmeParentAS@BfmeObjAS@@QAEPAV1@H@Z")() throw(...);
class BfmeTargetObject
{
public:
	BFME_EIGHT_SLOTS(a);
	BFME_EIGHT_SLOTS(b);
	BFME_EIGHT_SLOTS(c);
	BFME_EIGHT_SLOTS(d);
	BFME_EIGHT_SLOTS(e);
	BFME_EIGHT_SLOTS(f);
	BFME_EIGHT_SLOTS(g);
	BFME_EIGHT_SLOTS(h);
	BFME_EIGHT_SLOTS(i);
	BFME_EIGHT_SLOTS(j);
	BFME_EIGHT_SLOTS(k);
	BFME_EIGHT_SLOTS(l);
	virtual void m0();
	virtual char hasCurrentTarget();

	__forceinline BfmeTargetObject *resolveMeleeTarget(char includeContained)
	{
		union { void (*symbol)(); BfmeTargetObject * (BfmeTargetObject::*member)(char); } call;
		call.symbol = &__identifier("?bfmeParentAS@BfmeObjAS@@QAEPAV1@H@Z");
		return (this->*call.member)(includeContained);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000faa6@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	unsigned char m_pad04[0x2c];
	BfmeStateMachine *m_stateMachine;
};

#undef BFME_EIGHT_SLOTS

char __stdcall bfmeIsCurrentTarget(BfmeTargetObject *source, BfmeTargetObject *candidate)
{
	if (source == 0 || candidate == 0)
		return false;

	char matches = false;
	BfmeTargetObject *resolvedCandidate = candidate->resolveMeleeTarget(false);
	if (source->hasCurrentTarget())
	{
		BfmeTargetObject *goal = source->m_stateMachine->getGoalObject();
		if (goal != 0)
		{
			if (candidate == goal)
				matches = true;
			else
			{
				BfmeTargetObject *resolvedGoal = goal->resolveMeleeTarget(false);
				if (resolvedGoal != 0 && resolvedCandidate == resolvedGoal)
					matches = true;
			}
		}
	}
	return matches;
}
