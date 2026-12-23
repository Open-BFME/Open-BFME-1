// cl: /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0Script@@QAE@XZ: game/GameEngine/Source/GameLogic/ScriptEngine/Scripts.cpp
// BFME's Script predates the additional Zero Hour action-comment field.  Keep
// the retail layout local so the later reference header cannot shift members.

class Xfer;

#include "ascii_string.h"

extern "C" const int __identifier("??_7Snapshot@@6B@")[];
extern "C" const int __identifier("??_7Script@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	void *m_vptr;
	inline Snapshot(void *vptr) { m_vptr = vptr; }
	~Snapshot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Scripts.h
class Script : public Snapshot
{
public:
	Script();
	~Script();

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

Script::Script() :
	Snapshot( const_cast<int *>(__identifier("??_7Script@@6B@")) ),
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
