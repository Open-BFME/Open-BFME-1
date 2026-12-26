// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// State's constructor, which emits State's table (0x01080770) and with it every
// State body the table reaches except ~State.
#include "ascii_string.h"
#include "../../Include/Common/State.h"

State::State( StateMachine *machine, AsciiString name )
{
	m_ID = 999999;
	m_successStateID = 999999;
	m_failureStateID = 999999;
	m_machine = machine;
	m_sleepTransitionPending = false;
}
