// World-position getter of the object behind 0x00615D50, at 0x006186C0
// (ILT 0x0001895D).  Returns the origin when the holder has no item; otherwise
// brings the item's transform up to date and returns its translation, the
// fourth column of the 3x4 matrix at +0x18.

// class-gate: allow Coord3D retail builds the result through an inline constructor; the plain struct gives 107 bytes instead of 97
struct Coord3D
{
	float x;
	float y;
	float z;

	Coord3D(float a, float b, float c) : x(a), y(b), z(c) {}
	void set(float a, float b, float c) { x = a; y = b; z = c; }
};

// By-value translation result: a three-float vector with its own constructor.
struct Rva006186C0Vector
{
	float X;
	float Y;
	float Z;

	Rva006186C0Vector(float x, float y, float z) : X(x), Y(y), Z(z) {}
};

struct Rva006186C0Matrix
{
	float Row[3][4];

	Rva006186C0Vector getTranslation(void) const
	{
		return Rva006186C0Vector(Row[0][3], Row[1][3], Row[2][3]);
	}
};

class Rva00615D50Item
{
public:
	virtual void d00();
	virtual void d04();
	virtual void d08();
	virtual void d0C();
	virtual void d10();
	virtual void d14();
	virtual void d18();
	virtual void d1C();
	virtual void d20();
	virtual void d24();
	virtual void d28();
	virtual void d2C();
	virtual void d30();
	virtual void d34();
	virtual void d38();
	virtual void d3C();
	virtual void d40();
	virtual void d44();
	virtual void d48();
	virtual void d4C();
	virtual void update();

	const Rva006186C0Matrix &getTransform(void)
	{
		update();
		return m_transform;
	}
	Rva006186C0Vector getPosition(void) { return getTransform().getTranslation(); }

	unsigned char m_at04[0x14];
	Rva006186C0Matrix m_transform;
};

struct Rva00615D50Holder
{
	unsigned char m_at00[8];
	Rva00615D50Item *m_item;
};

struct Rva00615D50Object
{
	Coord3D rva0001895d();

	void *m_at00;
	void *m_type;
	int m_id;
	Rva00615D50Holder *m_holder;
};

Coord3D Rva00615D50Object::rva0001895d()
{
	Coord3D pos(0.0f, 0.0f, 0.0f);
	Rva00615D50Item *item = m_holder->m_item;
	if (item != 0)
	{
		Rva006186C0Vector position = item->getPosition();
		pos.set(position.X, position.Y, position.Z);
	}
	return Coord3D(pos.x, pos.y, pos.z);
}
