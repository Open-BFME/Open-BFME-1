// cl: /O2 /Ob0 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-

class Condition
{
public:
	enum ConditionType
	{
		CONDITION_FALSE = 0
	};

	virtual ~Condition();
	ConditionType getConditionType();

private:
	ConditionType m_conditionType;
};

// @?getConditionType@Condition@@QAE?AW4ConditionType@1@XZ 0x002ED4B0
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva0032D720Dispatcher.cpp.
inline __declspec(noinline) Condition::ConditionType Condition::getConditionType()
{
	return m_conditionType;
}

// ?forceConditionGetConditionType@@YAPAXXZ absent-from-retail
void *forceConditionGetConditionType()
{
	Condition::ConditionType (Condition::*function)() = &Condition::getConditionType;
	return *(void **)&function;
}
