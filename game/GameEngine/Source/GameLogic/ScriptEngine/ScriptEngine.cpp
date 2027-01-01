// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// FILE: ScriptEngine.cpp /////////////////////////////////////////////////////
//
// Recovered ScriptEngine bodies share the original TU named by the timer
// cluster's embedded retail source path. The class stays local and partial;
// pulling in ScriptEngine.h would expose the unreconstructed GameLogic graph.
//
///////////////////////////////////////////////////////////////////////////////

#include "StringInline.h"

#include "../../../Include/Common/ScalarTypes.h"

extern "C" float __cdecl sinf(float);
extern "C" float __cdecl cosf(float);
extern "C" __declspec(dllimport) double __cdecl ceil(double);
int GetGameLogicRandomValue(int low, int high, char *file, int line);

__forceinline long bfmeSetTimerFloatToLong(float value)
{
	long result;
	__asm
	{
		fld [value]
		fistp [result]
	}
	return result;
}

// The two retail bodies emit separate internal helper symbols.
__forceinline long bfmeTimerFloatToLong(float value)
{
	long result;
	__asm
	{
		fld [value]
		fistp [result]
	}
	return result;
}

class Parameter
{
public:
	char m_unknown[8];
	int m_int;
	float m_real;
	AsciiString m_string;
};

// Preserve retail's full-width integer load before the short conversion.
static __forceinline int rva00336B20Int(const Parameter *parameter)
{
	return parameter->m_int;
}

class Condition
{
public:
	Parameter *getParameter(int ndx)
	{
		if (ndx >= 0 && ndx < m_numParms)
			return m_parms[ndx];
		return 0;
	}

private:
	char m_unknown[8];
	int m_numParms;
	Parameter *m_parms[12];
};

struct ScriptCounter
{
	int m_value;
	bool m_isCountdownTimer;
	bool m_isMillisecondTimer;
};

class ScriptAction
{
public:
	Parameter *getParameter(int ndx)
	{
		if (ndx >= 0 && ndx < m_numParms)
			return m_parms[ndx];
		return 0;
	}

private:
	char m_unknown[8];
	int m_numParms;
	Parameter *m_parms[12];
};

#include "../../../../Libraries/Source/math/MathCoord2D.h"

struct BreezeInfo
{
	float m_direction;
	Coord2D m_directionVec;
	float m_intensity;
	float m_lean;
	float m_randomness;
	short m_breezePeriod;
	short m_breezeVersion;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	AsciiString getStats( Real *curTimePtr, Real *script1Time, Real *script2Time );
protected:
	bool evaluateTimer(Condition *condition);

protected:
	void setSway(ScriptAction *pAction);
	ScriptCounter *bfmeCounter(AsciiString name);
	void setTimer(ScriptAction *action, bool millisecondTimer, bool random);
	void pauseTimer(ScriptAction *action);
	void restartTimer(ScriptAction *action);
	void adjustTimer(ScriptAction *action, bool millisecondTimer, bool add);

private:
	unsigned char m_unreconstructed[0x17604];
	BreezeInfo m_breezeInfo;
};

// GLOBALS (ZH ScriptEngine.cpp:143, the one definition in the game's ZH source)
ScriptEngine *TheScriptEngine = 0;  // ZH spells it NULL; this TU includes no header defining NULL

// ZH ScriptEngine.cpp:73 static HMODULE st_DebugDLL: the script debug
// window module; BFME's split ScriptEngine TUs share it by its pinned name.
void *TheScriptDebugWindowDLL = 0;

// ?getStats@ScriptEngine@@QAE?AVAsciiString@@PAM00@Z
AsciiString ScriptEngine::getStats( Real *curTimePtr, Real *script1Time, Real *script2Time )
{
	*curTimePtr = 0;
	*script1Time = 0;
	*script2Time = 0;
	AsciiString msg = "Script Engine Profiling disabled.";
	return msg;
}

// ?setSway@ScriptEngine@@IAEXPAVScriptAction@@@Z
void ScriptEngine::setSway(ScriptAction *pAction)
{
	++m_breezeInfo.m_breezeVersion;
	m_breezeInfo.m_direction = pAction->getParameter(0)->m_real;
	m_breezeInfo.m_directionVec.x = sinf(m_breezeInfo.m_direction);
	m_breezeInfo.m_directionVec.y = cosf(m_breezeInfo.m_direction);
	m_breezeInfo.m_intensity = pAction->getParameter(1)->m_real;
	m_breezeInfo.m_lean = pAction->getParameter(2)->m_real;
	m_breezeInfo.m_breezePeriod = (short)rva00336B20Int(pAction->getParameter(3));
	if (m_breezeInfo.m_breezePeriod < 1)
		m_breezeInfo.m_breezePeriod = 1;
	m_breezeInfo.m_randomness = pAction->getParameter(4)->m_real;
}

