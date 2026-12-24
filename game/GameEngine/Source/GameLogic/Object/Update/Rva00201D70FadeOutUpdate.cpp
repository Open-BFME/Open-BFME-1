// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source
// Retail 0x00201D70, 283 bytes: update() of an update module that fades its
// object out. While the object carries model condition bit 204, the first call
// stops its AI and makes it unselectable, and every call then takes one step off
// the remaining opacity (one over the module data's frame count). At zero the
// object leaves the horde that produced it and is destroyed, otherwise its
// drawable gets the new opacity. Neither the module's class name nor the
// condition's name is known, so the class name stays address-derived.
#define BFME_HAVE_OBJECTID 1
enum ObjectID { INVALID_OBJECT_ID = 0 };
enum KindOfType { KINDOF_108 = 0x6C };
enum CommandSourceType { CMD_FROM_AI = 2 };
enum UpdateSleepTime
{
	UPDATE_SLEEP_NONE = 1,
	UPDATE_SLEEP_5 = 5,
	UPDATE_SLEEP_FOREVER = 0x3FFFFFFF
};

#define THING_TU_MEMBERS \
	bool isKindOf(KindOfType type) const;
#define OBJECT_TU_MEMBERS \
	void setSelectable(bool selectable); \
	UnsignedInt isFading() const { return m_modelConditionFlags[6] & 0x1000; } \
	UnsignedInt isStatus37() const { return m_status[1] & 0x20; } \
	UnsignedInt isDestroyed() const { return m_privateStatus & 1; } \
	AIUpdateInterface *getAI() const { return m_ai; }
#include "GameLogic/Object/object.h"

template <int N> class Slots00201D70 : public Slots00201D70<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};
template <> class Slots00201D70<0> {};

class Drawable
{
public:
	char pad[0xB0];
	float m_b0;	// opacity
};

class AICommandInterface
{
public:
	void rva001F1370(int value, CommandSourceType source);
};

class AIUpdateInterface
{
public:
	char m_pad00[0x20];
	AICommandInterface m_commands;	// +0x20
};

class Rva00201D70Second : public Slots00201D70<13>
{
public:
	virtual void slot34(Object *member) = 0;
};

class ContainModuleInterface : public Slots00201D70<26>
{
public:
	virtual Rva00201D70Second *slot68() = 0;
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
	void destroyObject(Object *object);
};
extern GameLogic *TheGameLogic;

struct Rva00201D70Data
{
	char pad00[8];
	unsigned int m_08;	// frames the fade takes
};

class Rva00201D70Module
{
public:
	virtual void moduleSlot00();

protected:
	const Rva00201D70Data *m_moduleData;	// +0x04
	Object *m_object;	// +0x08
};

class Rva00201D70Behavior
{
public:
	virtual void behaviorSlot00();
};

class Rva00201D70UpdateInterface
{
public:
	virtual UpdateSleepTime update() = 0;

protected:
	char pad00[0x0C];
};

class Rva00201D70 : public Rva00201D70Module, public Rva00201D70Behavior,
	public Rva00201D70UpdateInterface
{
public:
	virtual UpdateSleepTime update();

private:
	Object *getObject() { return m_object; }
	const Object *getObject() const { return m_object; }
	Object *const *getObjectSlot() const { return &m_object; }

	static bool isFading(const Object *object) { return object && object->isFading(); }
	UpdateSleepTime calcSleepTime() const
	{
		if (getObject()->isDestroyed())
			return UPDATE_SLEEP_FOREVER;
		if (isFading(getObject()))
			return UPDATE_SLEEP_NONE;
		return UPDATE_SLEEP_5;
	}

	bool m_10;	// +0x20, stopped already
	float m_14;	// +0x24, opacity left
};

// ?update@Rva00201D70@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime Rva00201D70::update()
{
	const Rva00201D70Data *data = m_moduleData;
	Object *object = getObject();
	if (object->isFading())
	{
		if (!m_10)
		{
			// Read through the member's address: retail keeps this second copy.
			Object *const *slot = getObjectSlot();
			Object *self = *slot;
			if (!self->isStatus37() && self->getAI())
			{
				self->getAI()->m_commands.rva001F1370(0, CMD_FROM_AI);
				self->setSelectable(false);
			}
			m_10 = true;
		}

		unsigned int count = data->m_08;
		if (count == 0)
			count = 1;
		m_14 -= 1.0f / count;
		if (m_14 < 0.0f)
		{
			m_14 = 0.0f;
			Object *producer = TheGameLogic->findObjectByID(object->m_producerID);
			if (producer && producer->isKindOf(KINDOF_108))
				producer->m_contain->slot68()->slot34(object);
			TheGameLogic->destroyObject(object);
		}
		else
		{
			Drawable *drawable = object->getDrawable();
			if (drawable)
				drawable->m_b0 = m_14;
		}
	}
	return calcSleepTime();
}
