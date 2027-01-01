// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Include

#include "../../../Libraries/Source/math/MathCoord3D.h"
#include "ascii_string.h"
#include "vector3.h"

// Retail 0x0060ACB0, 648 bytes, from LivingWorldArmyVisual.cpp according to the
// WorldBuilder file evidence.  It names a map object "%s:%d", creates it, copies
// its model, animation, position, scale and rotation out of a description
// record, hands its render object to the client Living World and registers it
// with the Living World manager.  The class name was not recovered,
// so it keeps the address; "create" describes what the body does.

class RenderObjClass;
class Rva006092D0State;
class LivingWorldLogic;
class LivingWorldManager;

extern "C" void *bfmeVftableBG[];
extern Rva006092D0State *g_rva012F7048LivingWorld;
extern LivingWorldLogic *TheLivingWorldLogic;
extern LivingWorldManager *TheLivingWorldManager;

class Rva0061DA30Base
{
public:
	Rva0061DA30Base(AsciiString name) throw();
};

class Rva0060ACB0Object : public Rva0061DA30Base
{
public:
	__forceinline Rva0060ACB0Object(const AsciiString &name)
		: Rva0061DA30Base(name)
	{
		m_vftable = (int *)bfmeVftableBG;
		m_flagA0 = 0;
		m_fieldA4 = 0;
		m_fieldA8 = 0;
		m_nameData = 0;
	}

	RenderObjClass *getRenderObject() { return m_renderObject; }
	AsciiString &name() { return *reinterpret_cast<AsciiString *>(&m_nameData); }

	int *volatile m_vftable;
	int m_word04;
	RenderObjClass *m_renderObject;		// +0x08
	char m_pad0c[0x1c];
	int m_field28;
	char m_pad2c[0x68];
	Coord3D m_field94;
	volatile char m_flagA0;
	char m_padA1[3];
	int m_fieldA4;
	float m_fieldA8;
	int m_nameData;						// +0xAC, an AsciiString's buffer pointer
};

class Rva0060ACB0ObjectView
{
public:
	virtual void slot00(AsciiString);
	virtual void slot04(AsciiString);
	virtual void slot08(AsciiString);
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C(Vector3);
};

class Rva0060ACB0Record
{
public:
	AsciiString m_name0;
	AsciiString m_name4;
	AsciiString m_name8;
	float m_height;						// +0x0C
	float m_scale;						// +0x10
	bool m_register;					// +0x14
	bool m_go;
	bool m_rotate;
	float m_angleDegrees;				// +0x18
};

class BfmeAnimationHolder
{
public:
	void applyScalePayload(float);
	void applyRotationPayload(float);
};

class BfmeThingNB
{
public:
	void bfmeGoNB(char);
};

class Rva003BC9A0
{
public:
	int advance();
};

class Rva0060ACB0LivingWorldView
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28(RenderObjClass *);
};

class BfmeItemAM;

class BfmeLivingWorldManager
{
public:
	void rva00616240(BfmeItemAM *, int, int);
};

void Rva00739B30(RenderObjClass *, bool);

class Rva0060ACB0
{
public:
	Rva0060ACB0Object *create(const AsciiString &name, float x, float y,
		Rva0060ACB0Record *record, int id, bool first);
};

Rva0060ACB0Object *Rva0060ACB0::create(const AsciiString &name, float x,
	float y, Rva0060ACB0Record *record, int id, bool first)
{
	AsciiString objectName;
	objectName.format("%s:%d", name.str(), id);
	Rva0060ACB0Object *object = new Rva0060ACB0Object(objectName);
	if (object == 0)
		return object;

	Rva0060ACB0ObjectView *view = reinterpret_cast<Rva0060ACB0ObjectView *>(object);
	view->slot00(record->m_name0);
	view->slot04(record->m_name4);
	Rva00739B30(object->getRenderObject(), false);
	object->m_fieldA8 = record->m_height;
	view->slot1C(Vector3(x, y, record->m_height));
	reinterpret_cast<BfmeAnimationHolder *>(object)->applyScalePayload(record->m_scale);

	// The animation name is "<model>.<model>".
	AsciiString animationName;
	animationName.format("%s.%s", record->m_name0.str(), record->m_name0.str());
	view->slot08(animationName);

	RenderObjClass *renderObject = object->m_renderObject;
	reinterpret_cast<Rva0060ACB0LivingWorldView *>(g_rva012F7048LivingWorld)->slot28(renderObject);
	object->m_fieldA4 = reinterpret_cast<Rva003BC9A0 *>(TheLivingWorldLogic)->advance();
	if (record->m_register)
	{
		if (first)
			reinterpret_cast<BfmeLivingWorldManager *>(TheLivingWorldManager)->rva00616240(
				reinterpret_cast<BfmeItemAM *>(object), 1, object->m_fieldA4);
		else
			reinterpret_cast<BfmeLivingWorldManager *>(TheLivingWorldManager)->rva00616240(
				reinterpret_cast<BfmeItemAM *>(object), 0, object->m_fieldA4);
	}
	reinterpret_cast<BfmeThingNB *>(object)->bfmeGoNB(record->m_go == 0);
	object->name() = record->m_name8;
	if (record->m_rotate)
	{
		object->m_field28 = 1;
		Coord3D one;
		one.x = 1.0f;
		one.y = 1.0f;
		one.z = 1.0f;
		object->m_field94 = one;
	}
	reinterpret_cast<BfmeAnimationHolder *>(object)->applyRotationPayload(
		record->m_angleDegrees * 0.0174532924f);
	return object;
}
