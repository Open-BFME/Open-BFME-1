// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include <math.h>

class AptValue
{
public:
	virtual void AddRef();
	virtual void Release();

	// AptValue::toNumber @ 0x008983D0, matched in
	// game/Libraries/Source/Apt/AptValue_toNumber.cpp; declared here so the
	// call mangles to the defining symbol instead of a stand-in.
	float toNumber();

	bool isUndefined() const
	{
		return (m_valueBits >> 15 & 1) == 0;
	}

	bool GetMaxRefCountHit() const
	{
		return (m_valueBits >> 30 & 1) != 0;
	}

private:
	unsigned int m_valueBits;
};

class AptActionInterpreter
{
public:
	struct LocalContextT;

	static void _FunctionAptActionEquals(
		AptActionInterpreter *interpreter, LocalContextT *context);

	int m_stackTop;
	int m_stackCapacity;
	AptValue **m_stack;
};

extern AptValue *g_bfmeFallbackDB;
unsigned int AptGetSwfVersion();
class AptBoolean { public: static AptBoolean *Create(bool); };	// retail 0x008996B0, matched as ?Create@AptBoolean@@SAPAV1@_N@Z

void AptActionInterpreter::_FunctionAptActionEquals(
	AptActionInterpreter *interpreter, LocalContextT *)
{
	AptValue *top = interpreter->m_stack[interpreter->m_stackTop - 1];
	AptValue *under = interpreter->m_stack[interpreter->m_stackTop - 2];
	AptValue *result;

	if (AptGetSwfVersion() == 7
		&& (top->isUndefined() || under->isUndefined())
		&& (result = g_bfmeFallbackDB) != 0)
	{
	}
	else
	{
		float topValue = top->toNumber();
		float underValue = under->toNumber();
		float difference = topValue - underValue;

		difference = (float)fabs(difference);

		result = ((AptValue *(__cdecl *)(unsigned char))&AptBoolean::Create)(
			difference < 0.001);	// __real@3f50624dd2f1a9fc, retail 0x01075D80
	}

	for (int index = 1; index <= 2; ++index)
	{
		AptValue *value = interpreter->m_stack[interpreter->m_stackTop - index];

		if (!value->GetMaxRefCountHit())
			value->Release();
	}

	interpreter->m_stackTop -= 2;
	interpreter->m_stack[interpreter->m_stackTop++] = result;

	if (!result->GetMaxRefCountHit())
		result->AddRef();
}
