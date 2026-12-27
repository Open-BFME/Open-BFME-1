// cl: /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0Script@@QAE@XZ: game/GameEngine/Source/GameLogic/ScriptEngine/Scripts.cpp
// BFME's Script predates the additional Zero Hour action-comment field.  Keep
// the retail layout local so the later reference header cannot shift members.

class Xfer;

#include "ascii_string.h"

// Retail reaches 0x00352C20 through ILT 0x0003F94F; BfmeConv1653.cpp holds that body.
#pragma comment(linker, "/alternatename:??1Script@@MAE@XZ=??1Script@@UAE@XZ")
// Vtable 0x010E858C: destructor, 0x00352C00, 0x00352C10 and 0x00350EF0.
#pragma comment(linker, "/alternatename:?getSnapshotName@Script@@UBEPBDXZ=?name@Rva00352C10Named@@QBEPBDXZ")
#pragma comment(linker, "/alternatename:?xfer@Script@@UAEXPAVXfer@@@Z=?run@Rva00350EF0@@QAEXPAVGen00350EF0Arg@@@Z")
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Scripts.h
class Script
{
public:
	Script();
protected:
public:
	virtual ~Script();
protected:
	virtual void loadPostProcess();
public:
	virtual const char *getSnapshotName() const;
protected:
	virtual void xfer( Xfer *xfer );
public:

private:
	AsciiString m_scriptName;
	AsciiString m_comment;
	AsciiString m_conditionComment;
	int m_delayEvaluationSeconds;
	bool m_isActive;
	bool m_isOneShot;
	bool m_easy;
	bool m_isSubroutine;
	bool m_normal;
	bool m_hard;
	bool m_bfmeFlag;
	void *m_condition;
	void *m_action;
	void *m_actionFalse;
	Script *m_nextScript;
	bool m_hasWarnings;
	AsciiString m_conditionTeamName;
	float m_conditionTime;
	float m_curTime;
	int m_conditionExecutedCount;
};

// Pick-any: Rva0035D2B0NodeCtor.cpp needs its own visible copy.
inline __declspec(noinline) Script::Script() :
	m_delayEvaluationSeconds( 0 ),
	m_isActive( true ),
	m_isOneShot( true ),
	m_easy( true ),
	m_isSubroutine( false ),
	m_normal( true ),
	m_hard( true ),
	m_bfmeFlag( true ),
	m_condition( 0 ),
	m_action( 0 ),
	m_actionFalse( 0 ),
	m_nextScript( 0 ),
	m_hasWarnings( false ),
	m_conditionTime( 0.0f ),
	m_curTime( 0.0f ),
	m_conditionExecutedCount( 0 )
{
}

inline void *operator new( unsigned int, void *place ) { return place; }

// ?forceScriptCtor@@YAXPAVScript@@@Z absent-from-retail
void forceScriptCtor( Script *place )
{
	new( place ) Script;
}
