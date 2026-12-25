// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

#include "../../../Include/Common/ScalarTypes.h"


#include "ascii_string.h"

class BfmeStringLiteralBase
{
    friend class BFMERetailAsciiString;

private:
    BfmeStringLiteralBase(const char *string);
};

class BFMERetailAsciiString
{
public:
    BFMERetailAsciiString(const char *string)
    {
        ((BfmeStringLiteralBase *)this)->BfmeStringLiteralBase::BfmeStringLiteralBase(string);
    }

    ~BFMERetailAsciiString() { releaseBuffer(); }

private:
    void releaseBuffer();
    char *m_data;
};

class Parameter
{
public:
    Int getInt(void) const { return m_integer; }
    const AsciiString &getString(void) const { return m_string; }

private:
    char m_unknown[8];
    Int m_integer;
    float m_real;
    AsciiString m_string;
};

class ScriptAction
{
public:
    Parameter *getParameter(Int index)
    {
        if (index >= 0 && index < m_parameterCount)
            return m_parameters[index];
        return 0;
    }

private:
    char m_unknown[8];
    Int m_parameterCount;
    Parameter *m_parameters[12];
};

class AttackPriorityInfo
{
public:
    void setDefaultPriority(Int priority) { m_defaultPriority = priority; }

private:
    char m_unknown[8];
    Int m_defaultPriority;
};

class ScriptEngine
{
protected:
    AttackPriorityInfo *findAttackInfo(const AsciiString &name, Bool addIfNotFound);
public:
    void AppendDebugMessage(const AsciiString &message, Bool forcePause);
protected:
    void setPriorityDefault(ScriptAction *action);
};

void ScriptEngine::setPriorityDefault(ScriptAction *action)
{
    AttackPriorityInfo *info = findAttackInfo(action->getParameter(0)->getString(), true);
    if (info == 0)
    {
        BFMERetailAsciiString message("***Error allocating attack priority set - fix or raise limit. ***");
        AppendDebugMessage(*(const AsciiString *)&message, false);
        return;
    }
    info->setDefaultPriority(action->getParameter(1)->getInt());
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0BfmeStringLiteralBase@@AAE@PBD@Z=??0?$StringBase@D@@AAE@PBD@Z")