bool ScriptEngine::evaluateTimer(Condition *condition)
{
	ScriptCounter *counter = bfmeCounter(condition->getParameter(0)->m_string);
	if (!counter->m_isCountdownTimer)
		return false;
	return counter->m_value < 1;
}

void ScriptEngine::setTimer(ScriptAction *action,
	bool millisecondTimer, bool random)
{
	ScriptCounter *counter = bfmeCounter(action->getParameter(0)->m_string);
	if (millisecondTimer)
	{
		Parameter *amount = action->getParameter(1);
		float value = amount->m_real;
		if (random)
		{
			float randomValue = action->getParameter(2)->m_real;
			value = (float)GetGameLogicRandomValue((int)value, (int)randomValue,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\ScriptEngine.cpp",
				2244);
		}
		counter->m_value = bfmeSetTimerFloatToLong(
			(float)ceil((double)(value * 5.0f)));  // BFME's logic runs 5 frames per second; Zero Hour ran 30
		counter->m_isMillisecondTimer = true;
	}
	else
	{
		Parameter *amount = action->getParameter(1);
		int value = amount->m_int;
		if (random)
		{
			int randomValue = action->getParameter(2)->m_int;
			value = GetGameLogicRandomValue(value, randomValue,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\ScriptEngine\\ScriptEngine.cpp",
				2252);
		}
		counter->m_value = value;
		counter->m_isMillisecondTimer = false;
	}
	counter->m_isCountdownTimer = true;
}

void ScriptEngine::pauseTimer(ScriptAction *action)
{
	bfmeCounter(action->getParameter(0)->m_string)->m_isCountdownTimer = false;
}

void ScriptEngine::restartTimer(ScriptAction *action)
{
	ScriptCounter *counter = bfmeCounter(action->getParameter(0)->m_string);
	if (counter->m_value > 0)
		counter->m_isCountdownTimer = true;
}

void ScriptEngine::adjustTimer(ScriptAction *action,
	bool millisecondTimer, bool add)
{
	ScriptCounter *counter = bfmeCounter(action->getParameter(1)->m_string);
	if (millisecondTimer)
	{
		Parameter *amount = action->getParameter(0);
		float value = amount->m_real;
		if (!add)
			value = -value;
		counter->m_value += bfmeTimerFloatToLong(
			(float)ceil((double)(value * 5.0f)));  // BFME's logic runs 5 frames per second; Zero Hour ran 30
	}
	else
	{
		Parameter *amount = action->getParameter(0);
		int value = amount->m_int;
		if (!add)
			value = -value;
		counter->m_value += value;
	}
}

extern "C" unsigned char __identifier("??_7Rva0033C070TailDtor@@6B@")[];
#define g_bfmeVftRva0033C070TailDtor __identifier("??_7Rva0033C070TailDtor@@6B@")

class Rva00339A80ParticleNode;
// Internal node cell used only by this original ScriptEngine TU.
// The pre-existing table model is unchanged in this preparatory rehome.
static Rva00339A80ParticleNode *g_rva00339a80Node;

class Rva00339A80ParticleNode
{
public:
	Rva00339A80ParticleNode()
	{
		m_vtable = g_bfmeVftRva0033C070TailDtor;
		m_value = 0;
		m_flag = 0;
	}

	void *m_vtable;
	int m_value;
	char m_flag;
};

class Rva00339A80ParticleSink
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void attach(void *p) = 0;
	virtual void adopt(Rva00339A80ParticleNode *node) = 0;
	virtual void start() = 0;
};

class ParticleSystemManager
{
public:
	unsigned char m_unported[0x84];
	void *m_sinkData;
};

extern Rva00339A80ParticleSink *g_rva00339a80Sink;
extern ParticleSystemManager *TheParticleSystemManager;

void Rva00339A80ParticleSystemSinkStart()
{
	if (g_rva00339a80Sink == 0)
		return;

	if (g_rva00339a80Node == 0)
	{
		g_rva00339a80Node = new Rva00339A80ParticleNode;
		g_rva00339a80Sink->adopt(g_rva00339a80Node);
	}

	g_rva00339a80Sink->attach(TheParticleSystemManager->m_sinkData);
	g_rva00339a80Sink->start();
}

// Entries of a map keyed by a string. Retail has the constructor of one such entry in this
// file's block and no call to it. Its four-byte value type is not known; see
// identity_evidence/shared-copies-to-their-files.md.
#include <map>
bool operator<( const AsciiString &a, const AsciiString &b );
enum Rva0034C750Mapped {};
typedef _STL::map<AsciiString, Rva0034C750Mapped> Rva0034C750Map;

// ?useRva0034C750Map@@YAXAAV?$map@VAsciiString@@W4Rva0034C750Mapped@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva0034C750Mapped@@@_STL@@@4@@_STL@@ABVAsciiString@@@Z absent-from-retail
void useRva0034C750Map( Rva0034C750Map &table, const AsciiString &key )
{
	table[ key ];
}
