// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// ScriptConditions::evaluateBuiltByPlayer (0x00327A00, 653 bytes). The Zero Hour
// source and the BFME 2 version give the statements; the parser call is retail's
// static helper with two arguments, as in evaluatePlayerUnitCondition.
#include <vector>
#include "ascii_string.h"

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/ScalarTypes/Source/PlayerMaskType.h"



class Parameter
{
public:
	const AsciiString &getString() const { return m_string; }

private:
	unsigned char m_beforeInt[8];
	Int m_integer;
	float m_real;
	AsciiString m_string;
};

class Condition
{
public:
	Int getCustomData() const { return m_customData; }
	UnsignedInt getCustomFrame() const { return m_customFrame; }
	void setCustomData(Int value) { m_customData = value; }
	void setCustomFrame(UnsignedInt value) { m_customFrame = value; }

private:
	unsigned char m_pad00[0x44];
	Int m_customData;
	UnsignedInt m_customFrame;
};

class ThingTemplate;

class ObjectTypes
{
public:
	ObjectTypes();
	virtual ~ObjectTypes();
	Int prepForPlayerCounting(_STL::vector<const ThingTemplate *> &, _STL::vector<Int> &);
	void *m_words[4];
	void deleteInstance() { delete this; }
};

class ObjectTypesTemp
{
public:
	ObjectTypes *m_types;
	ObjectTypesTemp();
	~ObjectTypesTemp() { if (m_types) delete m_types; }
};

// Inline (COMDAT) so this copy folds with ObjectTypesTemp_ctor_Thunk.cpp's
// retail body (0x002ED6C0) instead of defining it strongly again.
inline __declspec(noinline) ObjectTypesTemp::ObjectTypesTemp() : m_types(0)
{
	m_types = new ObjectTypes;
}

class Player
{
public:
	void countObjectsByThingTemplate(Int, const ThingTemplate *const *, Bool, Int *, Bool) const;
};

class PlayerList
{
public:
	Player *getEachPlayerFromMask(PlayerMaskType &);
};

class ScriptEngine
{
public:
	PlayerMaskType unidentified_0034DB40(Parameter *);
	UnsignedInt getFrameObjectCountChanged() const
	{
		return *(const UnsignedInt *)((const char *)this + 0x170d8);
	}
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory;
extern ThingFactory *TheThingFactory;
extern ScriptEngine *TheScriptEngine;
extern PlayerList *ThePlayerList;

template <class T>
T sum(_STL::vector<T> &values)
{
	T total = 0;
	typename _STL::vector<T>::iterator it;
	for (it = values.begin(); it != values.end(); ++it)
		total += *it;
	return total;
}

class ScriptConditions
{
protected:
	static void objectTypesFromParam(Parameter *, ObjectTypes *);
	Bool evaluateBuiltByPlayer(Condition *, Parameter *, Parameter *);
};

Bool ScriptConditions::evaluateBuiltByPlayer(Condition *pCondition,
	Parameter *pTypeParm, Parameter *pPlayerParm)
{
	const ThingTemplate *pTemplate = ((BfmeThingFactory *)TheThingFactory)->findTemplate(pTypeParm->getString());
	if (!pTemplate)
		return false;

	if (pCondition->getCustomData() != 0) {
		// We have a cached value; it holds while the object count has not changed.
		if (TheScriptEngine->getFrameObjectCountChanged() == pCondition->getCustomFrame()) {
			if (pCondition->getCustomData() == 1) return true;
			if (pCondition->getCustomData() == -1) return false;
		}
	}

	_STL::vector<Int> counts;
	_STL::vector<const ThingTemplate *> templates;
	ObjectTypesTemp types;
	ScriptConditions::objectTypesFromParam(pTypeParm, types.m_types);
	Int numTemplates = types.m_types->prepForPlayerCounting(templates, counts);
	if (numTemplates == 0) return false;

	PlayerMaskType mask = TheScriptEngine->unidentified_0034DB40(pPlayerParm);
	while (mask) {
		Player *player = ThePlayerList->getEachPlayerFromMask(mask);
		player->countObjectsByThingTemplate(numTemplates, &(*templates.begin()), false,
			&(*counts.begin()), true);
		pCondition->setCustomFrame(TheScriptEngine->getFrameObjectCountChanged());
		Int sumOfObjs = sum(counts);
		if (sumOfObjs != 0) {
			pCondition->setCustomData(1);
			return true;
		}
	}
	pCondition->setCustomData(-1);
	return false;
}
