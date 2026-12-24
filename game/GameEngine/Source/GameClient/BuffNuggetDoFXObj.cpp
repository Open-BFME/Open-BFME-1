// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BuffNugget FX: the object effect, slot 2 of the vtable at 0x010F356C.

typedef bool Bool;
struct RGBColor
{
	float red;
	float green;
	float blue;
};

#include "ascii_string.h"

class BfmeD975
{
public:
	char bfmeGo975D(int value);
};

class ThingTemplate : public BfmeD975
{
};

template <class T>
class OVERRIDE
{
public:
	const T *operator->() const;
	const T *operator*() const;

	T *m_overridable;
};

class Drawable
{
public:
	void rva00412530(int buffType, void *templateObject, int count,
		const RGBColor *color, float extrusion) throw();
};

// The Drawable's forwarder at 0x004125F0, under its ledger name.
class Gen_004125F0
{
public:
	void bfmeForward(void *a0, void *a1);
};

#define BFME_OBJECT_SLOT(name) virtual void name();
class Object
{
public:
	BFME_OBJECT_SLOT(v00)
	BFME_OBJECT_SLOT(v04)
	BFME_OBJECT_SLOT(v08)
	BFME_OBJECT_SLOT(v0C)
	BFME_OBJECT_SLOT(v10)
	BFME_OBJECT_SLOT(v14)
	BFME_OBJECT_SLOT(v18)
	BFME_OBJECT_SLOT(v1C)
	BFME_OBJECT_SLOT(v20)
	BFME_OBJECT_SLOT(v24)
	virtual Drawable *getDrawable() const;

	OVERRIDE<ThingTemplate> m_template;
};
#undef BFME_OBJECT_SLOT

class BfmeThingAIA
{
public:
	Bool bfmeAskAIA(int kind);
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory;
extern ThingFactory *TheThingFactory;
#define g_thingFactory ( (BfmeThingFactory *)TheThingFactory )

class FXNugget
{
public:
	virtual void v00();
	virtual void doFXPos();
};

class BuffNugget : public FXNugget
{
public:
	virtual void doFXObj(const Object *primary, const Object *secondary) const;

private:
	unsigned char m_pad00B0[0xB0];
	int m_buffType;
	Bool m_isComplexBuff;
	unsigned char m_pad00B9[3];
	int m_buffLifeTime;
	AsciiString m_buffThingTemplate;
	AsciiString m_buffOrcTemplate;
	AsciiString m_buffInfantryTemplate;
	AsciiString m_buffCavalryTemplate;
	AsciiString m_buffTrollTemplate;
	AsciiString m_buffMumakilTemplate;
	float m_extrusion;
	RGBColor m_color;
};

// Shows the buff effect on the object's drawable.  A complex buff needs no model;
// a plain one picks the template for the object's kind.
void BuffNugget::doFXObj(const Object *primary, const Object *) const
{
	if (!primary)
		return;

	Drawable *drawable = primary->getDrawable();
	if (!drawable)
		return;

	if (m_isComplexBuff)
	{
		if (m_buffLifeTime > 0)
			drawable->rva00412530(m_buffType, 0, m_buffLifeTime, &m_color, m_extrusion);
		else
			((Gen_004125F0 *)drawable)->bfmeForward((void *)m_buffType, 0);
		return;
	}

	BfmeThingAIA *thing = (BfmeThingAIA *)primary;
	if (thing->bfmeAskAIA(0x6C))
		return;

	const ThingTemplate *found;
	if (thing->bfmeAskAIA(9))
		found = g_thingFactory->findTemplate(m_buffCavalryTemplate);
	else if (thing->bfmeAskAIA(0x6B))
		found = g_thingFactory->findTemplate(m_buffOrcTemplate);
	else if (thing->bfmeAskAIA(8))
		found = g_thingFactory->findTemplate(m_buffInfantryTemplate);
	else if (thing->bfmeAskAIA(0xAE))
		found = g_thingFactory->findTemplate(m_buffTrollTemplate);
	else
	{
		char isMumakil;
		{
			AsciiString mumakilName("MordorMumakil");
			isMumakil = const_cast<ThingTemplate *>(*primary->m_template)->bfmeGo975D((int)&mumakilName);
		}
		if (isMumakil)
			found = g_thingFactory->findTemplate(m_buffMumakilTemplate);
		else
			found = g_thingFactory->findTemplate(m_buffThingTemplate);
	}

	if (!found)
		return;
	if (m_buffLifeTime > 0)
		drawable->rva00412530(m_buffType, (void *)found, m_buffLifeTime, &m_color, m_extrusion);
	else
		((Gen_004125F0 *)drawable)->bfmeForward((void *)m_buffType, 0);
}
